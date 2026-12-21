"""Publish verified GitHub Release assets and promote one consistent catalogue."""
import argparse
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

if __package__:
    from .jobs import ROOT, catalogue
else:
    from jobs import ROOT, catalogue

REPO = 'bareboat-necessities/bbn-charts-packs'
API = f'repos/{REPO}/releases'
MARKER = 'BBN universal chart packs v1'
PLATFORMS = {'linux-amd64', 'linux-arm64', 'windows-amd64', 'windows-arm64', 'pi4', 'pi5'}


def gh(*args):
    return subprocess.check_output(['gh', *args], text=True).strip()


def api(path='', *args):
    return json.loads(gh('api', API + path, *args) or 'null')


def release(tag):
    try:
        return api('/tags/' + tag)
    except subprocess.CalledProcessError as exc:
        if '"Not Found"' not in exc.output:
            raise
        return None


def validate(item, reviews):
    expected = catalogue()[item['id']]
    for key in ('id', 'type', 'region', 'provider', 'coverage', 'dependencies', 'format', 'version',
                'portable', 'byte_order', 'feature_shards', 'depth_shades'):
        if expected[key] != item[key]:
            raise ValueError(f'catalogue mismatch for {key}')
    if item['compatibility'] != 'bbn-cache-1' or not re.fullmatch('[0-9]{14}-[0-9a-f]{12}', item['revision']):
        raise ValueError('invalid revision or compatibility')
    if len(item['volumes']) > 999 or (item['type'] == 'virtual') != (not item['volumes']):
        raise ValueError('incorrect volume count')
    for i, v in enumerate(item['volumes'], 1):
        if v['name'] != f"{item['id']}.bbnpak.{i:03d}" or not 0 < v['size'] <= 1800 * 1024**2:
            raise ValueError('unexpected volume')
        if not re.fullmatch('[a-f0-9]{64}', v['sha256']):
            raise ValueError('invalid digest')
    if sum(v['size'] for v in item['volumes']) != item['compressed_size']:
        raise ValueError('invalid download size')
    if item['type'] == 'virtual' and (item['installed_size'] or item['operation'] != item['id']):
        raise ValueError('virtual packs cannot contain raster data')
    # An open-source licence alone is insufficient evidence for mixed caches.
    review = reviews.get(item['generator'], {})
    if item['generator'] != (ROOT / 'generator.sha').read_text().strip():
        raise ValueError('unreviewed generator')
    evidence = review.get('platform_reports', {})
    if any(not evidence.get(key, '').startswith('https://') for key in PLATFORMS):
        raise ValueError('missing native compatibility reports')
    approval = review.get('packs', {}).get(item['id'], {})
    if not approval.get('review_url', '').startswith('https://'):
        raise ValueError('missing redistribution and coverage review')
    if approval.get('input_sha256') != item['input_sha256']:
        raise ValueError('changed sources require review')


