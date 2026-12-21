"""BBN Pack v1 writer. Input is an isolated, closed preparation tree."""
import argparse
import datetime
import hashlib
import json
import os
from pathlib import Path
import re
import sqlite3
import struct
import zstandard as zstd

LIMIT = 1800 * 1024**2
BLOCK = 256 * 1024
MAGIC = b'BBNPAK1\0'


def portable(name):
    return (len(name.encode()) <= 1024 and all(
        re.fullmatch(r'[A-Za-z0-9_.@+ =,-]{1,200}', p) and not p.endswith(('.', ' '))
        and not re.match(r'^(con|nul|aux|prn|com[0-9]|lpt[0-9])(?:\.|$)', p, re.I)
        for p in name.split('/')))


def snapshot(root):
    seen = set()
    for path in sorted(root.rglob('*')):
        if path.is_symlink():
            raise ValueError(f'link in preparation tree: {path}')
        if path.is_dir() or not path.exists():
            continue
        name = path.relative_to(root).as_posix()
        if name.lower().endswith(('-wal', '-shm', '-journal', '.lock', '.log', '.tmp',
                                  '.part', '.validator', '.pipeline', '.pid')):
            continue
        if not path.is_file() or not portable(name) or name.lower() in seen:
            raise ValueError(f'unsafe or duplicate path: {name}')
        seen.add(name.lower())
        with path.open('rb') as f:
            database = f.read(16) == b'SQLite format 3\0'
        if database or path.suffix in ('.sqlite', '.sqlite3'):
            db = sqlite3.connect(path.as_uri() + '?mode=rw', uri=True)
            try:
                if db.execute('pragma wal_checkpoint(truncate)').fetchone()[0]:
                    raise ValueError(f'busy database: {name}')
                if db.execute('pragma journal_mode=delete').fetchone()[0] != 'delete':
                    raise ValueError(f'cannot close WAL: {name}')
                if db.execute('pragma integrity_check').fetchall() != [('ok',)]:
                    raise ValueError(f'corrupt database: {name}')
            finally:
                db.close()
        yield name, path


class Volumes:
    def __init__(self, folder, pack, limit):
        self.folder, self.pack, self.limit = folder, pack, limit
        self.parts = []
        self.file = None

    def close(self):
        if self.file:
            size = self.file.tell()
            self.file.close()
            self.parts.append(dict(name=Path(self.file.name).name, size=size,
                                   sha256=self.digest.hexdigest()))
            self.file = None

    def write(self, data):
        view = memoryview(data)
        while view:
            if not self.file:
                self.digest = hashlib.sha256()
                self.file = (self.folder / f'{self.pack}.bbnpak.{len(self.parts)+1:03d}').open('xb')
            n = min(len(view), self.limit - self.file.tell())
            self.file.write(view[:n])
            self.digest.update(view[:n])
            view = view[n:]
            if self.file.tell() == self.limit:
                self.close()
        return len(data)


def build(root, meta, output, level=9, limit=LIMIT):
    pack = meta['id']
    if not re.fullmatch('[a-z0-9-]+', pack) or not 0 < limit <= LIMIT:
        raise ValueError('invalid ID or volume size')
    if (root is None) != (meta['type'] == 'virtual'):
        raise ValueError('virtual packs contain no files')
    output.mkdir(parents=True, exist_ok=True)
    volumes = Volumes(output, pack, limit)
    digest = hashlib.sha256()
    count = total = 0
    components = {}
    if root:
        root = root.resolve(strict=True)
        if output.resolve().is_relative_to(root):
            raise ValueError('output inside cache')
        if meta['type'] == 'vector':
            for name in ['chart-inventory.sqlite', 'features.sqlite'] + [
                    f'features.sqlite.part-{i}.sqlite' for i in range(4)]:
                if not (root / name).is_file():
                    raise ValueError(f'missing {name}')
        try:
            with zstd.ZstdCompressor(level=level, write_checksum=True).stream_writer(
                    volumes, closefd=False) as stream:
                def send(data):
                    digest.update(data)
                    stream.write(data)
                send(MAGIC)
                for name, path in snapshot(root):
                    size = path.stat().st_size
                    key = name.split('/')[0]
                    components[key] = components.get(key, 0) + size
                    count += 1
                    total += size
                    send(struct.pack('<IQ', len(name.encode()), size))
                    send(name.encode())
                    with path.open('rb') as src:
                        while chunk := src.read(BLOCK):
                            send(chunk)
                        if src.tell() != size:
                            raise ValueError('preparation tree changed')
                if not count:
                    raise ValueError('empty cache')
        finally:
            volumes.close()
    meta.update(format='bbn-pack', version=1, portable=True, byte_order='little',
                feature_shards=4, depth_shades=4, file_count=count, installed_size=total,
                generated_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),
                compressed_size=sum(p['size'] for p in volumes.parts), volumes=volumes.parts,
                content_sha256=digest.hexdigest(), components=components)
    target = output / f'{pack}.manifest.json'
    tmp = target.with_suffix('.tmp')
    tmp.write_text(json.dumps(meta, sort_keys=True, separators=(',', ':')), encoding='utf-8')
    os.replace(tmp, target)
    return meta


if __name__ == '__main__':
    cli = argparse.ArgumentParser()
    cli.add_argument('--root', type=Path)
    cli.add_argument('--metadata', type=Path, required=True)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--level', type=int, choices=[6, 9, 12, 15, 19], default=9)
    args = cli.parse_args()
    build(args.root, json.loads(args.metadata.read_text()), args.output, args.level)
