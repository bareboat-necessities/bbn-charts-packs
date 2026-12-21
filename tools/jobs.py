"""Select a cohort, using the UTC schedule in build.yml."""
from datetime import datetime, timezone
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]


def catalogue():
    packs = json.loads((ROOT / 'regions/catalog.json').read_bytes())['packs']
    index = {p['id']: p for p in packs}
    if len(index) != len(packs) or len(index) != 32:
        raise ValueError('expected exactly 32 unique pack IDs')
    return index


def collection(pid):
    if pid.startswith('noaa-'):
        return 'noaa'
    if pid.startswith(('osea-europe-', 'osea-africa-')):
        return 'europe'
    if pid.startswith('osea-'):
        return pid.split('-')[1]
    return pid.split('-')[0]


def select(index, selector, weekday):
    def scheduled(pid, item):
        group = collection(pid)
        category = item['type']
        return (category == 'virtual' or group == 'noaa',
                group == 'japan', category in ('hydro', 'shapes'), group == 'europe',
                group in ('noaa', 'brazil', 'peru'), group == 'australia', False)[weekday]
    if selector == 'weekly':
        return [pid for pid, item in index.items() if scheduled(pid, item)]
    if selector in index:
        return [selector]
    matched = [pid for pid, p in index.items() if selector in
               ('all', p['type'], p['provider'], collection(pid), 'region:' + p['region'])]
    if not matched:
        raise ValueError('unknown pack, region or category')
    return matched


if __name__ == '__main__':
    print(json.dumps(select(catalogue(), sys.argv[1], datetime.now(timezone.utc).weekday())))
