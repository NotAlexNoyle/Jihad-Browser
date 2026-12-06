#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# bench-check.py imap|smtp HOST PORT USER PASSWORD_FILE (host side, run by mail-bench.sh with python3 -I):
#   imap: a LOGIN with the run's password succeeds and the folders the Email app looks for are listed (INBOX, Drafts,
#         Sent, Trash); a LOGIN with a wrong password is refused (the password is what lets the account in)
#   smtp: EHLO, AUTH with the run's password when the server offers it, one message from the bench address to itself
#         accepted (250), QUIT
# The password is read from its file and never printed. Exit 0 when every step held, 1 otherwise.
import imaplib
import smtplib
import socket
import sys
from email.message import EmailMessage


def fail(what):
    print(f"bench check: {what}")
    sys.exit(1)


def imap(host, port, user, pw):
    try:
        m = imaplib.IMAP4(host, port, timeout=10)
    except OSError as e:
        fail(f"imap {host}:{port} did not connect ({e.__class__.__name__})")
    try:
        caps = m.capabilities
        if "LOGINDISABLED" in caps:
            fail("imap advertises LOGINDISABLED: the device's transport could not log in")
        typ, _ = m.login(user, pw)
        if typ != "OK":
            fail(f"imap login answered {typ}")
        typ, rows = m.list()
        if typ != "OK":
            fail(f"imap LIST answered {typ}")
        names = set()
        for r in rows:
            s = r.decode("utf-8", "replace") if isinstance(r, bytes) else str(r)
            names.add(s.rsplit(" ", 1)[-1].strip('"'))
        missing = [n for n in ("INBOX", "Drafts", "Sent", "Trash") if n not in names]
        if missing:
            fail(f"imap folders missing: {' '.join(missing)} (listed: {' '.join(sorted(names))})")
        typ, data = m.select("INBOX", readonly=True)
        if typ != "OK":
            fail(f"imap SELECT INBOX answered {typ}")
        m.logout()
    except imaplib.IMAP4.error as e:
        fail(f"imap refused the run's password or a command ({str(e)[:80]})")
    # the wrong password: refused
    m = imaplib.IMAP4(host, port, timeout=10)
    try:
        m.login(user, pw + "-wrong")
        m.logout()
        fail("imap let a wrong password in")
    except imaplib.IMAP4.error:
        pass
    finally:
        try:
            m.shutdown()
        except OSError:
            pass
    print(f"bench check: imap {host}:{port} ok (login as the bench user, INBOX Drafts Sent Trash listed, "
          f"a wrong password refused)")


def smtp(host, port, user, pw):
    try:
        s = smtplib.SMTP(host, port, timeout=10)
    except (OSError, smtplib.SMTPException) as e:
        fail(f"smtp {host}:{port} did not connect ({e.__class__.__name__})")
    try:
        code, _ = s.ehlo("jihad-bench-check")
        if code != 250:
            fail(f"smtp EHLO answered {code}")
        authed = "no AUTH offered"
        if s.has_extn("auth"):
            s.login(user, pw)
            authed = "AUTH accepted"
        msg = EmailMessage()
        msg["From"] = user
        msg["To"] = user
        msg["Subject"] = "mail bench check"
        msg.set_content("The mail bench's host check. Nothing to read.\n")
        refused = s.send_message(msg)
        if refused:
            fail(f"smtp refused recipients: {len(refused)}")
        s.quit()
    except smtplib.SMTPException as e:
        fail(f"smtp did not take the message ({e.__class__.__name__})")
    print(f"bench check: smtp {host}:{port} ok ({authed}, one message accepted)")


def main():
    if len(sys.argv) != 6 or sys.argv[1] not in ("imap", "smtp"):
        print("usage: bench-check.py imap|smtp HOST PORT USER PASSWORD_FILE")
        sys.exit(2)
    what, host, port, user, pwf = sys.argv[1:]
    with open(pwf, encoding="ascii") as f:
        pw = f.read().strip()
    if not pw:
        fail("the password file is empty")
    socket.setdefaulttimeout(10)
    (imap if what == "imap" else smtp)(host, int(port), user, pw)


main()
