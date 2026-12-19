"""Generate Soulforge's original pixel-art application icon (build-time only)."""
from pathlib import Path
from PIL import Image, ImageDraw

root = Path(__file__).resolve().parents[1]
asset_dir = root / "assets"
asset_dir.mkdir(exist_ok=True)
im = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
d = ImageDraw.Draw(im)
ink, stone, gold, pale = "#0b1724", "#263844", "#c5a465", "#ffe4a0"
teal, glow = "#45b9af", "#beffde"

# Faceted midnight shield, with intentionally stepped pixel edges.
shield = [(18, 3), (45, 3), (59, 17), (59, 45), (45, 59), (18, 59), (4, 45), (4, 17)]
d.polygon(shield, fill=ink)
d.line(shield + [shield[0]], fill=gold, width=2)
d.line([(18, 6), (45, 6), (56, 17), (56, 45), (45, 56), (18, 56), (7, 45), (7, 17), (18, 6)], fill="#46515a")
d.line([(13, 46), (45, 14)], fill="#7c8d9b", width=5)
d.line([(13, 45), (45, 13)], fill="#c5d0cd", width=2)
d.polygon([(44, 12), (51, 8), (48, 16)], fill="#e4e9ce")
d.line([(10, 43), (18, 51)], fill=gold, width=3)
d.line([(9, 50), (13, 46)], fill="#795b46", width=4)
d.rectangle((8, 50, 10, 52), fill=pale)

# Furnace crown, stone lip and inlaid ember. Silhouette remains legible at 16px.
d.polygon([(19, 38), (45, 38), (42, 50), (22, 50)], fill=stone)
d.rectangle((17, 37, 47, 41), fill="#a39c80")
d.rectangle((20, 41, 44, 43), fill="#535b5d")
d.rectangle((24, 49, 40, 52), fill="#bda371")
d.rectangle((20, 53, 44, 55), fill="#4e4b48")
d.rectangle((23, 44, 25, 48), fill="#d6aa60")
d.rectangle((30, 44, 33, 48), fill="#e8d398")
d.rectangle((39, 44, 41, 48), fill="#d6aa60")

# An asymmetric soul flame rather than a generic circular gem.
d.polygon([(22, 36), (19, 30), (23, 21), (26, 26), (29, 17), (37, 8), (35, 19), (39, 24), (43, 20), (45, 29), (41, 36)], fill="#173c48")
d.polygon([(24, 36), (22, 30), (25, 24), (28, 29), (31, 19), (35, 14), (33, 24), (38, 28), (41, 24), (42, 31), (38, 36)], fill=teal)
d.polygon([(29, 36), (27, 32), (31, 26), (34, 21), (33, 29), (37, 32), (35, 36)], fill=glow)
d.rectangle((31, 31, 33, 36), fill="#f4ffe1")
d.rectangle((15, 18, 17, 20), fill=gold)
d.rectangle((45, 32, 47, 34), fill=pale)
d.point((21, 13), fill=teal)
d.point((39, 6), fill=glow)

im.save(asset_dir / "soulforge.png")
large = im.resize((256, 256), Image.Resampling.NEAREST)
large.save(asset_dir / "soulforge.ico", format="ICO", sizes=[(16, 16), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
print(asset_dir / "soulforge.ico")
