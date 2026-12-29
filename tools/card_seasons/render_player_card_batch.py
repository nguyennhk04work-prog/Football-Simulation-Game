#!/usr/bin/env python3
"""Render data-driven Player Card layout studies from verified real-photo assets.

This renderer deliberately separates player/event metadata from layout variants.
It does not synthesize artwork, player attributes, ratings, rarity, or season names.
"""
import argparse
import json
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageOps

W, H = 1200, 1800
PALETTES = {
    "midnight_gold": ((8, 15, 29), (216, 182, 107), (244, 246, 250)),
    "royal_blue": ((7, 24, 55), (74, 153, 235), (245, 249, 255)),
    "crimson": ((39, 9, 20), (220, 70, 90), (255, 244, 246)),
    "emerald": ((5, 35, 29), (75, 190, 145), (240, 255, 248)),
    "ivory": ((35, 32, 25), (195, 153, 82), (255, 250, 235)),
    "monochrome": ((18, 20, 24), (205, 210, 218), (250, 250, 252)),
    "violet": ((25, 12, 47), (164, 116, 230), (250, 245, 255)),
    "electric": ((5, 20, 30), (60, 220, 220), (240, 255, 255)),
    "retro": ((44, 27, 15), (220, 151, 76), (255, 241, 218)),
    "stadium": ((10, 28, 25), (185, 220, 105), (250, 255, 240)),
}
LAYOUTS = {
    "hero": ("hero", "large single-image hero"),
    "editorial": ("editorial", "editorial split composition"),
    "minimal": ("minimal", "minimal typography-first"),
    "frame": ("frame", "double-frame artwork"),
    "immersive": ("immersive", "full-bleed immersive artwork"),
    "classic": ("classic", "classic centered card"),
    "stateless": ("stateless", "artwork-led, no fabricated stats"),
    "cinematic": ("cinematic", "cinematic wide crop"),
    "poster": ("poster", "match-poster hierarchy"),
    "gallery": ("gallery", "gallery caption composition"),
}


def font(size, bold=False):
    paths = (["/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
              "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf"] if bold else
             ["/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
              "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf"])
    for path in paths:
        if Path(path).exists():
            return ImageFont.truetype(path, size)
    return ImageFont.load_default()


def fit_text(draw, text, max_width, size, bold=False):
    while size > 20 and draw.textbbox((0, 0), text, font=font(size, bold))[2] > max_width:
        size -= 2
    return font(size, bold)


def render(artwork, output, data):
    with Image.open(artwork) as src:
        photo = ImageOps.exif_transpose(src).convert("RGB")
    layout = data.get("layout", "hero")
    palette = data.get("palette", "midnight_gold")
    if layout not in LAYOUTS or palette not in PALETTES:
        raise ValueError("Unknown layout or palette")
    bgc, accent, fg = PALETTES[palette]
    name = data.get("player_name", "").strip()
    if not name:
        raise ValueError("player_name is required; do not use placeholder player identities")
    series = data.get("series_label", "UNASSIGNED SERIES")
    club = data.get("club_label", "")
    subtitle = data.get("subtitle", "")
    event = data.get("event_label", "")
    date = data.get("date_label", "")
    # subdued background uses the real source photo only
    bg = ImageOps.fit(photo, (W, H), method=Image.Resampling.LANCZOS)
    bg = Image.blend(bg.filter(ImageFilter.GaussianBlur(36)),
                     Image.new("RGB", (W, H), bgc), 0.84)
    card = bg.convert("RGBA")
    d = ImageDraw.Draw(card)
    d.rounded_rectangle((24,24,1176,1776), radius=38, outline=(*accent,255), width=5)
    d.text((76,72), series.upper(), font=font(30,True), fill=(*accent,255))
    if club:
        d.text((78,124), club.upper(), font=font(22), fill=(*fg,220))
    d.line((76,176,1124,176), fill=(*accent,190), width=3)

    if layout == "immersive":
        box=(48,210,1152,1310)
        art=ImageOps.fit(photo,(box[2]-box[0],box[3]-box[1]),method=Image.Resampling.LANCZOS)
    elif layout in ("cinematic","poster"):
        box=(76,260,1124,1050)
        art=ImageOps.fit(photo,(box[2]-box[0],box[3]-box[1]),method=Image.Resampling.LANCZOS)
    elif layout == "editorial":
        box=(420,240,1124,1260)
        art=ImageOps.fit(photo,(box[2]-box[0],box[3]-box[1]),method=Image.Resampling.LANCZOS)
    elif layout == "minimal":
        box=(120,280,1080,1180)
        art=ImageOps.contain(photo,(box[2]-box[0],box[3]-box[1]),method=Image.Resampling.LANCZOS)
        holder=Image.new("RGB",(box[2]-box[0],box[3]-box[1]),bgc)
        holder.paste(art,((holder.width-art.width)//2,(holder.height-art.height)//2))
        art=holder
    else:
        box=(76,230,1124,1230)
        art=ImageOps.fit(photo,(box[2]-box[0],box[3]-box[1]),method=Image.Resampling.LANCZOS)
    if layout == "frame":
        d.rectangle((box[0]-14,box[1]-14,box[2]+14,box[3]+14),outline=(*fg,180),width=3)
    card.alpha_composite(art.convert("RGBA"),(box[0],box[1]))
    d=ImageDraw.Draw(card)
    d.rectangle(box,outline=(*accent,240),width=4)
    text_x = 76 if layout != "editorial" else 76
    text_y = 1300 if layout not in ("immersive","editorial") else 1320
    if layout == "editorial":
        text_y=280
        d.text((text_x,text_y),name,font=fit_text(d,name,320,52,True),fill=(*fg,255))
        text_y=390
    else:
        d.text((text_x,text_y),name,font=fit_text(d,name,1040,68,True),fill=(*fg,255))
        text_y += 94
    if subtitle:
        d.text((text_x,text_y),subtitle.upper(),font=fit_text(d,subtitle,1020,25,True),fill=(*accent,255))
        text_y += 62
    d.line((76,text_y,1124,text_y),fill=(*fg,100),width=2)
    text_y += 42
    if event:
        d.text((78,text_y),event,font=fit_text(d,event,1020,30,True),fill=(*fg,255))
        text_y += 56
    if date:
        d.text((78,text_y),date,font=font(23),fill=(*fg,210))
    footer="LAYOUT STUDY • NOT APPROVED ARTWORK"
    d.rounded_rectangle((76,1640,1124,1720),radius=14,fill=(*bgc,225),outline=(*accent,160),width=2)
    d.text((98,1665),footer,font=font(20,True),fill=(*fg,220))
    output=Path(output); output.parent.mkdir(parents=True,exist_ok=True)
    card.convert("RGB").save(output,"PNG",optimize=True)
    return output


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--artwork",required=True,type=Path)
    p.add_argument("--data",required=True,type=Path)
    p.add_argument("--output",required=True,type=Path)
    a=p.parse_args()
    render(a.artwork,a.output,json.loads(a.data.read_text(encoding="utf-8")))


if __name__=="__main__":
    main()
