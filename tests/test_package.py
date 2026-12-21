import hashlib
import json
import os
from pathlib import Path
import sqlite3
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from package import build, portable


class Package(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.base = Path(tmp.name)
        self.cache = self.base / 'cache'
        self.folder = self.base / 'usb'
        self.target = self.base / 'installed'
        self.cache.mkdir()
        self.entry = next(m for m in json.loads((ROOT / 'regions/catalog.json').read_bytes())['packs']
                          if m['id'] == 'tides-currents')
        self.entry.update(compatibility='bbn-cache-1', revision='test-1', generator='a'*40,
                          sources=['test'], attribution='Synthetic')
        folder = self.cache / 'hydro'
        folder.mkdir()
        db = sqlite3.connect(folder / 'hydro.sqlite')
        db.execute('pragma journal_mode=wal')
        db.execute('create virtual table station using rtree(id,w,e,s,n)')
        db.execute('insert into station values (1,-75,-74,40,41)')
        db.commit()
        db.close()
        (folder / 'points').write_bytes(os.urandom(32000))
        (folder / 'omit.lock').touch()
        self.manifest = build(self.cache, self.entry, self.folder, limit=1024)

    def test_volumes(self):
        self.assertEqual(self.manifest['file_count'], 2)
        self.assertGreater(len(self.manifest['volumes']), 30)
        for v in self.manifest['volumes']:
            data = (self.folder / v['name']).read_bytes()
            self.assertEqual(hashlib.sha256(data).hexdigest(), v['sha256'])
            self.assertLessEqual(len(data), 1024)

    def test_paths(self):
        for name in ('../x', 'C:/data', '/root', 'a//b', 'con.db', 'a/PRN', 'file.', 'NUL'):
            self.assertFalse(portable(name))
        (self.cache/'alias').symlink_to(self.cache/'hydro/points')
        with self.assertRaises(ValueError):
            build(self.cache, self.entry, self.base / 'failed')

    @unittest.skipUnless(os.getenv('BBN_READER'), 'set BBN_READER to compiled chartplotter')
    def test_native(self):
        def run(*args, ok=True):
            result = subprocess.run([os.environ['BBN_READER'], '--packs-dir', self.target,
                                     '--offline', *args], capture_output=True, text=True)
            self.assertEqual(result.returncode == 0, ok, result.stdout + result.stderr)
            return result.stdout

        run('--install-pack-dir', self.folder)
        self.target = self.target.rename(self.base/'移動 packs')
        run('--verify-packs')
        self.assertEqual((self.target/'tides-currents/test-1/hydro/points').read_bytes(),
                         (self.cache/'hydro/points').read_bytes())
        manifest = self.folder/'tides-currents.manifest.json'
        self.manifest['revision'] = 'test-2'
        manifest.write_text(json.dumps(self.manifest))
        bad = self.folder/self.manifest['volumes'][-1]['name']
        data = bad.read_bytes()
        bad.write_bytes(data[:-1])
        run('--install-pack', manifest, ok=False)
        self.assertIn('test-1', run('--pack-status'))
        bad.write_bytes(bytes([data[0]^1])+data[1:])
        run('--install-pack', manifest, ok=False)
        bad.write_bytes(data)
        run('--install-pack', manifest)
        self.assertIn('test-2', run('--pack-status'))
        run('--prune-packs')
        self.assertFalse((self.target/'tides-currents/test-1').exists())
        (self.target/'tides-currents/test-2/hydro/points').write_bytes(bytes(32000))
        run('--verify-packs', ok=False)
        run('--remove-pack', 'tides-currents')
        self.assertEqual(json.loads(run('--list-installed-packs', '--json'))['packs'], [])


if __name__ == '__main__':
    unittest.main()
