#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# range-serve.py (T-695): a directory over HTTP with byte ranges, for the engine's <video> tests. A page's video
# element seeks by asking for ranges of its file (as YouTube's servers answer them); python's http.server answers
# every range with the whole file, and the element then seeks only inside what it has already read.
#   range-serve.py [PORT [DIR]]     default 8078, render/goanna/test
# One file a request, GET and HEAD, "Range: bytes=A-B", "A-" and "-N"; no listing of directories.
import http.server, os, re, socketserver, sys

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 8078
ROOT = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "render", "goanna", "test"))
TYPES = {".html": "text/html; charset=utf-8", ".mp4": "video/mp4", ".webm": "video/webm", ".js": "text/javascript", ".ogg": "audio/ogg", ".m4s": "video/iso.segment", ".json": "application/json"}

class H(http.server.BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    def log_message(self, *a): pass
    def do_HEAD(self): self.answer(False)
    def do_GET(self): self.answer(True)
    def answer(self, body):
        path = os.path.abspath(os.path.join(ROOT, self.path.split("?", 1)[0].lstrip("/")))
        if not path.startswith(ROOT + os.sep) or not os.path.isfile(path):
            self.send_response(404); self.send_header("Content-Length", "0"); self.end_headers(); return
        size = os.path.getsize(path); a, b, code = 0, size - 1, 200
        m = re.match(r"bytes=(\d*)-(\d*)$", self.headers.get("Range", "").strip())
        if m and (m.group(1) or m.group(2)):
            if m.group(1): a = int(m.group(1)); b = min(int(m.group(2)), size - 1) if m.group(2) else size - 1
            else: a = max(0, size - int(m.group(2)))
            if a > b or a >= size:
                self.send_response(416); self.send_header("Content-Range", "bytes */%d" % size); self.send_header("Content-Length", "0"); self.end_headers(); return
            code = 206
        self.send_response(code)
        self.send_header("Content-Type", TYPES.get(os.path.splitext(path)[1], "application/octet-stream"))
        self.send_header("Accept-Ranges", "bytes")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(b - a + 1))
        if code == 206: self.send_header("Content-Range", "bytes %d-%d/%d" % (a, b, size))
        self.end_headers()
        if not body: return
        try:
            with open(path, "rb") as f:
                f.seek(a); left = b - a + 1
                while left > 0:
                    d = f.read(min(65536, left))
                    if not d: break
                    self.wfile.write(d); left -= len(d)
        except (BrokenPipeError, ConnectionResetError): pass

class S(socketserver.ThreadingMixIn, http.server.HTTPServer):
    daemon_threads = True; allow_reuse_address = True

if __name__ == "__main__":
    S(("0.0.0.0", PORT), H).serve_forever()
