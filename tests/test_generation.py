import hashlib
import json
from pathlib import Path
import sqlite3
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools import build, jobs, publish
from tools.package import build as package


class Generation(unittest.TestCase):
    def test_schedule(self):
        index = jobs.catalogue()
        days = [jobs.select(index, 'weekly', d) for d in range(7)]
        self.assertEqual(set().union(*days), set(index))
        self.assertFalse(days[6])
        self.assertEqual(len(jobs.select(index, 'europe', 1)), 10)
        self.assertEqual(len(jobs.select(index, 'region:noaa-east', 1)), 2)
        self.assertEqual(len(jobs.select(index, 'terrain', 1)), 15)
        self.assertEqual(jobs.select(index, 'osea-japan', 1), ['osea-japan'])
        with self.assertRaises(ValueError):
            jobs.select(index, '../typo', 1)

    def test_virtual_review(self):
        item = jobs.catalogue()['brazil-raster']
        item.update(generator=(jobs.ROOT / 'generator.sha').read_text().strip(),
                    revision='20261221000000-abcdefabcdef',
                    compatibility='bbn-cache-1', input_sha256='e' * 64)
        with TemporaryDirectory() as folder:
            package(None, item, Path(folder))
            with self.assertRaises(ValueError):
                publish.validate(item, {})
            review = {item['generator']: dict(
                platform_reports={key: 'https://example.org/test' for key in publish.PLATFORMS},
                packs={item['id']: dict(review_url='https://example.org/review', input_sha256=item['input_sha256'])})}
            publish.validate(item, review)
            item['input_sha256'] = 'c' * 64
            with self.assertRaises(ValueError):
                publish.validate(item, review)

    def test_release_digest(self):
        with patch('tools.publish.api', return_value=[dict(name='x', size=1, state='uploaded', digest='sha256:bad')]):
            with self.assertRaises(ValueError):
                publish.uploaded({'id': 100}, {'x': (1, 'abc')})

    def test_revision_cohort(self):
        index = jobs.catalogue()
        a, b = index['osea-japan'], index['osea-japan-3d']
        a['sources'] = {'japan': 'a'}
        b['sources'] = {'japan': 'b'}
        with self.assertRaises(ValueError):
            publish.consistent({a['id']: a, b['id']: b})

    def test_shared_asset_checksum(self):
        with TemporaryDirectory() as temp:
            cache = Path(temp)
            path = cache / 'catalog.json'
            checksum = hashlib.sha256(b'test').hexdigest()
            name = checksum + '.pack'
            path.write_text(json.dumps(dict(tiles=[dict(pack=name)], assets={
                name: dict(url=build.OSEA + 'tag/' + name, bytes=4, sha256=checksum)})))
            (cache / name).write_bytes(b'bad!')
            with self.assertRaises(ValueError):
                build.fetch_osea(path, cache, {name})
            (cache / name).write_bytes(b'test')
            build.fetch_osea(path, cache, {name})

    def test_inventory(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            db = sqlite3.connect(root / 'chart-inventory.sqlite')
            db.executescript("""
              CREATE TABLE head(collection, identity, active);
              CREATE TABLE revision(id, generation_manifest, fingerprint);
              INSERT INTO head VALUES('installed', 'chart', 1);
              INSERT INTO revision VALUES(1,'manifest','digest');
            """)
            db.close()
            with self.assertRaises(ValueError):
                build.verify_inventory(root, {'chart'})
            (root / 'manifest').touch()
            self.assertEqual(build.verify_inventory(root, {'chart'}), {'chart': 'digest'})
            with self.assertRaises(ValueError):
                build.verify_inventory(root, {'chart', 'missing'})
