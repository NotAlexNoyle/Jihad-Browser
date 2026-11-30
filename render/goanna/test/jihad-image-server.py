#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. MPL-2.0.
#
# jihad-image-server.py: the images of cavekit-image-menu.md (T-693) that a static server cannot give. Every picture is
# drawn at start (Pillow) and never stored in the repository.
#
#   python3 -I render/goanna/test/jihad-image-server.py [port] [logfile]      (default 8079)
#   on the device: http://<host ip>:8079/
#
# Pages:
#   /            the kinds page (jihad-image-kinds): each kind at a fixed place, see KINDS below; it sets the gate's
#                cookie in its own answer, so its gated image loads with it
#   /log         every request so far (path, whether the gate's cookie came, the answer), as text
#   /clear       empties the log
#   /empty       204, no page: the login kit's submission that brings no page (jihad-login-script.html?mode=nopage, T-686)
#   /download    200 with Content-Disposition: attachment, a download and no page (jihad-login-script.html?mode=download)
#   any other    the files of this folder (render/goanna/test), so this server is also the second origin of
#                tools/device/finger/suite/fixtures/second-origin.sh (the same port)
# Images:
#   /img/plain.png           a 64x48 PNG
#   /img/gated.png           200 with the cookie jihadgate=1, else 403: saved from what the engine already loaded,
#                            a save that asks again without the page's cookies gets nothing
#   /img/anim.gif            three frames, 300 ms each (saved as the GIF the server sent, not a frame of it)
#   /img/slow.gif            two frames: red for 300 ms, then blue for ten minutes, no loop (the frame shown is the second)
#   /img/large.png           6000x4000 (drawn small on the page)
#   /img/hostile.png         its Content-Disposition names ../../.jihad-evil.png
#   /img/..%2F..%2F.hidden.png  an address whose file name would leave the folder and hide the file
#   /img/frame.html          a page for the other-origin frame (served from this port, the kinds page from 8077 frames
#                            it, or the page here frames 8077's): an <img> of plain.png at its top left
import sys, io, os, time, threading, mimetypes
from http.server import ThreadingHTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, unquote

HERE = os.path.realpath(os.path.dirname(os.path.abspath(__file__)))

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 8079
LOGFILE = sys.argv[2] if len(sys.argv) > 2 else None
LOG = []
LOCK = threading.Lock()


def record(line):
    line = time.strftime("%H:%M:%S ") + line
    with LOCK:
        LOG.append(line)
        if LOGFILE:
            with open(LOGFILE, "a") as f: f.write(line + "\n")


