#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0 (see ../../../LICENSE).
# Tiny self-signed HTTPS server for the G R5 TLS test. GET / -> 200 "tls-ok".
# Args: <port> <certfile> <keyfile> [<bind address>, default 127.0.0.1; 0.0.0.0 for the TouchPad] [--root DIR]
# --root DIR (2026-11-28, cavekit-login-autofill.md R4: a login page under a padlock): any other path is a file of DIR,
# never one outside it (the path resolved and checked), with its type; "/" stays "tls-ok".
import sys, ssl, os, mimetypes
from urllib.parse import unquote, urlparse
from http.server import BaseHTTPRequestHandler, HTTPServer

ROOT = None

class H(BaseHTTPRequestHandler):
    def answer(self, code, ctype, body):
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)
    def do_GET(self):
        p = urlparse(self.path).path
        if ROOT and p != "/":
            f = os.path.realpath(os.path.join(ROOT, unquote(p).lstrip("/")))
            if f.startswith(ROOT + os.sep) and os.path.isfile(f):
                t = mimetypes.guess_type(f)[0] or "application/octet-stream"
                if t.startswith("text/"): t += "; charset=utf-8"
                with open(f, "rb") as fh: return self.answer(200, t, fh.read())
            return self.answer(404, "text/plain", b"not here")
        self.answer(200, "text/html", b"<title>TLS</title><body>tls-ok</body>")
    def log_message(self, *a):
        pass

if __name__ == "__main__":
    if "--root" in sys.argv:
        i = sys.argv.index("--root"); ROOT = os.path.realpath(sys.argv[i + 1]); del sys.argv[i:i + 2]
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 18443
    cert = sys.argv[2] if len(sys.argv) > 2 else "cert.pem"
    key = sys.argv[3] if len(sys.argv) > 3 else "key.pem"
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.load_cert_chain(cert, key)
    host = sys.argv[4] if len(sys.argv) > 4 else "127.0.0.1"
    srv = HTTPServer((host, port), H)
    srv.socket = ctx.wrap_socket(srv.socket, server_side=True)
    srv.serve_forever()
