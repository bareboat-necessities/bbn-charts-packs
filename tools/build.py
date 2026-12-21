"""Build one universal revision in an isolated cache using the pinned BBN executable."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
from hashlib import file_digest, sha256
import json
from pathlib import Path
import platform
import re
import shutil
import sqlite3
import subprocess
import sys
from tempfile import TemporaryDirectory
import time

if __package__:
    from .jobs import ROOT, catalogue, collection
    from .coverage import plan
    from .support import prepare_support
else:
    from jobs import ROOT, catalogue, collection
    from coverage import plan
    from support import prepare_support

OSEA = 'https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/'
NOAA = 'https://www.charts.noaa.gov/ENCs/ENCProdCat_19115.xml'
SHAPES = 'https://raw.githubusercontent.com/chartcatalogs/catalogs/master/OSMSHP_Catalog.xml'
CATALOGUE = 'https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/catalog-v1/catalog.json'
VIRTUAL = {
    'peru-raster': ['https://www.dhn.mil.pe/portal/cartas-raster',
                    'https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_bsb'],
    'brazil-raster': ['https://github.com/chartcatalogs/br_rnc_archive/releases/tag/2025-11-13'],
}


def digest(path):
    with path.open('rb') as stream:
        return file_digest(stream, 'sha256').hexdigest()


def fetch(url, dest, limit=64 << 20):
    subprocess.run(['curl', '-fsSL', '--retry', '4', '--max-time', '600', '--proto', '=https',
                    '--max-filesize', str(limit), '-o', dest, url], check=True)
    if not 0 < dest.stat().st_size <= limit:
        raise ValueError('invalid download size')


def fetch_osea(source, target, needed):
    """Keep complete immutable upstream packages. BBN prepares only assigned slices."""
    catalog = json.loads(source.read_bytes())
    if not catalog.get('progress', {}).get('complete', True):
        raise ValueError('upstream publication in progress')
    target.mkdir(parents=True, exist_ok=True)
    tasks = {}
    for tile in catalog['tiles']:
        name = tile['pack']
        if name not in needed:
            continue
        asset = catalog['assets'][name]
        tasks[name] = (asset['url'], asset['bytes'], asset['sha256'])
        if depth := tile.get('depth'):
            filename = depth['sha256'] + '.depth.pack'
            tasks[filename] = (asset['url'].rsplit('/', 1)[0] + '/' + filename,
                               depth['bytes'], depth['sha256'])
    if not needed <= tasks.keys():
        raise ValueError('missing asset in OSEA catalogue')

    def receive(name):
        url, size, checksum = tasks[name]
        if (not re.fullmatch('[0-9a-f]{64}([.]depth)?[.]pack', name)
                or not url.startswith(OSEA) or url.rsplit('/', 1)[1] != name
                or not 0 < size <= 128 << 20):
            raise ValueError('invalid OSEA package')
        path = target / name
        if not path.exists():
            fetch(url, path, size)
        if path.stat().st_size != size or digest(path) != checksum:
            raise ValueError('corrupt OSEA package')
    with ThreadPoolExecutor(4) as pool:
        list(pool.map(receive, tasks))


def verify_inventory(cache, expected):
    with sqlite3.connect((cache / 'chart-inventory.sqlite').as_uri() + '?mode=ro', uri=True) as db:
        actual = {}
        for identity, manifest, fingerprint in db.execute("""
            SELECT h.identity, r.generation_manifest, r.fingerprint FROM head h
            JOIN revision r ON r.id=h.active WHERE h.collection='installed'"""):
            path = (cache / manifest).resolve()
            if not path.is_relative_to(cache) or not path.is_file() or not fingerprint:
                raise ValueError('missing publication record for ' + identity)
            actual[identity] = fingerprint
    if not expected or actual.keys() != expected:
        raise ValueError(f'coverage mismatch: missing {sorted(expected - actual.keys())[:8]}, '
                         f'unexpected {sorted(actual.keys() - expected)[:8]}')
    return actual


def snapshot(index, item, work):
    """Pin complete source catalogues before selecting any assets."""
    from shapely.geometry import shape
    pid = item['id']
    terrain = item['type'] == 'terrain'
    regions = []
    if terrain:
        footprint = shape(item['coverage']).buffer(0.25)
        regions = [key for key, p in index.items()
                   if p['type'] == 'vector' and shape(p['coverage']).intersects(footprint)]
    elif item['type'] == 'vector':
        regions = [pid]
    sources, selected, coverage = {}, {}, {}
    for group in sorted({collection(key) for key in regions}):
        url = NOAA if group == 'noaa' else OSEA + f'tiles-{group}-catalog-v6/catalog.json'
        src = work / (group + ('.xml' if group == 'noaa' else '.json'))
        fetch(url, src)
        active = None
        if group == 'noaa':
            active = work / 'active.xml'
            fetch(NOAA.replace('_19115', ''), active)
        partition = plan(group, src, active)
        upstream = partition['inventory']
        if not upstream or set().union(*map(set, partition['packs'].values())) != upstream.keys():
            raise ValueError('partition omits eligible cells')
        cells = set().union(*(set(partition['packs'][key]) for key in regions if collection(key) == group))
        if not cells:
            raise ValueError('empty source partition')
        selected[group] = {k: upstream[k] for k in sorted(cells)}
        coverage[group] = dict(eligible=len(upstream), assigned=len(cells), unassigned=0)
        sources[group] = dict(url=url, sha256=digest(src))
        if active:
            sources[group]['active_sha256'] = digest(active)
        if group != 'noaa':
            sources[group]['generation'] = json.loads(src.read_bytes())['generation']
    if terrain or item['type'] == 'shapes':
        fetch(SHAPES, work / 'shapes.xml')
        sources['shapes'] = dict(url=SHAPES, sha256=digest(work / 'shapes.xml'))
    if terrain or item['type'] == 'hydro':
        # Remote grids and predictions can change without a catalogue revision.
        sources['refresh_week'] = datetime.now(timezone.utc).strftime('%G-W%V')
    if item['type'] == 'virtual':
        sources['catalogues'] = VIRTUAL[pid]
        if pid == 'peru-raster':
            for i, url in enumerate(VIRTUAL[pid]):
                path = work / f'peru-{i}.html'
                fetch(url, path)
                sources[f'page_{i}'] = digest(path)
    return sources, selected, coverage


def assemble(binary, cache, item, selected, work, report):
    expected = set()

    def run(label, *args):
        output = report / (label + '.log')
        with output.open('w') as log:
            status = subprocess.run(['/usr/bin/time', '-f', 'wall=%e rss_kib=%M reads=%I writes=%O',
                                     '-o', report / (label + '.time'), binary, '--cache-dir', cache,
                                     *args], stdout=log, stderr=subprocess.STDOUT)
        if status.returncode:
            print(output.read_bytes()[-3000:].decode(errors='replace'))
            status.check_returncode()
        return output

    if selected:
        run('portrayal', '--prepare-catalogue')
        started = time.monotonic()
        for group, records in selected.items():
            if group == 'noaa':
                run('noaa', '--download-noaa-usa')
                directory = cache / 'noaa'
                live = plan(group, directory / 'catalog-v1.txt')
                if not records.keys() <= live['inventory'].keys():
                    raise ValueError('NOAA catalogue changed while preparing')
                fetch(NOAA, work / 'recheck.xml')
                if digest(work / 'noaa.xml') != digest(work / 'recheck.xml'):
                    raise ValueError('NOAA release changed while preparing')
                for archive in directory.glob('*.zip'):
                    if archive.stem not in records:
                        archive.unlink()
                expected.update(records)
            else:
                source = work / (group + '.json')
                directory = cache / 'providers/openseamap'
                fetch_osea(source, directory / 'packages', {v['asset'] for v in records.values()})
                shutil.copyfile(source, directory / f'{group}-catalog-v6-shared.json')
                expected.update('openseamap:' + key for key in records)
        stats = dict(download_seconds=time.monotonic() - started,
                     source_bytes=sum(f.stat().st_size for f in cache.rglob('*')
                                      if f.suffix in ('.pack', '.zip')))
        args = ['--offline', '--prepare-cached', '--profile', '--prepare-jobs', '4', '--depth-shades', '4']
        ids = work / 'selection.txt'
        ids.write_text(''.join(cell + '\n' for cell in sorted(expected)))
        args.extend(['--prepare-cell-list', ids])
        run('cold', *args)
        actual = verify_inventory(cache, expected)
        warm = run('warm', *args)
        with warm.open(errors='replace') as stream:
            if any('Preprocessing ' in s or 'Preparing safety portrayal ' in s for s in stream):
                raise ValueError('warm preparation recompiled data')
        if verify_inventory(cache, expected) != actual:
            raise ValueError('warm run changed generation identity')
        (report / 'prepared.json').write_text(json.dumps(actual, sort_keys=True))
        stats['chart_count'] = len(actual)
        stats['feature_count'] = 0
        for shard in range(4):
            file = cache / f'features.sqlite.part-{shard}.sqlite'
            with sqlite3.connect(file.as_uri() + '?mode=ro', uri=True) as db:
                stats['feature_count'] += db.execute('SELECT count(*) FROM dataset_record WHERE record_kind=0').fetchone()[0]
        (report / 'metrics.json').write_text(json.dumps(stats))
        item.update(stats)
    if item['type'] in ('shapes', 'terrain', 'hydro'):
        from shapely.geometry import shape
        geom = shape(item['coverage'])
        boxes = [list(p.bounds) for p in getattr(geom, 'geoms', [geom])]
        item.update(prepare_support(binary, cache, item['id'], boxes, geometry=geom))


def export(cache, root, category):
    """Move only known cache trees. Never package the user's runtime state."""
    paths = {'vector': ['features.sqlite', 'chart-inventory.sqlite', 'dataset-generations',
                        'noaa', 'providers/openseamap', *[f'features.sqlite.part-{i}.sqlite' for i in range(4)]],
             'terrain': ['normalized-terrain-v3/pack.sqlite3', 'normalized-terrain-v3/runs.txt'],
             'shapes': ['basemap/prepared'], 'hydro': ['hydro']}[category]
    for name in paths:
        src = cache / name
        if not src.exists() and name in ('noaa', 'providers/openseamap'):
            continue
        dst = root / name
        dst.parent.mkdir(parents=True, exist_ok=True)
        src.rename(dst)
    for p in root.rglob('*'):
        if p.is_file() and p.name.endswith(('.lease', '.lock', '.incoming', '.tmp')):
            p.unlink()
    shutil.copytree(ROOT / 'LICENSES', root / 'LICENSES')


