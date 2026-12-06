#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# omx-picture-compare.py (T-695, cavekit-youtube-acceleration.md R1: "the picture right against software"): one
# picture as the TouchPad's hardware decoder gave it (tools/device/omx-probe, OMX_PROBE_DUMP) against the same picture
# of the same stream decoded by FFmpeg on the host.
#
#   omx-picture-compare.py RAW WIDTH HEIGHT FORMAT STREAM TIME_US [OUT.png]
#     RAW      the dump (the decoder's buffer from its offset, its filled length)
#     FORMAT   tile  (0x7FA30C03: 64x32 tiles in Z order, luma then chroma, each plane rounded up to 8192 bytes)
#              nv12  (0x15: linear, luma rows of STRIDE then interleaved chroma rows; STRIDE and SLICE by the
#                     environment, OMX_STRIDE and OMX_SLICE, else the width and height rounded up to 32 and 16)
#     TIME_US  the dump's time as the probe printed it: the picture is the stream's (TIME_US * 30 / 1e6)-th
# Prints, for luma and each chroma plane, the largest and the mean difference and how many samples differ, with the
# chroma read as CbCr and as CrCb (which order the device writes is one of the things asked). H.264 decoding is exact:
# two right decoders give the same samples, so anything but 0 is a layout error or a wrong picture.
#
# The tile layout is from the kernel's description of V4L2_PIX_FMT_NV12MT (Documentation: pixfmt-nv12mt): tiles of
# 64x32 samples; the tile rows are taken in pairs and within a pair the tiles run in a Z (two of the upper row, four
# of the lower, four of the upper, and so on, the first step two); a last unpaired row runs straight.
import os, subprocess, sys
import numpy as np

TW, TH = 64, 32

def tile_index(x, y, w, h):
    # the place in the stored order of the tile in column x of row y, a plane of w columns (even) and h rows
    if (h & 1) and y == h - 1: return y * w + x        # the unpaired last row: straight
    base = (y & ~1) * w                                 # the pair's first place
    if y & 1: return base + x + (x & ~3) + 2            # the lower row: 2 3 4 5, 10 11 12 13, ...
    return base + x + ((x + 2) & ~3)                    # the upper row: 0 1, 6 7 8 9, 14 15, ...

def detile_plane(buf, width, rows):
    # buf: the plane's bytes; returns rows x width samples (bytes for luma, interleaved pairs for chroma)
    w = -(-width // TW); w += w & 1
    h = -(-rows // TH)
    out = np.zeros((h * TH, w * TW), np.uint8)
    for y in range(h):
        for x in range(w):
            i = tile_index(x, y, w, h) * TW * TH
            t = buf[i:i + TW * TH]
            if len(t) < TW * TH: continue
            out[y * TH:(y + 1) * TH, x * TW:(x + 1) * TW] = np.frombuffer(t, np.uint8).reshape(TH, TW)
    return out[:rows, :width], w * h * TW * TH

def round_up(n, m): return -(-n // m) * m

def main():
    raw, W, H, fmt, stream, t_us = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4], sys.argv[5], int(sys.argv[6])
    d = open(raw, "rb").read()
    if fmt == "tile":
        y, ylen = detile_plane(d, W, H)
        coff = round_up(ylen, 8192)
        c, clen = detile_plane(d[coff:], W, (H + 1) // 2)
        print("tile: luma %d B (to %d), chroma %d B from %d; the dump %d B (the layout's %d)" % (ylen, coff, clen, coff, len(d), coff + round_up(clen, 8192)))
    else:
        stride = int(os.environ.get("OMX_STRIDE", round_up(W, 32))); slice_h = int(os.environ.get("OMX_SLICE", round_up(H, 16)))
        y = np.frombuffer(d[:stride * H], np.uint8).reshape(H, stride)[:, :W]
        cr = (H + 1) // 2
        c = np.frombuffer(d[stride * slice_h:stride * slice_h + stride * cr], np.uint8).reshape(cr, stride)[:, :W]
        print("nv12: stride %d, slice %d; the dump %d B (the layout's %d)" % (stride, slice_h, len(d), stride * slice_h * 3 // 2))
    n = round(t_us * 30 / 1e6)
    ref = subprocess.run(["ffmpeg", "-v", "error", "-i", stream, "-vf", "select=eq(n\\,%d)" % n, "-vframes", "1", "-pix_fmt", "nv12", "-f", "rawvideo", "-"],
                         stdout=subprocess.PIPE).stdout
    if len(ref) < W * H * 3 // 2: print("FAIL FFmpeg gave no picture %d of %s" % (n, stream)); return 1
    ry = np.frombuffer(ref[:W * H], np.uint8).reshape(H, W)
    rc = np.frombuffer(ref[W * H:W * H + W * (H // 2)], np.uint8).reshape(H // 2, W)
    def diff(name, a, b):
        e = np.abs(a.astype(np.int16) - b.astype(np.int16))
        print("  %-22s largest %3d, mean %.3f, differing %d of %d" % (name, e.max(), e.mean(), int((e > 0).sum()), e.size))
        return int(e.max())
    print("picture %d (time %d us) against FFmpeg's:" % (n, t_us))
    worst = diff("luma", y, ry)
    c = c[:H // 2]
    a = max(diff("Cb (chroma as CbCr)", c[:, 0::2], rc[:, 0::2]), diff("Cr (chroma as CbCr)", c[:, 1::2], rc[:, 1::2]))
    b = max(diff("Cb (chroma as CrCb)", c[:, 1::2], rc[:, 0::2]), diff("Cr (chroma as CrCb)", c[:, 0::2], rc[:, 1::2]))
    order = "CbCr" if a <= b else "CrCb"
    print("  the chroma's order: %s; the picture %s" % (order, "EXACT" if max(worst, min(a, b)) == 0 else "differs (largest %d)" % max(worst, min(a, b))))
    # the neighbours, when it differs: a wrong picture reads as another one's exact samples
    if worst:
        for k in (n - 2, n - 1, n + 1, n + 2):
            if k < 0: continue
            r2 = subprocess.run(["ffmpeg", "-v", "error", "-i", stream, "-vf", "select=eq(n\\,%d)" % k, "-vframes", "1", "-pix_fmt", "nv12", "-f", "rawvideo", "-"],
                                stdout=subprocess.PIPE).stdout
            if len(r2) >= W * H:
                e = np.abs(y.astype(np.int16) - np.frombuffer(r2[:W * H], np.uint8).reshape(H, W).astype(np.int16))
                print("  against picture %d's luma: largest %d, mean %.3f" % (k, e.max(), e.mean()))
    if len(sys.argv) > 7:
        from PIL import Image
        cb, cr_ = (c[:, 0::2], c[:, 1::2]) if order == "CbCr" else (c[:, 1::2], c[:, 0::2])
        img = Image.merge("YCbCr", [Image.fromarray(np.ascontiguousarray(y)), Image.fromarray(np.ascontiguousarray(cb)).resize((W, H), Image.NEAREST),
                                    Image.fromarray(np.ascontiguousarray(cr_)).resize((W, H), Image.NEAREST)]).convert("RGB")
        img.save(sys.argv[7]); print("  written:", sys.argv[7])
    return 0 if max(worst, min(a, b)) == 0 else 1

if __name__ == "__main__": sys.exit(main())
