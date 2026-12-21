import json
from pathlib import Path
import tempfile
import unittest

from shapely import Point, box, to_wkb
from shapely.geometry import shape

from tools.coverage import ROOT, plan, verify


class SourceCoverage(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.source = Path(folder.name)/'source'
        self.index = {p['id']: p for p in json.loads((ROOT/'regions/catalog.json').read_text())['packs']}

    def test_catalog(self):
        self.assertEqual(len(self.index), 32)
        self.assertEqual(sum(row['type']=='terrain' for row in self.index.values()), 15)
        for item in self.index.values():
            self.assertTrue(shape(item['coverage']).is_valid)
            self.assertTrue(item['portable'])
            self.assertEqual((item['feature_shards'],item['depth_shades']), (4,4))
            if item['type'] == 'terrain':
                chart = self.index[item['charts']]
                self.assertEqual(chart['coverage'],item['coverage'])
                self.assertEqual(chart['terrain'], item['id'])

    def test_points(self):
        for region, points in {
            'noaa-east':[(-76.4,38.1),(-66.1,18.4),(-89.9,29.9)],
            'noaa-lakes-rivers':[(-73.92,41.25),(-87,44),(-122.8,45.63)],
            'noaa-west-north':[(179.9,52),(-179.9,52),(-122,37)],
            'noaa-pacific':[(-157.84,21.3),(144.75,13.4)],
            'osea-europe-north':[(5.73,58.97),(27.8,58),(31.6,61),(35.5,62)],
            'osea-europe-northwest':[(2.33,48.85),(14.4,50.08),(-2.2,53.48),(4.9,52.4)],
            'osea-europe-southwest':[(6.1,46.2),(8.5,47.4),(-27,38.6),(-17,28)],
            'osea-europe-southeast':[(12.34,45.43),(23.7,37.9),(36.5,46)],
            'osea-africa-mideast':[(34.7,32.1),(52,26)],
            'osea-australia-east':[(145,-37.8),(147.3,-42.9)],
            'osea-australia-west':[(138,-35),(115.85,-31.95)],
            'osea-australia-other':[(96.8,-12.1)],
            'osea-japan':[(139.8,35.5),(153.98,24.28)],
        }.items():
            for point in points:
                with self.subTest(region=region,point=point):
                    self.assertTrue(shape(self.index[region]['coverage']).covers(Point(point)))

    def test_date_line_and_cancelled(self):
        self.source.write_text('''<doc xmlns:gml="http://www.opengis.net/gml/3.2">
          <MD_DataIdentification><citation><CI_Citation><title>US1TEST1</title>
          <edition>2.1</edition></CI_Citation></citation>
          <EX_BoundingPolygon><gml:Polygon><gml:exterior><gml:posList>
          51 179 52 179 52 -179 51 -179 51 179
          </gml:posList></gml:exterior></gml:Polygon></EX_BoundingPolygon></MD_DataIdentification>
          <MD_DataIdentification><citation><CI_Citation><title>US1TEST2</title>
          </CI_Citation></citation></MD_DataIdentification></doc>''')
        active = self.source.with_suffix('.xml')
        active.write_text('''<root><cell><name>US1TEST1</name><edtn>2</edtn><updn>1</updn>
           <status>Active</status></cell><cell><name>US1TEST2</name>
           <status>Cancelled</status></cell></root>''')
        result = plan('noaa',self.source,active)
        self.assertEqual(result['packs']['noaa-west-north'],['US1TEST1'])
        self.assertEqual(result['shared_references'],0)
        active.write_text(active.read_text().replace('<updn>1','<updn>2'))
        with self.assertRaisesRegex(ValueError,'inventory mismatch'):
            plan('noaa',self.source,active)

    def test_cached_polygon_and_shared_views(self):
        polygon = to_wkb(box(-74,40.5,-73.8,41), hex=True)
        self.source.write_text('NOAA-ENC-COVERAGE-2 1\nUS5TEST1 -74 40.5 -73.8 41 '
                               '"1.0" "2026-12-03" "completed" 10000 0 '+polygon+'\n')
        result = plan('noaa',self.source)
        self.assertEqual(result['shared_references'],1)
        rows = {r:{k:result['inventory'][k].copy() for k in ids} for r,ids in result['packs'].items()}
        verify(result,rows)
        rows['noaa-east'].clear()
        with self.assertRaisesRegex(ValueError,'Cell mismatch'):
            verify(result,rows)

    def test_logical_bands_and_hydro(self):
        asset = 'a'*64+'.pack'
        doc = dict(format=6,schema=6,coveragePolicy=3,
                   assets={asset:dict(sha256='a'*64,band=4,bytes=512)},
                   tiles=[dict(id='b4_1390000000_350000000.osea',features=[0,1],sha256='b'*64,
                               depth=dict(sha256='c'*64),pack=asset,offset=0,length=512)])
        self.source.write_text(json.dumps(doc))
        result = plan('japan',self.source)
        self.assertEqual(result['bands'],{4:1,5:1})
        records = result['inventory']
        self.assertEqual(records['b5_1390000000_350000000']['depth'],'c'*64+'.depth.pack')
        with self.assertRaisesRegex(ValueError,'mismatch in depth'):
            verify(result,{'osea-japan':{k:dict(v,depth=None) for k,v in records.items()}})
        doc['tiles'][0]['features'] = [0]
        self.source.write_text(json.dumps(doc))
        with self.assertRaisesRegex(ValueError,'Invalid OSEA'):
            plan('japan',self.source)