def pictures():
    from PIL import Image, ImageDraw
    def png(img):
        b = io.BytesIO(); img.save(b, "PNG"); return b.getvalue()
    out = {}
    im = Image.new("RGB", (64, 48), (40, 120, 200)); d = ImageDraw.Draw(im); d.rectangle((8, 8, 55, 39), fill=(250, 200, 40))
    out["plain.png"] = ("image/png", png(im))
    im = Image.new("RGB", (64, 48), (200, 40, 40)); ImageDraw.Draw(im).ellipse((8, 4, 55, 43), fill=(255, 255, 255))
    out["gated.png"] = ("image/png", png(im))
    frames = []
    for i, c in enumerate([(220, 40, 40), (40, 180, 60), (40, 80, 220)]):
        f = Image.new("P", (64, 48)); f.putpalette([*c, 255, 255, 255] + [0] * 762)
        ImageDraw.Draw(f).rectangle((4 + 16 * i, 12, 19 + 16 * i, 35), fill=1); frames.append(f)
    b = io.BytesIO(); frames[0].save(b, "GIF", save_all=True, append_images=frames[1:], duration=300, loop=0)
    out["anim.gif"] = ("image/gif", b.getvalue())
    # two frames, the first red for 300 ms, the second blue and staying (no loop): what stands on the screen after the
    # first second is the second frame, which is what Copy Image must take (cavekit-image-menu.md R2)
    frames = []
    for c in [(220, 40, 40), (40, 80, 220)]:
        f = Image.new("P", (64, 48)); f.putpalette([*c] + [0] * 765); frames.append(f)
    b = io.BytesIO(); frames[0].save(b, "GIF", save_all=True, append_images=frames[1:], duration=[300, 600000])
    out["slow.gif"] = ("image/gif", b.getvalue())
    im = Image.new("RGB", (6000, 4000), (30, 30, 30)); d = ImageDraw.Draw(im)
    for k in range(0, 6000, 500): d.rectangle((k, 0, k + 249, 3999), fill=(60 + k // 40, 90, 140))
    out["large.png"] = ("image/png", png(im))
    im = Image.new("RGB", (64, 48), (90, 30, 140)); ImageDraw.Draw(im).line((0, 0, 63, 47), fill=(255, 255, 0), width=5)
    out["hostile.png"] = ("image/png", png(im))
    out["..%2F..%2F.hidden.png"] = ("image/png", png(im))
    return out


PICS = pictures()

FRAME = b"""<!doctype html><meta charset="utf-8"><body style="margin:0"><img src="/img/plain.png" width="200" height="150" style="display:block"></body>"""

# KINDS: each at a fixed place of the document (CSS px, width=device-width, the page not scaled)
#   #linked  20,100  200x150  an <img> inside a link
#   #blob   240,100  200x150  an <img> of a blob: PNG made by the page's script from a canvas
#   #gated   20,300  200x150  the cookie-gated PNG
#   #anim   240,300  200x150  the animated GIF
#   #large   20,500  200x150  the 6000x4000 PNG
#   #xframe 240,500  200x150  an <iframe> of another origin (this host's port 8077) holding an <img> at its top left
#   #hostile 20,700  200x150  the PNG whose server names ../../.jihad-evil.png
#   #hidden 240,700  200x150  the PNG whose address's file name is ../../.hidden.png
#   #state   20,880           "loaded" once every image has loaded (blob: included)
PAGE = """<!doctype html><html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>jihad-image-kinds</title>
<style>body{margin:0;background:#fff;font:16px sans-serif} .at{position:absolute;width:200px;height:150px;margin:0;padding:0;border:0;display:block}</style></head><body>
<a href="/img/frame.html"><img id="linked" class="at" style="left:20px;top:100px" src="/img/plain.png" alt="linked"></a>
<img id="blob" class="at" style="left:240px;top:100px" alt="blob">
<img id="gated" class="at" style="left:20px;top:300px" src="/img/gated.png" alt="gated">
<img id="anim" class="at" style="left:240px;top:300px" src="/img/anim.gif" alt="anim">
<img id="large" class="at" style="left:20px;top:500px" src="/img/large.png" alt="large">
<iframe id="xframe" class="at" style="left:240px;top:500px" src="http://%(host)s:8077/jihad-im-xframe.html"></iframe>
<img id="hostile" class="at" style="left:20px;top:700px" src="/img/hostile.png" alt="hostile">
<img id="hidden" class="at" style="left:240px;top:700px" src="/img/..%%2F..%%2F.hidden.png" alt="hidden">
<div id="state" style="position:absolute;left:20px;top:880px">-</div>
<script>
var c = document.createElement("canvas"); c.width = 32; c.height = 24;
var g = c.getContext("2d"); g.fillStyle = "#0a8"; g.fillRect(0, 0, 32, 24); g.fillStyle = "#fff"; g.fillRect(8, 6, 16, 12);
c.toBlob(function (b) { document.getElementById("blob").src = URL.createObjectURL(b); }, "image/png");
function ready() {
  var all = document.images, n = 0;
  for (var i = 0; i < all.length; i++) if (all[i].complete && all[i].naturalWidth > 0) n++;
  document.getElementById("state").textContent = n === all.length && all.length === 7 ? "loaded" : ("images " + n + "/" + all.length);
}
setInterval(ready, 300);
</script></body></html>"""


class H(BaseHTTPRequestHandler):
    def log_message(self, *a): pass

    def answer(self, code, ctype, body, extra=()):
        self.send_response(code); self.send_header("Content-Type", ctype); self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "max-age=600")
        for k, v in extra: self.send_header(k, v)
        self.end_headers(); self.wfile.write(body)
        record("%s %d cookie=%d" % (self.path, code, 1 if "jihadgate=1" in (self.headers.get("Cookie") or "") else 0))

    def do_GET(self):
        p = urlparse(self.path).path
        if p == "/log": b = ("\n".join(LOG) + "\n").encode(); self.send_response(200); self.send_header("Content-Type", "text/plain"); self.send_header("Content-Length", str(len(b))); self.end_headers(); self.wfile.write(b); return
        if p == "/clear":
            with LOCK: LOG.clear()
            self.send_response(204); self.end_headers(); return
        if p == "/empty":
            self.send_response(204); self.end_headers(); record("/empty 204"); return
        if p == "/download":
            body = b"A receipt the login kit's download test asked for.\n"
            self.send_response(200); self.send_header("Content-Type", "application/octet-stream")
            self.send_header("Content-Disposition", 'attachment; filename="jihad-login-receipt.txt"')
            self.send_header("Content-Length", str(len(body))); self.end_headers(); self.wfile.write(body)
            record("/download 200 attachment"); return
        if p == "/":
            host = (self.headers.get("Host") or "192.168.1.245").split(":")[0]
            return self.answer(200, "text/html; charset=utf-8", (PAGE % {"host": host}).encode(), [("Set-Cookie", "jihadgate=1; Path=/img")])
        if p == "/img/frame.html": return self.answer(200, "text/html; charset=utf-8", FRAME)
        if p.startswith("/img/"):
            name = p[5:]
            if name not in PICS: return self.answer(404, "text/plain", b"no such image")
            if name == "gated.png" and "jihadgate=1" not in (self.headers.get("Cookie") or ""): return self.answer(403, "text/plain", b"the gate's cookie is missing")
            ctype, body = PICS[name]
            extra = [("Content-Disposition", 'inline; filename="../../.jihad-evil.png"')] if name == "hostile.png" else []
            return self.answer(200, ctype, body, extra)
        # Any other path: the test pages of this folder, as the second-origin fixture's static server gives them (both
        # want port 8079: a login form in a frame of another origin, cavekit-site-data.md R1). Never outside the folder.
        f = os.path.realpath(os.path.join(HERE, unquote(p).lstrip("/")))
        if f.startswith(HERE + os.sep) and os.path.isfile(f):
            with open(f, "rb") as fh: body = fh.read()
            ctype = mimetypes.guess_type(f)[0] or "application/octet-stream"
            if ctype.startswith("text/") or ctype in ("application/javascript", "application/json"): ctype += "; charset=utf-8"
            self.send_response(200); self.send_header("Content-Type", ctype); self.send_header("Content-Length", str(len(body)))
            self.end_headers(); self.wfile.write(body); record("%s 200 (file)" % self.path); return
        self.answer(404, "text/plain", b"not here")


if __name__ == "__main__":
    ThreadingHTTPServer(("0.0.0.0", PORT), H).serve_forever()
