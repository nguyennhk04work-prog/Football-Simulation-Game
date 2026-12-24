#!/usr/bin/env python3
"""Render Messi-led contextual-group card studies without modifying source artwork."""
import argparse
import json
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageOps

W, H = 1200, 1800
NAVY = (8, 15, 29)
GOLD = (216, 182, 107)
WHITE = (244, 246, 250)
MUTED = (170, 182, 200)


def font(size, bold=False):
    paths = (["/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
              "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf"] if bold else
             ["/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
              "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf"])
    for path in paths:
        if Path(path).exists():
            return ImageFont.truetype(path, size)
    return ImageFont.load_default()


def crop_focus(image, box, target_size):
    """Crop a normalized source rectangle, then fill the target without distortion."""
    x0, y0, x1, y1 = box
    if not (0 <= x0 < x1 <= 1 and 0 <= y0 < y1 <= 1):
        raise ValueError("focus_box must be normalized [x0,y0,x1,y1]")
    w, h = image.size
    crop = image.crop((round(x0*w), round(y0*h), round(x1*w), round(y1*h)))
    return ImageOps.fit(crop, target_size, method=Image.Resampling.LANCZOS)


def render(artwork, output, data):
    with Image.open(artwork) as src:
        photo = ImageOps.exif_transpose(src).convert("RGB")
    # Keep a subdued, non-destructive photographic background.
    bg = ImageOps.fit(photo, (W, H), method=Image.Resampling.LANCZOS)
    bg = Image.blend(bg.filter(ImageFilter.GaussianBlur(38)),
                     Image.new("RGB", (W, H), NAVY), 0.84)
    card = bg.convert("RGBA")
    draw = ImageDraw.Draw(card)
    draw.rounded_rectangle((24, 24, 1176, 1776), radius=40, outline=(*GOLD,255), width=5)
    draw.rounded_rectangle((42, 42, 1158, 1758), radius=28, outline=(255,255,255,55), width=2)

    draw.text((82, 78), data.get("series_label", "MOMENT EDITION").upper(),
              font=font(31, True), fill=(*GOLD,255))
    draw.text((82, 128), data.get("club_label", "FC BARCELONA").upper(),
              font=font(24), fill=(*MUTED,255))
    draw.text((1118, 88), "10", font=font(46,True), fill=(*WHITE,235), anchor="ra")
    draw.line((82, 184, 1118, 184), fill=(*GOLD,190), width=3)

    panel_y = 220
    panel_h = int(data.get("artwork_height", 900))
    panel_w = 1036
    box = data.get("focus_box", [0.0, 0.0, 1.0, 1.0])
    art = crop_focus(photo, box, (panel_w, panel_h))
    art = art.filter(ImageFilter.UnsharpMask(radius=1.4, percent=105, threshold=3))
    card.alpha_composite(art.convert("RGBA"), (82, panel_y))
    draw = ImageDraw.Draw(card)
    draw.rounded_rectangle((82, panel_y, 1118, panel_y+panel_h),
                           radius=14, outline=(*GOLD,230), width=3)

    # Compact identity block makes room for the player-led artwork.
    name = data.get("player_name", "LIONEL MESSI")
    draw.text((82, panel_y+panel_h+34), name,
              font=font(68,True), fill=(*WHITE,255))
    draw.text((86, panel_y+panel_h+118),
              data.get("subtitle", "MSN — MESSI'S THIRD-GOAL CELEBRATION").upper(),
              font=font(24,True), fill=(*GOLD,255))
    draw.line((82, panel_y+panel_h+166, 1118, panel_y+panel_h+166),
              fill=(255,255,255,95), width=2)
    event_y = panel_y+panel_h+202
    draw.text((86,event_y), data.get("event_label","Barcelona 3–1 Atlético Madrid"),
              font=font(30,True), fill=(*WHITE,255))
    draw.text((86,event_y+54), data.get("date_label","11 JANUARY 2015"),
              font=font(23), fill=(*MUTED,255))

    footer_y = 1650
    draw.rounded_rectangle((82,footer_y,1118,1718),radius=14,
                           fill=(8,15,29,220),outline=(*GOLD,150),width=2)
    draw.text((104,footer_y+21), "LAYOUT STUDY • NOT APPROVED ARTWORK",
              font=font(19,True), fill=(*MUTED,255))
    output = Path(output)
    output.parent.mkdir(parents=True,exist_ok=True)
    card.convert("RGB").save(output,"PNG",optimize=True)
    return output


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--artwork",required=True,type=Path)
    parser.add_argument("--data",required=True,type=Path)
    parser.add_argument("--output",required=True,type=Path)
    args=parser.parse_args()
    render(args.artwork,args.output,json.loads(args.data.read_text(encoding="utf-8")))


if __name__=="__main__":
    main()