def build(args, work):
    index = catalogue()
    item = index[args.id].copy()
    generator = (ROOT / 'generator.sha').read_text().strip()
    if not re.fullmatch('[a-f0-9]{40}', generator):
        raise ValueError('generator must be pinned')
    report = args.report.resolve()
    report.mkdir(parents=True, exist_ok=True)
    sources, selected, coverage = snapshot(index, item, work)
    (report / 'coverage.json').write_text(json.dumps(coverage))
    (report / 'expected.json').write_text(json.dumps(selected, sort_keys=True))
    item.update(generator=generator, compatibility='bbn-cache-1', sources=sources,
                feature_schema=11, inventory_schema=5, mesh_format='enc-pages-16', terrain_schema=3,
                portrayal_catalogue='33cd0ac8bb883eb4484ab8c7e538f6701247e28ce02abd45326d50412bbbce6c',
                safety_profile=dict(shallow_contour=5, safety_depth=30, safety_contour=30, deep_contour=30),
                attribution=item.get('attribution', (ROOT / 'LICENSES/credits.md').read_text()))
    key = sha256(json.dumps(item, sort_keys=True).encode())
    for path in sorted([*ROOT.glob('tools/*.py'), *ROOT.glob('LICENSES/*')]):
        key.update(path.read_bytes())
    item['input_sha256'] = key.hexdigest()
    if args.incremental:
        current = work / 'current.json'
        try:
            fetch(CATALOGUE, current)
        except subprocess.CalledProcessError as exc:
            if exc.returncode != 22:
                raise
        if current.is_file() and current.stat().st_size:
            for old in json.loads(current.read_bytes())['packs']:
                if old['id'] == args.id and old.get('input_sha256') == item['input_sha256']:
                    print('Unchanged', args.id)
                    (report / 'unchanged').write_text(old['revision'])
                    return
    item['revision'] = datetime.now(timezone.utc).strftime('%Y%m%d%H%M%S') + '-' + key.hexdigest()[:12]
    cmd = [sys.executable, ROOT / 'tools/package.py', '--metadata', work / 'input.json', '--output', args.output]
    if item['type'] == 'virtual':
        item.update(redistribution=False)
    else:
        cache = work / 'cache'
        cache.mkdir()
        assemble(args.binary.resolve(), cache, item, selected, work, report)
        export(cache, work / 'payload', item['type'])
        cmd.extend(['--root', work / 'payload'])
    (work / 'input.json').write_text(json.dumps(item))
    args.output.mkdir(parents=True, exist_ok=True)
    if Path('/usr/bin/time').exists():
        cmd = ['/usr/bin/time', '-f', 'wall=%e rss_kib=%M reads=%I writes=%O',
               '-o', report / 'compress.time', *cmd]
    subprocess.run(cmd, check=True)
    manifest = args.output / (args.id + '.manifest.json')
    if item['type'] != 'virtual':
        shutil.rmtree(work / 'payload')
        shutil.rmtree(cache)
        location = work / 'relocated-海'
        for phase, flag, arg in [('install', '--install-pack', manifest), ('verify', '--verify-pack', args.id)]:
            subprocess.run(['/usr/bin/time', '-f', 'wall=%e rss_kib=%M reads=%I writes=%O',
                            '-o', report / (phase + '.time'), args.binary, '--packs-dir', location,
                            flag, arg], check=True)
        if item['type'] == 'vector':
            actual = json.loads((report / 'prepared.json').read_bytes())
            if verify_inventory(location / args.id / item['revision'], actual.keys()) != actual:
                raise ValueError('installed inventory differs from prepared data')
    shutil.copyfile(manifest, report / manifest.name)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--id', required=True)
    parser.add_argument('--binary', type=Path, required=True)
    parser.add_argument('--incremental', action='store_true')
    parser.add_argument('--output', type=Path, default=Path('dist'))
    parser.add_argument('--report', type=Path, default=Path('report'))
    args = parser.parse_args()
    if platform.system() != 'Linux' or platform.machine() != 'x86_64':
        raise SystemExit('production exporter requires Linux amd64')
    with TemporaryDirectory(dir=Path.cwd()) as temp:
        build(args, Path(temp))
