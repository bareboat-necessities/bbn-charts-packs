"""Partition the complete active NOAA or OSEA v6 catalogue, without clipping charts."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import re
import shlex
import xml.etree.ElementTree as ET

from shapely import Polygon, box, from_wkb, make_valid, normalize, prepare, to_wkb, union_all
from shapely.affinity import translate
from shapely.geometry import shape

ROOT = Path(__file__).resolve().parents[1]
WORLD = box(-180, -90, 180, 90)
WITHDRAWN = {'obsolete', 'withdrawn', 'canceled', 'cancelled'}


def ring(points, origin=None):
    out = []
    for x, y in points:
        if not -90 <= y <= 90 or not -360 <= x <= 360:
            raise ValueError('Invalid NOAA coordinates')
        if origin is not None:
            x += 360 * round((origin-x)/360)
        out.append((x, y))
        origin = x
    if len(out) < 3:
        raise ValueError('Empty NOAA ring')
    return out


def wrapped(g):
    if not g.is_valid:
        g = make_valid(g)
    lo, south, hi, north = g.bounds
    if not (-90 <= south < north <= 90 and 0 < hi-lo <= 360):
        raise ValueError('Invalid footprint extent')
    if lo >= -180 and hi <= 180:
        return g
    return union_all([translate(g, xoff=-360*k).intersection(WORLD)
                      for k in range(math.floor((lo+180)/360), math.floor((hi+180)/360)+1)])


def xml_records(path, known):
    def value(node):
        return ''.join(node.itertext()).strip()

    def points(node):
        for element in node.iter():
            if element.tag in ('pos', 'posList'):
                coords = list(map(float, value(element).split()))
                yield from zip(coords[1::2], coords[::2], strict=True)

    for _, node in ET.iterparse(path):
        node.tag = node.tag.split('}')[-1]
        if node.tag != 'MD_DataIdentification':
            continue
        cell = next((value(e) for e in node.findall('./citation/CI_Citation/title')
                     if re.fullmatch('US[1-6][A-Z0-9]{5}', value(e))), None)
        if cell:
            status = next((value(e) for e in node.iter('MD_ProgressCode')), '')
            edition = next((value(e) for e in node.iter('edition')), '')
            date = max((value(e) for e in node.iter('Date')), default='')
            found = False
            for extent in node.iter('EX_BoundingPolygon'):
                exclusion = any(value(e) in ('false', '0') for e in extent.iter('extentTypeCode'))
                for poly in extent.iter('Polygon'):
                    outer = ring(points(poly.find('exterior')))
                    holes = [ring(points(e), outer[0][0]) for e in poly.findall('interior')]
                    yield cell, status, edition, date, exclusion, Polygon(outer, holes)
                    found = True
            if not found and status not in WITHDRAWN and (known is None or cell in known):
                raise ValueError(f'{cell} missing coverage')
        node.clear()


def cached_records(path):
    with path.open() as rows:
        version, count = next(rows).split()
        if version != 'NOAA-ENC-COVERAGE-2':
            raise ValueError('NOAA polygon catalogue required')
        n = 0
        for line in rows:
            cell, _, _, _, _, edition, date, status, _, exclusion, wkb = shlex.split(line)
            if not re.fullmatch('US[1-6][A-Z0-9]{5}', cell) or exclusion not in ('0','1'):
                raise ValueError('Invalid NOAA index')
            n += 1
            yield cell, status, edition, date, int(exclusion), from_wkb(bytes.fromhex(wkb))
        if n != int(count):
            raise ValueError('Truncated NOAA index')


def noaa(path, known=None):
    cells = {}
    with path.open('rb') as stream:
        records = cached_records(path) if stream.read(8) == b'NOAA-ENC' else xml_records(path,known)
    for name, status, edition, date, excluded, geom in records:
        if status in WITHDRAWN:
            continue
        revision = f'{edition}@{date}'
        rev, positive, negative = cells.setdefault(name, (revision, [], []))
        if rev != revision:
            raise ValueError(f'Conflicting editions for {name}')
        (negative if excluded else positive).append(wrapped(geom))
    for name, (rev, positive, negative) in cells.items():
        g = union_all(positive)
        if negative:
            g = g.difference(union_all(negative))
        yield name, g, dict(bands=[int(name[2])], revision=rev, asset=name+'.zip', depth=None)


def digest(s):
    if not re.fullmatch('[0-9a-f]{64}', s):
        raise ValueError('Malformed SHA256')
    return s


def osea(path):
    cat = json.loads(path.read_bytes())
    if (cat['format'],cat['schema'],cat['coveragePolicy']) != (6,6,3):
        raise ValueError('Expected OSEA v6')
    if not cat.get('progress', {}).get('complete', True):
        raise ValueError('Incomplete upstream publication')
    offsets = defaultdict(int)
    for tile in cat['tiles']:
        match = re.fullmatch(r'b([1-4])_(-?\d+)_(-?\d+)\.osea', tile['id'])
        if not match:
            raise ValueError('Invalid OSEA tile')
        band, x, y = map(int, match.groups())
        step = (150000000,50000000,12500000,2500000)[band-1]
        if x % step or y % step or not (-1800000000 <= x <= 1800000000-step and
                                       -900000000 <= y <= 900000000-step):
            raise ValueError('Invalid OSEA grid')
        geom = box(x/1e7,y/1e7,(x+step)/1e7,(y+step)/1e7)
        asset = tile['pack']
        entry = cat['assets'][asset]
        if (digest(entry['sha256'])+'.pack' != asset or entry['band'] != band or
                tile['offset'] != offsets[asset] or tile['length'] <= 0 or
                len(tile['features']) != (2 if band == 4 else 1)):
            raise ValueError('Invalid OSEA pack or view')
        offsets[asset] += tile['length']
        depth = digest(tile['depth']['sha256'])+'.depth.pack' if 'depth' in tile else None
        revision = digest(tile['sha256'])
        for view in range(band, band+len(tile['features'])):
            yield f'b{view}_{x}_{y}', geom, dict(bands=[view], revision=revision,
                                                 asset=asset, depth=depth)
    if offsets != {k:v['bytes'] for k,v in cat['assets'].items()}:
        raise ValueError('Incomplete OSEA source asset coverage')


def active_cells(path):
    active = {}
    for _, element in ET.iterparse(path):
        if element.tag == 'cell':
            cell = element.findtext('name')
            status = element.findtext('status')
            if status not in ('Active', 'Cancelled') or cell in active:
                raise ValueError('Malformed NOAA active inventory')
            if status == 'Active':
                active[cell] = element.findtext('edtn')+'.'+element.findtext('updn')
            element.clear()
    if not active:
        raise ValueError('No active NOAA cells')
    return active


def plan(collection, source, active=None):
    source = Path(source)
    rows = json.loads((ROOT/'regions/catalog.json').read_text())['packs']
    masks = {row['id']:shape(row['coverage']) for row in rows
             if row['collection'] == collection and row['type'] == 'vector'}
    if not masks:
        raise ValueError('Unknown vector collection')
    for m in masks.values():
        prepare(m)
    footprint = union_all(list(masks.values()))
    prepare(footprint)
    with source.open('rb') as stream:
        fingerprint = hashlib.file_digest(stream,'sha256').hexdigest()
    packs = {key:[] for key in masks}
    inventory = {}
    known = active_cells(active) if active else None
    for name, geometry, info in (noaa(source,known) if collection == 'noaa' else osea(source)):
        if name in inventory or geometry.is_empty or geometry.area <= 0:
            raise ValueError(f'Duplicate or empty coverage for {name}')
        if not footprint.covers(geometry) and geometry.difference(footprint).area > 1e-12:
            raise ValueError(f'Extend regional masks to cover {name} at {geometry.bounds}')
        owners = [key for key, m in masks.items() if m.intersects(geometry)
                  and m.intersection(geometry).area > 0]
        if not owners:
            raise ValueError(f'Unassigned source {name} at {geometry.bounds}')
        for key in owners:
            packs[key].append(name)
        info['footprint_sha256'] = hashlib.sha256(to_wkb(normalize(geometry),byte_order=1)).hexdigest()
        inventory[name] = info
    if known is not None:
        actual = {k:v['revision'].split('@')[0] for k,v in inventory.items()}
        if actual != known:
            delta = [k for k in (set(known)|set(actual)) if actual.get(k) != known.get(k)]
            raise ValueError(f'NOAA active inventory mismatch: {len(delta)} cells {sorted(delta)[:8]}')
    if not inventory or set().union(*packs.values()) != set(inventory):
        raise ValueError('Missing source coverage')
    return dict(source_sha256=fingerprint, inventory=inventory, packs=packs,
                counts={k:len(v) for k,v in packs.items()},
                bands=dict(Counter(v['bands'][0] for v in inventory.values())),
                unique_cells=len(inventory),
                shared_references=sum(map(len,packs.values()))-len(inventory))


def verify(expected, actual):
    # Actual inventories are exported per pack. Requiring every shared reference
    # prevents a neighbouring pack from concealing an incomplete installation.
    if set(expected['packs']) != set(actual):
        raise ValueError('Missing or extra region')
    for region, ids in expected['packs'].items():
        records = actual[region]
        if set(records) != set(ids):
            raise ValueError(f'Cell mismatch in {region}: {sorted(set(records)^set(ids))[:10]}')
        for cell in ids:
            for key in ('revision','bands','footprint_sha256','depth'):
                if expected['inventory'][cell][key] != records[cell][key]:
                    raise ValueError(f'{region}/{cell}: mismatch in {key}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--collection', required=True, choices=['noaa','europe','japan','australia'])
    parser.add_argument('--source', required=True, type=Path)
    parser.add_argument('--active', type=Path, help='NOAA ENCProdCat.xml for active cell verification')
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--prepared', type=Path)
    args = parser.parse_args()
    result = plan(args.collection,args.source,args.active)
    args.output.write_text(json.dumps(result,sort_keys=True)+'\n')
    if args.prepared:
        verify(result,json.loads(args.prepared.read_bytes()))
    print(json.dumps({k:v for k,v in result.items() if k not in ('inventory','packs')}))
