"""Build canonical selection masks from policy boundaries and BBN sheet indexes."""
import argparse
import json
import re
from pathlib import Path

from shapely import MultiPolygon, Polygon, box, orient_polygons, union_all
from shapely.geometry import mapping

ROOT = Path(__file__).resolve().parents[1]
WORLD = box(-180, -90, 180, 90)


def sheets(path):
    rows = re.findall(r'\{"[^"]+",\s*\{([-\d., ]+)\}', path.read_text())
    if not rows:
        raise ValueError(f'Cannot parse sheet index {path}')
    return union_all([box(*map(float, row.split(','))) for row in rows]), len(rows)


def catalog(bbn):
    packs = []

    def add(identifier, name, geometry, collection, kind='vector', **extra):
        if not geometry.is_valid or geometry.is_empty:
            raise ValueError(identifier)
        multi = MultiPolygon([geometry]) if isinstance(geometry, Polygon) else geometry
        assert isinstance(multi, MultiPolygon)
        region = identifier.removeprefix('osea-').removesuffix('-raster')
        provider = 'osea' if identifier.startswith('osea-') else collection
        item = dict(id=identifier, name=name, region=region, type=kind, provider=provider,
                    collection=collection, format='bbn-pack', version=1, portable=True,
                    byte_order='little', depth_shades=4, feature_shards=4, dependencies=[],
                    coverage=mapping(orient_polygons(multi)))
        packs.append(item)
        if kind in ('vector', 'virtual'):
            terrain = identifier.removesuffix('-raster') + '-3d'
            packs.append(dict(item, id=terrain, type='terrain', name=name+' 3D', charts=identifier))
            item['terrain'] = terrain
        item.update(extra)

    # Hudson, Lakes and St Lawrence, lower Mississippi and inland Columbia.
    inland = union_all([
        Polygon([(-98,53),(-63,53),(-65,47),(-73,44),(-73.4,40.6),
                 (-74.5,40.6),(-75,42),(-80,40),(-92,39),(-98,44)]),
        Polygon([(-107,43),(-81,42),(-81,36),(-88,34),(-89,29),
                 (-91.5,29),(-97,34),(-107,36)]),
        Polygon([(-124.3,46),(-123,45.2),(-115,44),(-114,49),(-122,49),
                 (-122.5,46.6),(-124.3,46.5)])])
    east = Polygon([(-102,35),(-102,18),(-85,9),(-55,9),(-50,42),(-64,48),
                    (-76,44),(-80,40),(-83,36),(-92,33)])
    west = union_all([Polygon([(-180,48),(-147,44),(-132,25),(-113,27),(-110,48),
                               (-114,61),(-100,75),(-100,90),(-180,90)]),
                      Polygon([(155,48),(180,48),(180,90),(155,90)])])
    add('noaa-east', 'Atlantic, Gulf and Caribbean', east, 'noaa')
    add('noaa-lakes-rivers', 'Great Lakes and rivers', inland, 'noaa')
    add('noaa-west-north', 'West Coast, Alaska and Arctic', west, 'noaa')
    add('noaa-pacific', 'Pacific islands and remaining NOAA coverage',
        union_all([Polygon([(-180,-19),(-164,-19),(-164,-8),(-145,-8),
                            (-115,14),(-114,49),(-180,49)]),
                   box(130,-1,175,27),box(-41,-79,-29,-74),box(-65,-65,-63,-64)])
        .difference(union_all([inland, east, west])), 'noaa')

    # Overlap is intentional at transitions. Never clip the source geometry.
    europe = box(-46, 14, 76, 76)
    north = Polygon([(-46,61),(-18,61),(-10,61),(0,60),(5,57),(8,54.7),
                     (14,54.5),(17,53.5),(22,53),(35,54),(50,55),(76,55),
                     (76,76),(-46,76)])
    northwest = Polygon([(-46,61),(-46,48.3),(-5,48.3),(-1,47.5),(4,47.5),
                         (5,49),(8,47.3),(17,47),(20,54.5),(14,55),
                         (8,55.1),(6,57),(1,61),(-10,62)])
    southwest = Polygon([(-46,48.4),(-46,24),(-10,24),(-9,34),(-4,35.7),
                         (9,37),(16,35),(18,38),(14,42),(12,44),
                         (12,48),(8,48),(5,49.1),(2,48),(-5,48.5)])
    southeast = Polygon([(11.8,48),(11.8,44),(14,41.5),(17,37.5),(21,34),
                         (36,33),(45,38),(53,46),(46,55),(31,55),(21,54),
                         (17,54),(16,47)])
    # Assign inland Europe north of the Mediterranean without a fifth inland group.
    northwest = northwest.union(box(-46, 48, 18, 54)).difference(north.buffer(-0.1))
    southeast = southeast.union(box(16, 46, 50, 55)).difference(north.buffer(-0.1))
    for suffix, name, geometry in [
            ('north', 'Nordic seas, Baltic and Arctic', north),
            ('northwest', 'Britain, North Sea, Low Countries and Germany', northwest),
            ('southwest', 'Atlantic France, Iberia and western Mediterranean', southwest),
            ('southeast', 'Adriatic, Balkans, Aegean and Black Sea', southeast)]:
        add('osea-europe-'+suffix, name, geometry, 'europe')
    add('osea-africa-mideast', 'Africa and Middle East',
        europe.difference(union_all([north, northwest, southwest, southeast])), 'europe')
    australia = box(89, -61, 180, 0)
    east_au = Polygon([(138,-9),(144,-9),(155,-20),(157,-37),(151,-45),
                       (141,-45),(140.8,-29),(137.8,-26)])
    west_au = Polygon([(138.2,-9),(130,-9),(119,-12),(110,-19),(110,-37),
                       (126,-35),(141.2,-40),(141.2,-26),(138.2,-25)])
    add('osea-australia-east', 'Eastern Australia and Tasmania', east_au, 'australia')
    add('osea-australia-west', 'Western, southern and northern Australia', west_au, 'australia')
    add('osea-australia-other', 'Surrounding waters and territories',
        australia.difference(east_au.union(west_au)), 'australia')
    add('osea-japan', 'Japan and surrounding waters', box(120,15,165,60), 'japan')

    brazil, br_count = sheets(bbn / 'src/raster/brazil_snapshot_coverage.inc')
    peru, pe_count = sheets(bbn / 'src/downloader/peru_raster_sheets.inc')
    add('brazil-raster', 'Brazil raster', brazil, 'brazil', 'virtual',
        operation='brazil-raster', catalogues=['br_rnc-20251113'], indexed_sheets=br_count,
        download_bytes=247737112, installed_bytes=None,
        source_sha256='ca6b4a3dd49e8885cf8b600fdadd95127dfca2f04a51843e68e9460d08e0744e',
        attribution='Brazil DHN, OpenCPN Brasil snapshot', license='Provider terms, local acquisition only',
        update_policy='Pinned BBN snapshot', preparation=['verify','import','prepare'])
    add('peru-raster', 'Peru raster', peru, 'peru', 'virtual',
        operation='peru-raster', catalogues=['DIHIDRONAV','SEHINAV'], indexed_sheets=pe_count,
        download_bytes=None, installed_bytes=None,
        attribution='Peru DIHIDRONAV and SEHINAV, river sheets for reference only',
        license='Provider terms, local acquisition only', update_policy='Refresh both provider catalogues',
        preparation=['verify','import','prepare'])
    add('world-shapes', 'World shapes', WORLD, 'world', 'shapes')
    add('tides-currents', 'Tides and currents', WORLD, 'hydro', 'hydro')
    return {'packs': packs}


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('bbn', type=Path)
    args = parser.parse_args()
    rows = catalog(args.bbn)['packs']
    (ROOT/'regions/catalog.json').write_text('{"packs":[\n' + ',\n'.join(
        json.dumps(row, separators=(',',':')) for row in rows) + '\n]}\n')
