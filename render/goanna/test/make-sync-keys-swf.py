#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# Jihad Browser: a SWF of five keys, each sounding the instant it is drawn pressed (cavekit-flash.md R14, T-584).
#
# WHY. A real title's tap-to-sound reading mixes the browser's audio path with the title's own sound: the piano's notes
# came 49-74 ms after their key with the ALSA shim, impossible-quiz's 235 ms, and the quiz's press sounds are MP3 at
# 11.025 kHz whose decode begins ~147 ms in (SeekSamples is meant to skip that; whether the device's player does is not
# known). This control asset tells the causes apart: every key is a button whose DOWN state is white (black up and
# over) and whose press sound (DefineButtonSound's OverUpToOverDown) starts at its very first sample:
#   key 0  PCM 44.1 kHz      key 1  PCM 11.025 kHz            (the sample rate alone: no codec, no lead)
#   key 2  MP3 44.1 kHz      key 3  MP3 22.05 kHz   key 4  MP3 11.025 kHz
# Each MP3 is LAME through ffmpeg with no Xing/LAME info frame and no ID3, and SeekSamples = 1105 (LAME's 576 + the
# decoder's 529): a player that skips SeekSamples plays it from its first sample, one that does not plays 1105 samples
# of silence first (25, 50 and 100 ms at the three rates), so MP3 against PCM at one rate reads the skip.
# The tone: 1 kHz sine, 120 ms, 0.6 of full scale, a 4 ms fade out (no click at its end), none in.
#
# Stage 600 x 300 px; key k at x = 12 + 118 k, y = 50, 100 x 200 px (its centre 62 + 118 k, 150). No ActionScript.
# Usage: python3 -I render/goanna/test/make-sync-keys-swf.py [-o render/goanna/test/jihad-sync-keys.swf]
import argparse, math, os, struct, subprocess, sys, tempfile
import importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location("jihad_anim_swf", os.path.join(HERE, "make-anim-swf.py"))
_anim = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(_anim)
BitWriter, rect, tag, define_shape_rect, place_object2 = _anim.BitWriter, _anim.rect, _anim.tag, _anim.define_shape_rect, _anim.place_object2

TWIPS = 20
RATE_INDEX = {5512: 0, 11025: 1, 22050: 2, 44100: 3}
LAME_DELAY = 1105
KEYS = [("pcm", 44100), ("pcm", 11025), ("mp3", 44100), ("mp3", 22050), ("mp3", 11025)]


def tone(rate, ms=120, hz=1000, amp=0.6, fade_ms=4):
    n = int(rate * ms / 1000); f = int(rate * fade_ms / 1000); out = bytearray()
    for i in range(n):
        g = 1.0 if i < n - f else (n - i) / f
        out += struct.pack("<h", int(32767 * amp * g * math.sin(2 * math.pi * hz * i / rate)))
    return bytes(out), n


def sound_tag(sid, kind, rate, tmp):
    pcm, n = tone(rate)
    b = BitWriter()
    if kind == "pcm":
        b.ub(3, 4); b.ub(RATE_INDEX[rate], 2); b.ub(1, 1); b.ub(0, 1)
        return tag(14, struct.pack("<H", sid) + b.get() + struct.pack("<I", n) + pcm)
    raw = os.path.join(tmp, "t%d.raw" % rate); mp3 = os.path.join(tmp, "t%d.mp3" % rate)
    open(raw, "wb").write(pcm)
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "s16le", "-ar", str(rate), "-ac", "1", "-i", raw, "-c:a", "libmp3lame",
                    "-b:a", "64k" if rate > 22050 else "32k", "-write_xing", "0", "-id3v2_version", "0", "-f", "mp3", mp3], check=True)
    data = open(mp3, "rb").read()
    if data[:1] != b"\xff": raise SystemExit("the MP3 does not begin with a frame")
    b.ub(2, 4); b.ub(RATE_INDEX[rate], 2); b.ub(1, 1); b.ub(0, 1)
    return tag(14, struct.pack("<H", sid) + b.get() + struct.pack("<I", n) + struct.pack("<h", LAME_DELAY) + data)


def button_record(states, char_id, depth):
    # ButtonReserved(2) HasBlendMode HasFilterList HitTest Down Over Up; CharacterID; PlaceDepth; MATRIX; CXFORMWITHALPHA
    return bytes([states]) + struct.pack("<HH", char_id, depth) + b"\x00" + b"\x00"


def build(tmp):
    W, H = 600 * TWIPS, 300 * TWIPS
    body = tag(9, bytes([0x20, 0x20, 0x20]))                                 # a dark grey stage
    body += define_shape_rect(1, 100 * TWIPS, 200 * TWIPS, (0, 0, 0))          # the key up and over: black
    body += define_shape_rect(2, 100 * TWIPS, 200 * TWIPS, (255, 255, 255))    # the key down: white
    for k, (kind, rate) in enumerate(KEYS):
        sid, bid = 10 + k, 30 + k                                              # one dictionary: no id shared
        body += sound_tag(sid, kind, rate, tmp)
        recs = button_record(0b0011, 1, 1) + button_record(0b0100, 2, 1) + button_record(0b1000, 1, 2)
        body += tag(34, struct.pack("<H", bid) + b"\x00" + struct.pack("<H", 0) + recs + b"\x00")
        # DefineButtonSound: OverUpToIdle, IdleToOverUp, OverUpToOverDown (the press), OverDownToOverUp
        body += tag(17, struct.pack("<H", bid) + struct.pack("<H", 0) + struct.pack("<H", 0) + struct.pack("<H", sid) + b"\x00" + struct.pack("<H", 0))
        body += place_object2(10 + k, char_id=bid, translate=((12 + 118 * k) * TWIPS, 50 * TWIPS))
    body += tag(1, b"") + tag(0, b"")
    head = rect(0, W, 0, H) + struct.pack("<H", 30 * 256) + struct.pack("<H", 1)
    return b"FWS" + bytes([6]) + struct.pack("<I", 8 + len(head) + len(body)) + head + body


if __name__ == "__main__":
    ap = argparse.ArgumentParser(); ap.add_argument("-o", default=os.path.join(HERE, "jihad-sync-keys.swf")); o = ap.parse_args()
    with tempfile.TemporaryDirectory() as t: swf = build(t)
    open(o.o, "wb").write(swf); print("%s: %d bytes, %d keys" % (o.o, len(swf), len(KEYS)))
