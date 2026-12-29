#!/usr/bin/env python3
"""Render a deterministic 2:3 Player Card prototype from real artwork and explicit data."""
import argparse
import json
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageOps

W, H = 1200, 1800
NAVY = (8, 15, 29)
PANEL = (16, 27, 45)
WHITE = (244, 246, 250)
MUTED = (170, 182, 200)
ACCENT = (216, 182, 107)


def font(size, bold=False):
    candidates = (
        ["/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
         "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf"]
        if bold else
        ["/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
         "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf"]
    )
    for candidate in candidates:
        if Path(candidate).exists():
            return ImageFont.truetype(candidate, size)
    return ImageFont.load_default()


def fit_text(draw, text, max_width, start, bold=False, minimum=24):
    size = start
    while size > minimum:
        f = font(size, bold)
        if draw.textbbox((0, 0), text, font=f)[2] <= max_width:
            return f
        size -= 2
    return font(minimum, bold)


def render_card(artwork_path, output_path, data):
    artwork_path = Path(artwork_path)
    output_path = Path(output_path)
    with Image.open(artwork_path) as source:
        photo = ImageOps.exif_transpose(source).convert("RGB")

    # Preserve the complete wide group photograph: do not crop away teammates.
    background = ImageOps.fit(photo, (W, H), method=Image.Resampling.LANCZOS)
    background = background.filter(ImageFilter.GaussianBlur(34))
    background = Image.blend(background, Image.new("RGB", (W, H), NAVY), 0.78)
    card = background.convert("RGBA")
    draw = ImageDraw.Draw(card)

    # Outer frame and series accent.
    draw.rounded_rectangle((24, 24, W-24, H-24), radius=42,
                           outline=(*ACCENT, 255), width=5)
    draw.rounded_rectangle((42, 42, W-42, H-42), radius=30,
                           outline=(255, 255, 255, 55), width=2)

    # Header.
    draw.text((88, 92), data.get("series_label", "MOMENT EDITION").upper(),
              font=font(34, True), fill=(*ACCENT, 255))
    draw.text((88, 150), data.get("club_label", "FC BARCELONA").upper(),
              font=font(26), fill=(*MUTED, 255))
    draw.line((88, 218, W-88, 218), fill=(*ACCENT, 180), width=3)

    # Full-bleed contextual group artwork, contained without stretching.
    photo_w, photo_h = 1060, 662
    panel = Image.new("RGB", (photo_w, photo_h), (12, 20, 34))
    contained = ImageOps.contain(photo, (photo_w-20, photo_h-20), method=Image.Resampling.LANCZOS)
    px = (photo_w-contained.width)//2
    py = (photo_h-contained.height)//2
    panel.paste(contained, (px, py))
    panel = panel.filter(ImageFilter.UnsharpMask(radius=1.5, percent=115, threshold=3))
    card.alpha_composite(panel.convert("RGBA"), (70, 260))
    draw = ImageDraw.Draw(card)
    draw.rounded_rectangle((70, 260, 1130, 922), radius=18,
                           outline=(*ACCENT, 220), width=3)

    # Identity area. No invented OVR, position, attributes or rarity.
    draw.text((88, 1000), data.get("player_name", "PLAYER NAME"),
              font=fit_text(draw, data.get("player_name", "PLAYER NAME"), 1024, 88, True),
              fill=(*WHITE, 255))
    subtitle = data.get("subtitle", "ICONIC MATCH MOMENT")
    draw.text((92, 1120), subtitle.upper(), font=font(27, True), fill=(*ACCENT, 255))
    draw.line((88, 1180, W-88, 1180), fill=(255, 255, 255, 90), width=2)

    # Explicitly sourced event metadata, if provided.
    event = data.get("event_label", "")
    date = data.get("date_label", "")
    if event:
        draw.text((92, 1240), event, font=fit_text(draw, event, 1016, 35, True),
                  fill=(*WHITE, 255))
    if date:
        draw.text((92, 1310), date, font=font(28), fill=(*MUTED, 255))

    # Small footer and prototype marker.
    draw.rounded_rectangle((88, 1570, W-88, 1675), radius=18,
                           fill=(8, 15, 29, 215), outline=(*ACCENT, 160), width=2)
    draw.text((118, 1600), data.get("footer_label", "CARD ARTWORK PROTOTYPE"),
              font=font(24, True), fill=(*MUTED, 255))
    draw.text((W-118, 1600), "NOT FINAL", font=font(24, True),
              fill=(*ACCENT, 255), anchor="ra")

    output_path.parent.mkdir(parents=True, exist_ok=True)
    card.convert("RGB").save(output_path, "PNG", optimize=True)
    return output_path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--artwork", required=True, type=Path)
    parser.add_argument("--data", required=True, type=Path, help="UTF-8 JSON card display data")
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    data = json.loads(args.data.read_text(encoding="utf-8"))
    render_card(args.artwork, args.output, data)


if __name__ == "__main__":
    main()
