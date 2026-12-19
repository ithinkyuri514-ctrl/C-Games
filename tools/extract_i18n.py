import re
from pathlib import Path

seen = set()
lines = []
for name in ['render.cpp', 'game.cpp', 'world.cpp', 'story.cpp']:
    p = Path('src') / name
    for value in re.findall(r'"((?:\\.|[^"\\])*)"', p.read_text(encoding='utf-8')):
        if value in seen or len(value) < 2 or not re.search('[A-Za-z]', value):
            continue
        seen.add(value)
        lines.append(f'{name} | {value}')
Path('artifacts/i18n-inventory.txt').write_text('\n'.join(lines), encoding='utf-8')
print('\n'.join(lines))
