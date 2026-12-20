"""Check the exact translation dictionary and the embedded CJK glyph set.

Gameplay prose may also be authored as bilingual pairs. An English string
without an exact dictionary key is not necessarily an error. The C++ tests
cover live dialogue, gear, assembled messages and the journey log.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"
STRING = r'"((?:\\.|[^"\\])*)"'
KEY_PAIR = re.compile(r"\{\s*" + STRING + r"\s*,\s*" + STRING + r"\s*\}")
GLYPH = re.compile(r"\{0x([0-9A-Fa-f]+)u,\s*\{\{")
LATIN = re.compile("[a-zA-Z]")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--inventory", action="store_true",
                        help="Write English string candidates under artifacts/")
    args = parser.parse_args()
    errors = []
    keys = {}
    locations = defaultdict(set)
    texts = []
    needed = set()
    for path in sorted(SRC.rglob("*")):
        if path.suffix not in {".h", ".cpp", ".inc"} or path.name == "cjk_font.h":
            continue
        source = path.read_text(encoding="utf-8-sig")
        needed.update(ord(c) for c in source if ord(c) > 127 and not c.isspace())
        if path.name in {"i18n.cpp", "i18n_story.inc", "i18n_bell.inc"}:
            data, _, source = source.partition(" return data;")
            for entry in KEY_PAIR.finditer(data):
                key, value = entry.groups()
                where = f"{path.name}:{data.count(chr(10), 0, entry.start()) + 1}"
                if key in keys:
                    errors.append(f"Duplicate key {key!r} in {keys[key]} and {where}")
                if not value or not key:
                    errors.append(f"Empty translation at {where}")
                keys[key] = where
        texts.append(source)
        if args.inventory:
            for literal in re.findall(STRING, source):
                if len(literal) >= 2 and LATIN.search(literal):
                    locations[literal].add(path.name)

    corpus = "\n".join(texts)
    for key, where in keys.items():
        if key not in corpus:
            errors.append(f"Review possibly unused key {key!r} at {where}")
    table = (SRC / "cjk_font.h").read_text(encoding="utf-8-sig")
    glyphs = [int(cp, 16) for cp in GLYPH.findall(table)]
    if sorted(set(glyphs)) != glyphs:
        errors.append("The glyph table must be sorted and unique for binary search")
    for cp in sorted(needed.difference(glyphs)):
        errors.append(f"Missing glyph U+{cp:04X}. Run tools/build_cjk_font.py")
    if args.inventory:
        out = ROOT / "artifacts"
        out.mkdir(exist_ok=True)
        for name, unmapped in (("inventory", False), ("unmapped", True)):
            rows = (f"{', '.join(sorted(files))} | {s}\n"
                    for s, files in sorted(locations.items()) if not unmapped or s not in keys)
            (out / f"i18n-{name}.txt").write_text("".join(rows), encoding="utf-8")
    print(f"{len(keys)} exact keys, {len(glyphs)} embedded glyphs, {len(errors)} issues")
    for msg in errors:
        print(msg)
    return int(bool(errors))


if __name__ == "__main__":
    raise SystemExit(main())
