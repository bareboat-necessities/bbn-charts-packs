"""Render the current region masks as longitude/latitude diagrams."""
from html import escape
import json
from pathlib import Path

from shapely.geometry import shape
from shapely import union_all

ROOT = Path(__file__).resolve().parents[1]
COLOURS = ['#14788b', '#b65324', '#585bac', '#8b3582', '#59811c']


def render(rows):
    out = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 960 1248">',
           '<rect width="960" height="1248" fill="#fff"/>',
           '<g font-family="sans-serif" font-size="16" fill="#162e40">',
           '<text x="24" y="36" font-weight="bold" font-size="22">BBN geographical selections</text>',
           '<text x="24" y="62">Longitude and latitude in degrees. Overlap includes shared charts. '
           'These outlines show selection areas only.</text>']
    for index, groups in enumerate([['noaa'], ['europe'], ['australia'], ['japan','peru','brazil']]):
        items = [(row,shape(row['coverage'])) for row in rows
                 if row['type'] in ('virtual','vector') and row['collection'] in groups]
        top = 82 + index * 290
        west, south, east, north = union_all([g for _,g in items]).bounds
        scale = min(540/(east-west), 240/(north-south))

        def x(lon):
            return round(50 + (lon-west)*scale, 2)

        def y(lat):
            return round(top + (north-lat)*scale, 2)

        out.append(f'<rect x="10" y="{top-5}" width="940" height="279" fill="#f1f7fa"/>')
        for lon in range(-180,181,30):
            if west <= lon <= east:
                out.append(f'<path d="M{x(lon)} {top}V{y(south)}" stroke="#c5d4db"/>')
                out.append(f'<text text-anchor="middle" x="{x(lon)}" y="{y(south)+18}">{lon}</text>')
        for lat in range(-90,91,15 if north-south < 90 else 30):
            if south <= lat <= north:
                out.append(f'<path d="M50 {y(lat)}H{x(east)}" stroke="#c5d4db"/>')
                out.append(f'<text text-anchor="end" x="46" y="{y(lat)+6}">{lat}</text>')
        for i, (item,g) in enumerate(items):
            col = COLOURS[i]
            path = ''.join('M'+' '.join(f'{x(a)},{y(b)}' for a,b in ring.coords)+'Z'
                           for part in g.geoms for ring in [part.exterior,*part.interiors])
            out.append(f'<path d="{path}" stroke="{col}" fill="{col}" fill-rule="evenodd" fill-opacity="0.49"/>')
            line = top + 46 + i*38
            out.append(f'<rect x="628" y="{line-14}" width="16" height="16" fill="{col}"/>')
            out.append(f'<text x="656" y="{line}">{escape(item["id"])}</text>')
    return '\n'.join(out + ['</g></svg>\n'])


if __name__ == '__main__':
    catalog = json.loads((ROOT/'regions/catalog.json').read_bytes())
    (ROOT/'regions/coverage.svg').write_text(render(catalog['packs']))
