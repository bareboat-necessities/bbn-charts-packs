"""Generate supporting data with BBN's own chart-data library and CLI."""
from collections import defaultdict
from contextlib import closing
from math import atan, degrees, pi, sinh
import os
from pathlib import Path
import sqlite3
import subprocess
import tempfile

from shapely import box, prepare, union_all

LEVELS = ('crude', 'low', 'medium', 'high', 'full')
TERRAIN = 'normalized-terrain-v3'


def bounds(z, x, y):
    n = 1 << z

    def lat(row):
        return degrees(atan(sinh(pi * (1 - 2 * row / n))))

    return 360*x/n-180, lat(y+1), 360*(x+1)/n-180, lat(y)


def runs(geometry, zoom):
    """Mercator quadtree, including every ancestor and a one-tile halo."""
    if geometry.is_empty or not geometry.is_valid or not 0 <= zoom <= 17:
        raise ValueError('invalid coverage or zoom')
    prepare(geometry)
    for level in range(zoom+1):
        n = 1 << level
        rows = defaultdict(list)

        def traverse(z, x, y):
            area = box(*bounds(z, x, y))
            if not geometry.intersects(area):
                return
            if z != level and not geometry.covers(area):
                for i in (0, 1):
                    for j in (0, 1):
                        traverse(z+1, x*2+i, y*2+j)
                return
            scale = 1 << (level-z)
            first, last = scale*x-1, scale*(x+1)
            for row in range(max(0, scale*y-1), min(n, scale*(y+1)+1)):
                rows[row].append((max(0, first), min(last, n-1)))
                if first < 0:
                    rows[row].append((n-1, n-1))
                if last >= n:
                    rows[row].append((0, 0))

        traverse(0, 0, 0)
        for row, spans in sorted(rows.items()):
            first, last = None, -1
            for a, b in sorted(spans):
                if first is not None and a > last+1:
                    yield level, row, first, last
                    first = None
                if first is None:
                    first = a
                last = max(last, b)
            yield level, row, first, last


def acquire_region(binary, cache, extent):
    """Retry a capped provider request as four smaller crops, preserving edges."""
    with tempfile.TemporaryFile(mode='w+') as log:
        result = subprocess.run([binary, '--cache-dir', cache, '--download-relief-bbox',
                                 ','.join(map(str, extent))], stdout=log, stderr=subprocess.STDOUT)
        log.seek(0)
        capped = any('exceeds the tile limit' in line for line in log)
        if not capped:
            result.check_returncode()
            return
    w, s, e, n = extent
    if max(e-w, n-s) < 0.001:
        raise ValueError(f'relief still capped at {extent}')
    for a, b in [(w, (w+e)/2), ((w+e)/2, e)]:
        for c, d in [(s, (s+n)/2), ((s+n)/2, n)]:
            acquire_region(binary, cache, (a, c, b, d))


def prepare_support(binary, cache, pack_id, boxes=(), geometry=None):
    cache = Path(cache).resolve()
    cache.mkdir(parents=True, exist_ok=True)
    exporter = Path(binary).with_name('bbn-support-export')

    def run(*args):
        subprocess.run([binary, '--cache-dir', cache, *args], check=True)

    if pack_id == 'tides-currents':
        days = int(os.environ.get('BBN_HYDRO_DAYS', '90'))
        subprocess.run([exporter, cache, 'hydro', str(days)], check=True)
        with closing(sqlite3.connect(cache/'hydro/hydro.sqlite')) as db:
            counts = dict(db.execute('SELECT product,count(*) FROM stations GROUP BY product'))
            if not counts.get(0) or not counts.get(1):
                raise ValueError('incomplete hydrographic catalogue')
            unavailable = db.execute('SELECT count(*) FROM unavailable').fetchone()[0]
            missing = db.execute('''SELECT count(*) FROM stations s WHERE
                (s.subordinate=0 AND NOT EXISTS (SELECT 1 FROM products WHERE station=s.id AND kind=0)
                    AND NOT EXISTS (SELECT 1 FROM unavailable WHERE station=s.id))
                OR (s.subordinate=1 AND NOT EXISTS (SELECT 1 FROM supplemental WHERE station=s.id AND kind=3))''')
            if missing.fetchone()[0]:
                raise ValueError('missing station forecasts')
            start, end = db.execute('SELECT max(start),min(end) FROM files').fetchone()
            if not start or end-start < days*86400:
                raise ValueError('insufficient forecast availability')
            return dict(station_counts=counts, unavailable=unavailable, forecast_days=days, valid_from=start, expires=end,
                        hydro_provider='NOAA CO-OPS', tide_datum='MLLW')

    if pack_id != 'world-shapes' and not pack_id.endswith('-3d'):
        raise ValueError('unsupported support pack')
    run('--install-basemap', 'all')
    for level in LEVELS:
        path = cache/'basemap/prepared'/level/'mesh.sqlite'
        if not path.is_file():
            raise ValueError(f'missing {level} mesh')
        with closing(sqlite3.connect(path.as_uri()+'?mode=ro', uri=True)) as db:
            if db.execute('PRAGMA application_id').fetchone()[0] != 0x42424D50:
                raise ValueError(f'invalid {level} mesh')
    if pack_id == 'world-shapes':
        return dict(basemap_levels=LEVELS)

    if geometry is None:
        geometry = union_all([box(*extent) for extent in boxes])
    zoom = int(os.environ.get('BBN_TERRAIN_ZOOM', '12'))
    directory = cache/TERRAIN
    directory.mkdir(exist_ok=True)
    index = directory/'runs.txt'
    expected = 0
    with index.open('w', encoding='ascii') as out:
        for z, row, first, last in runs(geometry, zoom):
            print(z, row, first, last, file=out)
            expected += last-first+1
    if not expected:
        raise ValueError('no terrain tiles')
    run('--download-relief-world', '--relief-resolution', 'full')
    for z, row, first, last in runs(geometry, min(7, zoom)):
        if z == min(7, zoom):
            for x in range(first, last+1):
                acquire_region(binary, cache, bounds(z, x, row))
    run('--prepare-cached-relief', '--offline')
    run('--relief-cache-verify')
    subprocess.run([exporter, cache, 'terrain', index], check=True)
    with closing(sqlite3.connect((directory/'pack.sqlite3').as_uri()+'?mode=ro', uri=True)) as db:
        if db.execute("SELECT count(*) FROM terrain_tiles WHERE generation='bbn-pack-v1'").fetchone()[0] != expected:
            raise ValueError('incomplete terrain coverage')
        query = db.execute('SELECT zoom,y,x FROM terrain_tiles ORDER BY zoom,y,x')
        for z, row, first, last in runs(geometry, zoom):
            for x in range(first, last+1):
                if next(query, None) != (z, row, x):
                    raise ValueError(f'missing terrain tile {z}/{x}/{row}')
        sources = list(db.execute('SELECT DISTINCT source,version,datum FROM terrain_tiles'))
    return dict(terrain_tiles=expected, maximum_zoom=zoom, terrain_sources=sources)