def hash_file(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def tag(item):
    return item['id'] + '-v1-' + item['revision']


def uploaded(info, files):
    actual = {}
    for page in range(1, 11):
        assets = api(f"/{info['id']}/assets?per_page=100&page={page}")
        actual.update({a['name']: (a['size'], a.get('digest')) for a in assets if a['state'] == 'uploaded'})
        if len(assets) < 100:
            break
    if any(actual.get(name) != (size, 'sha256:' + checksum) for name, (size, checksum) in files.items()):
        raise ValueError('release size or SHA-256 mismatch')


def check_release(item, manifest):
    info = release(tag(item))
    if not info or info['draft'] or info['body'] != MARKER:
        raise ValueError('release missing or not managed here')
    uploaded(info, {**{v['name']: (v['size'], v['sha256']) for v in item['volumes']},
                    manifest.name: (manifest.stat().st_size, hash_file(manifest))})


def upload(folder, manifest):
    item = json.loads(manifest.read_bytes())
    validate(item, json.loads((ROOT / 'reviews.json').read_bytes()))
    files = {manifest.name: (manifest.stat().st_size, hash_file(manifest))}
    for v in item['volumes']:
        p = folder / v['name']
        if p.stat().st_size != v['size'] or hash_file(p) != v['sha256']:
            raise ValueError('local volume integrity failure')
        files[p.name] = (v['size'], v['sha256'])
    result = json.loads(gh('api', API, '-f', 'tag_name=' + tag(item), '-f', 'body=' + MARKER,
                           '-F', 'draft=true', '-f', 'make_latest=false'))
    for name in files:
        gh('release', 'upload', tag(item), str(folder / name), '--repo', REPO)
    uploaded(result, files)
    api('/' + str(result['id']), '-X', 'PATCH', '-F', 'draft=false', '-f', 'make_latest=false')
    check_release(item, manifest)


def get_catalog(info, work, filename='catalog.json'):
    if not info:
        return {}
    if info['body'] != MARKER:
        raise ValueError('refusing to modify a foreign release')
    gh('release', 'download', 'catalog-v1', '--repo', REPO, '-p', filename, '--dir', str(work))
    source = work / filename
    uploaded(info, {filename: (source.stat().st_size, hash_file(source))})
    packs = json.loads(source.read_bytes())['packs']
    result = {p['id']: p for p in packs}
    if len(result) != len(packs) or not result.keys() <= catalogue().keys():
        raise ValueError('corrupt catalogue')
    return result


def consistent(packs):
    references = {}
    for item in packs.values():
        if not set(item['dependencies']) <= packs.keys():
            raise ValueError('missing dependency')
        if item['type'] in ('terrain', 'vector'):
            for group, source in item['sources'].items():
                if group == item['collection'] and group in ('japan', 'australia', 'europe', 'noaa'):
                    if references.setdefault(group, source) != source:
                        raise ValueError(f'inconsistent {group} snapshot, rebuild the cohort')


def rename(asset, name):
    api('/assets/' + str(asset['id']), '-X', 'PATCH', '-f', 'name=' + name)


def promote(folder):
    with TemporaryDirectory() as temp:
        work = Path(temp)
        info = release('catalog-v1')
        current = get_catalog(info, work)
        changes = sorted(folder.glob('**/*.manifest.json'))
        if not changes:
            return
        for path in changes:
            item = json.loads(path.read_bytes())
            validate(item, json.loads((ROOT / 'reviews.json').read_bytes()))
            check_release(item, path)
            current[item['id']] = item
        consistent(current)
        candidate = work / 'pending.json'
        candidate.write_text(json.dumps(dict(version=1, packs=[current[k] for k in sorted(current)]),
                                        separators=(',', ':')))
        if not info:
            info = json.loads(gh('api', API, '-f', 'tag_name=catalog-v1', '-f', 'body=' + MARKER, '-F', 'draft=true'))
        gh('release', 'upload', 'catalog-v1', str(candidate), '--repo', REPO, '--clobber')
        uploaded(info, {candidate.name: (candidate.stat().st_size, hash_file(candidate))})
        assets = {a['name']: a for a in api('/' + str(info['id']))['assets']}
        if 'catalog.json' in assets:
            if 'previous.json' in assets:
                api('/assets/' + str(assets['previous.json']['id']), '-X', 'DELETE')
            rename(assets['catalog.json'], 'previous.json')
        try:
            rename(assets['pending.json'], 'catalog.json')
        except Exception:
            if 'catalog.json' in assets:
                rename(assets['catalog.json'], 'catalog.json')
            raise
        if info['draft']:
            api('/' + str(info['id']), '-X', 'PATCH', '-F', 'draft=false')


def maintain():
    info = release('catalog-v1')
    if not info:
        return
    with TemporaryDirectory() as temp:
        work = Path(temp)
        current = get_catalog(info, work)
        if not current:
            raise ValueError('empty catalogue')
        consistent(current)
        for pid, item in current.items():
            filename = pid + '.manifest.json'
            gh('release', 'download', tag(item), '--repo', REPO, '-p', filename, '--dir', temp)
            if json.loads((work / filename).read_bytes()) != item:
                raise ValueError('manifest mismatch')
            check_release(item, work / filename)
        if not any(a['name'] == 'previous.json' for a in info['assets']):
            return
        previous = get_catalog(info, work, 'previous.json')
        retained = {tag(p) for p in [*current.values(), *previous.values()]}
        # Only the latest page, with exact ownership marker and canonical tag grammar.
        for r in api('?per_page=100'):
            match = re.fullmatch(r'([a-z0-9-]+)-v1-([0-9]{14}-[a-f0-9]{12})', r['tag_name'])
            if not match or r['body'] != MARKER or r['tag_name'] in retained:
                continue
            pid, revision = match.groups()
            age = datetime.now(timezone.utc) - datetime.fromisoformat(r['created_at'])
            if age.days >= 14 and (r['draft'] or
                                   (pid in previous and pid in current and
                                    previous[pid]['revision'] != current[pid]['revision'] and
                                    revision < min(previous[pid]['revision'], current[pid]['revision']))):
                if pid in catalogue():
                    api('/' + str(r['id']), '-X', 'DELETE')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('operation', choices=('upload', 'promote', 'maintain'))
    parser.add_argument('--folder', type=Path, default=Path('dist'))
    args = parser.parse_args()
    if args.operation == 'upload':
        for path in args.folder.glob('*.manifest.json'):
            upload(args.folder, path)
    elif args.operation == 'promote':
        promote(args.folder)
    else:
        maintain()
