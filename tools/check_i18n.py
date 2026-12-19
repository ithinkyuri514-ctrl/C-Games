import re
from pathlib import Path

pair = re.compile(r'\{\s*"((?:\\.|[^"\\])*)"\s*,')
mapped = set()
for p in [Path('src/i18n.cpp'), Path('src/i18n_story.inc')]:
    if p.exists():
        mapped.update(pair.findall(p.read_text(encoding='utf-8')))
seen = set()
missing = []
for name in ['render.cpp', 'game.cpp', 'world.cpp', 'story.cpp']:
    for s in re.findall(r'"((?:\\.|[^"\\])*)"', (Path('src') / name).read_text(encoding='utf-8')):
        if s in seen or s in mapped or len(s) < 2 or not re.search('[A-Za-z]', s):
            continue
        seen.add(s)
        missing.append(f'{name} | {s}')
Path('artifacts/i18n-unmapped.txt').write_text('\n'.join(missing), encoding='utf-8')
print(f'{len(mapped)} exact mappings; {len(missing)} unmatched literal candidates')
print('\n'.join(missing))
