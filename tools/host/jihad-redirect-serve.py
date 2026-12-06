#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# jihad-redirect-serve.py (T-714): a server's redirect to a mailto:, tel: or sms: address, for the email and phone links'
# scripts (cavekit-email-phone-links.md R4, R6: "a server's redirect to a mailto: address opens the Email app; the page
# the person was on stays"). A fixed table, never an address from the request (no open redirect): made-up addresses and
# numbers only, each holding "zandavel" or "312-555-01" as the scripts' log checks expect.
#   jihad-redirect-serve.py [PORT [ADDRESS]]     default 8087 on 192.168.1.245 (the host's address the device reaches)
#   GET or HEAD /r/mail | /r/tel | /r/sms        302 Found to the table's address, no body, no-store; any other path 404
# It logs nothing (a request's line would be the round's only copy of the address on the host). Started and stopped by
# tools/device/finger/suite/fixtures/redirect-server.sh.
import http.server, socketserver, sys

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 8087
ADDR = sys.argv[2] if len(sys.argv) > 2 else "192.168.1.245"
TO = {
    "/r/mail": "mailto:redirect.zandavel@example.com?subject=zandavel%20redirect",
    "/r/tel": "tel:+1-312-555-0171",
    "/r/sms": "sms:+1-312-555-0172?body=zandavel%20redirect%20text",
}

class H(http.server.BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    def log_message(self, *a): pass
    def do_HEAD(self): self.answer()
    def do_GET(self): self.answer()
    def answer(self):
        to = TO.get(self.path.split("?", 1)[0])
        self.send_response(302 if to else 404)
        if to: self.send_header("Location", to)
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", "0")
        self.end_headers()

class S(socketserver.ThreadingMixIn, http.server.HTTPServer):
    daemon_threads = True
    allow_reuse_address = True

if __name__ == "__main__":
    S((ADDR, PORT), H).serve_forever()
