#!/usr/bin/env python3
# personal-link-clean-gen.py: writes personal-link-clean.json beside it, the cases the address a mailto:, sms: or tel:
# link's app is handed must pass (T-712, cavekit-email-phone-links.md R5): the daemon's CleanPersonalLink
# (render/goanna/JihadLinkParts.h, tested by personal_link_clean_test.cpp) and each shell's cleanPersonalLink (tested by
# personal_link_clean_test.cjs) give the same output for each. The expected outputs are written here by hand, or made
# here from the parts a case's link reads as (escaped by Python's own urllib), never by either implementation.
#
# A case: "input", "bound" (bytes), then "expected" (the address), "refused": true, or "other": true (not one of these
# schemes). "parts": what the address reads as (ReadLinkParts in the daemon; the Email app's MailtoURIParser for a
# mailto:): to, cc, bcc, subject, body (a mailto:'s body as the markup the Email app is given: entities and <br>),
# numbers. "app": where the Email app reads it otherwise, and why. A long text is written as a list of pieces, each a
# string or [string, count] (the string that many times).
import json
import os
from urllib.parse import quote

cases = []
FFFD = "�"


def add(name, inp, bound=8192, expected=None, refused=False, other=False, parts=None, app=None):
    c = {"name": name, "input": inp, "bound": bound}
    if refused:
        c["refused"] = True
    elif other:
        c["other"] = True
    else:
        c["expected"] = inp if expected is None else expected
    if parts is not None:
        c["parts"] = parts
    if app is not None:
        c["app"] = app
    cases.append(c)


# encodeURIComponent's set, in Python's own escaping ('@' kept in an address)
def enc(s):
    return quote(s, safe="-_.!~*'()")


def enc_addr(s):
    return quote(s, safe="-_.!~*'()@")


ENTITY = {"&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;", "\n": "<br>"}


def markup_tokens(text):
    """A body as the Email app's markup, one piece for each of its characters: the text shown as written, a line break
    a <br>, a tab and a space that follows a space or starts a line &nbsp; (the RichText folds them)."""
    out, line_start, after_space = [], True, False
    for ch in text:
        if ch == "\t" or (ch == " " and (line_start or after_space)):
            out.append("&nbsp;")
        else:
            out.append(ENTITY.get(ch, ch))
        line_start, after_space = ch == "\n", ch == " "
    return out


def markup(text):
    return "".join(markup_tokens(text))


def enc_body(text):
    return "".join(enc(t) for t in markup_tokens(text))


def mail_case(name, inp, to=(), cc=(), bcc=(), subject="", body="", app=None, bound=8192):
    """A mailto: case from what its link reads as (recipients' addresses, the subject's words, the body's text with its
    line breaks "\\n"): the expected address rebuilt from them, the parts as the Email app reads it."""
    out = "mailto:" + ",".join(enc_addr(a) for a in to)
    fields = []
    if cc:
        fields.append("cc=" + ",".join(enc_addr(a) for a in cc))
    if bcc:
        fields.append("bcc=" + ",".join(enc_addr(a) for a in bcc))
    if subject:
        fields.append("subject=" + enc(subject))
    if body:
        fields.append("body=" + enc_body(body))
    if fields:
        out += "?" + "&".join(fields)
    add(name, inp, bound=bound, expected=out,
        parts={"to": list(to), "cc": list(cc), "bcc": list(bcc), "subject": subject, "body": markup(body)}, app=app)


# --- mailto: recipients and fields
mail_case("field names in any case", "mailto:a@b.c?SUBJECT=Hi&Body=Yo&Cc=c@d.e&bCc=e@f.g&TO=h@i.j",
          ["a@b.c", "h@i.j"], ["c@d.e"], ["e@f.g"], "Hi", "Yo")
mail_case("field names escaped", "mailto:a@b.c?%73ubject=Hi&%42ODY=Yo&%74%6F=d@e.f", ["a@b.c", "d@e.f"], [], [], "Hi", "Yo")
mail_case("several to, cc and bcc, each in the link's order",
          "mailto:a@b.c,d@e.f?to=g@h.i&cc=j@k.l&to=m@n.o&bcc=p@q.r&cc=s@t.u&bcc=v@w.x",
          ["a@b.c", "d@e.f", "g@h.i", "m@n.o"], ["j@k.l", "s@t.u"], ["p@q.r", "v@w.x"])
mail_case("a bare mailto:", "mailto:")
mail_case("a bare mailto: in capitals", "MAILTO:")
mail_case("no recipient, a subject", "mailto:?subject=Hi", subject="Hi")
mail_case("no recipient, a to field", "mailto:?to=a@b.c", ["a@b.c"])
mail_case("every other field dropped",
          "mailto:a@b.c?attach=%2Fetc%2Fpasswd&from=x@y.z&account=1&in-reply-to=%3Cid@x%3E&X-Mailer=evil&attachment=/a"
          "&path=/b&newEmail=1&accountId=2&summary=s&text=t&recipients=r@s.t&subject=S", ["a@b.c"], subject="S")
mail_case("the first subject and the first body kept", "mailto:a@b.c?subject=One&body=First&subject=Two&body=Second",
          ["a@b.c"], subject="One", body="First")
mail_case("empty fields dropped", "mailto:a@b.c?subject=&body=&cc=&to=&bcc=", ["a@b.c"])
mail_case("an empty first subject is no subject, a later one not taken", "mailto:a@b.c?subject=&subject=Hi&body=x",
          ["a@b.c"], body="x")
mail_case("a field without '=', an empty name, empty fields", "mailto:a@b.c?subject&body=x&=y&&", ["a@b.c"], body="x")
mail_case("a fragment ends the link", "mailto:a@b.c?subject=Hi&body=Yo#frag", ["a@b.c"], subject="Hi", body="Yo")
mail_case("a fragment in the address part", "mailto:a@b.c#x?subject=Hi", ["a@b.c"])
mail_case("a '+' stays a '+'", "mailto:a+tag@b.c?subject=1+1&body=a+b%2B", ["a+tag@b.c"], subject="1+1", body="a+b+")
mail_case("a quoted name with an escaped comma: the address alone",
          "mailto:%22Doe%2C%20John%22%20%3Cj@d.c%3E,k@l.m?subject=x", ["j@d.c", "k@l.m"], subject="x")
mail_case("a recipient written with a name: the address alone", "mailto:Jane%20Doe%20%3Cjane@example.com%3E",
          ["jane@example.com"])
mail_case("a recipient with comments", "mailto:a@b.c%20(work),%22Q%22%20%3Cq@r.s%3E%20(home)", ["a@b.c (work)", "q@r.s"])
# a recipient the Email app would divide at its ',' or ';' (Composition.js splits the decoded To, Cc and Bcc) is left out
mail_case("an escaped comma in an address: left out", "mailto:a%2Cb@c.d,e@f.g", ["e@f.g"])
mail_case("a ';' in a quoted address: left out", "mailto:%22a;b%22@c.d?cc=x%3By@z.w,k@l.m&bcc=n@o.p", [], ["k@l.m"], ["n@o.p"])
mail_case("a comma in a comment: left out", "mailto:a@b.c%20(x%2C%20y),d@e.f", ["d@e.f"])
mail_case("a quoted name with a comma, its address kept", "mailto:%22Doe,%20J%22%20%3Cj@d.c%3E", ["j@d.c"])
mail_case("recipients the reader leaves out are dropped",
          "mailto:a@b.c,%0Aevil@x.y,%E2%80%AEmoc.x@y,?cc=c%00@d.e,f@g.h&bcc=%C0%AC@x.y", ["a@b.c"], ["f@g.h"])
mail_case("only recipients the reader leaves out: a bare mailto:", "mailto:%0Aa@b.c?cc=%00&bcc=%E2%80%8B")
mail_case("a recipient past the copy's bound is still handed on", ["mailto:", ["a", 4100], "@b.c"], ["a" * 4100 + "@b.c"])
mail_case("a '&' in the address part", "mailto:a&b@c.d?subject=x", ["a&b@c.d"], subject="x")
mail_case("mailto:// keeps its // in the address", "mailto://a@b.c", ["//a@b.c"])
mail_case("escaped and raw UTF-8", "mailto:%C3%A9@b.c?subject=%E2%82%AC%20caf%C3%A9&body=%F0%9F%98%80é€\U0001F600",
          ["é@b.c"], subject="€ café", body="\U0001F600é€\U0001F600")
mail_case("escapes in small letters written again in capitals", "mailto:a@b.c?body=%e2%82%ac%c3%a9", ["a@b.c"],
          body="€é")
mail_case("a '%' without two hex digits", "mailto:a@b.c?subject=50%&body=100%25%20sure%", ["a@b.c"], subject="50%",
          body="100% sure%")
mail_case("%ZZ and a '%' one digit from the end", "mailto:a@b.c?body=%ZZ%4", ["a@b.c"], body="%ZZ%4")
mail_case("escapes that are not UTF-8 read as U+FFFD", "mailto:a@b.c?body=%C0%AC%ED%A0%80%E2%82x%FF%80", ["a@b.c"],
          body=FFFD * 6 + "x" + FFFD * 2)
mail_case("an overlong line break is no line break", "mailto:a@b.c?subject=a%C0%8Ab", ["a@b.c"], subject="a" + FFFD * 2 + "b")
mail_case("'?' and '=' inside a value", "mailto:a@b.c?subject=a=b?c&body=d?e=f", ["a@b.c"], subject="a=b?c", body="d?e=f")

# --- the subject: a run of line breaks and control characters one space
mail_case("a header in the subject stays the subject's words", "mailto:a@b.c?subject=Hi%0D%0ABcc:%20evil@x.y&body=x",
          ["a@b.c"], subject="Hi Bcc: evil@x.y", body="x")
mail_case("a subject's runs of control characters, one space each", "mailto:?subject=a%0D%0A%09%00b%E2%80%A8c%C2%85d",
          subject="a b c d")
mail_case("a subject of control characters alone is one space", "mailto:?subject=%0D%0A", subject=" ")
mail_case("markup in the subject (an input field: text)", "mailto:?subject=%3Cb%3Ex%3C%2Fb%3E", subject="<b>x</b>")

# --- the body: text in the Email app's markup
mail_case("a script in the body", "mailto:a@b.c?body=%3Cscript%3Ealert(1)%3C%2Fscript%3E", ["a@b.c"],
          body="<script>alert(1)</script>")
mail_case("an image with onerror in the body", "mailto:a@b.c?body=%3Cimg%20src%3Dx%20onerror%3D%22alert('x')%22%3E",
          ["a@b.c"], body="<img src=x onerror=\"alert('x')\">")
mail_case("an iframe in the body", "mailto:a@b.c?body=%3Ciframe%20src%3Djavascript:alert(1)%3E%3C/iframe%3E", ["a@b.c"],
          body="<iframe src=javascript:alert(1)></iframe>")
mail_case("a style in the body", "mailto:a@b.c?body=%3Cstyle%3Ebody%7Bdisplay:none%7D%3C/style%3E", ["a@b.c"],
          body="<style>body{display:none}</style>")
mail_case("a <br> written by the page shows as written", "mailto:a@b.c?body=one%3Cbr%3Etwo%3CBR/%3E", ["a@b.c"],
          body="one<br>two<BR/>")
mail_case("an &lt; written by the page shows as written", "mailto:a@b.c?body=%26lt%3B%20%26amp%3B%20%26%2339%3B",
          ["a@b.c"], body="&lt; &amp; &#39;")
mail_case("quotes and apostrophes", "mailto:a@b.c?body=%22x%22%20'y'%20%3E", ["a@b.c"], body="\"x\" 'y' >")
mail_case("line breaks of each kind, a tab kept, other controls dropped",
          "mailto:a@b.c?body=a%0Db%0Ac%0D%0Ad%E2%80%A8e%E2%80%A9f g%0D%0D%0Ah%09i%00j%7Fk%C2%85l ", ["a@b.c"],
          body="a\nb\nc\nd\ne\nf\ng\n\nh\tijkl\n")
mail_case("a body of control characters alone is no body", "mailto:a@b.c?body=%00%7F%C2%80", ["a@b.c"])
mail_case("spaces: a run, a line's start, a tab, after a tab", "mailto:a@b.c?body=%20%20lead%20%20%20mid%09tab%20after%0A%20%20next%20end%20",
          ["a@b.c"], body="  lead   mid\ttab after\n  next end ")
mail_case("a dropped control between two spaces", "mailto:a@b.c?body=a%20%00%20b", ["a@b.c"], body="a  b")
mail_case("a space after a CR LF starts a line", "mailto:a@b.c?body=x%0D%0A%20y", ["a@b.c"], body="x\n y")

# --- sms:
add("sms: several numbers and parameters, other fields and a fragment dropped",
    "sms:+15550001,+15550002;ext=1?body=Hi%20there&subject=x&to=y#frag",
    expected="sms:+15550001,+15550002;ext=1?body=Hi%20there",
    parts={"numbers": ["+15550001", "+15550002"], "body": "Hi there"})
add("SMS:// and BODY twice", "SMS://+15550001?BODY=a&body=b", expected="sms:+15550001?body=a",
    parts={"numbers": ["+15550001"], "body": "a"})
add("sms: with no number", "sms:?body=Hi", parts={"numbers": [], "body": "Hi"})
add("a bare sms:", "sms:", parts={"numbers": [], "body": ""})
add("sms: an empty body dropped", "sms:+1555?body=", expected="sms:+1555", parts={"numbers": ["+1555"], "body": ""})
add("sms: a stray '%' in the body", "sms:+1555?body=50%", expected="sms:+1555?body=50%25",
    parts={"numbers": ["+1555"], "body": "50%"})
add("sms: markup in the body as written (Messaging reads no address's body)", "sms:+1555?body=%3Cb%3E&x=1",
    expected="sms:+1555?body=%3Cb%3E", parts={"numbers": ["+1555"], "body": "<b>"})
add("sms://", "sms://", expected="sms:", parts={"numbers": [], "body": ""})

# --- tel:
add("tel: with parameters and a '#' (a dial-pad key)", "TEL:+1-555-0123;ext=9?x=y#123",
    expected="tel:+1-555-0123;ext=9?x=y#123", parts={"numbers": ["+1-555-0123"], "body": ""})
add("tel:// as written", "tel://", parts={"numbers": [], "body": ""})
add("tel: escapes as written", "Tel:+1%20201%ZZ", expected="tel:+1%20201%ZZ")

# --- not one of these
for u in ["http://a.example/?mailto:x", "mailtox:a@b.c", " mailto:a@b.c", "", "javascript:mailto:x", "smsto:+1555",
          "telnet://a"]:
    add("not one of these: " + json.dumps(u), u, other=True)

# --- the bound: refused, and exactly at it
add("recipients past the bound: refused", ["mailto:", ["a", 8190], "@b.c"], refused=True)
add("recipients exactly at the bound", ["mailto:", ["a", 8192 - 11], "@b.c"])
add("recipients at the bound and a body: the body dropped", ["mailto:", ["a", 8192 - 11], "@b.c?body=x"],
    expected=["mailto:", ["a", 8192 - 11], "@b.c"])
add("room for '&body=' and nothing more: the body dropped", ["mailto:a@b.c?subject=", ["s", 8192 - 21 - 6], "&body=xy"],
    expected=["mailto:a@b.c?subject=", ["s", 8192 - 21 - 6]])
add("room for one byte of the body", ["mailto:a@b.c?subject=", ["s", 8192 - 21 - 7], "&body=xy"],
    expected=["mailto:a@b.c?subject=", ["s", 8192 - 21 - 7], "&body=x"])
add("room for 7 bytes: a <br> (8) not cut", ["mailto:a@b.c?subject=", ["s", 8192 - 21 - 13], "&body=%0Ax"],
    expected=["mailto:a@b.c?subject=", ["s", 8192 - 21 - 13]])
add("a subject past the bound: refused", ["mailto:a@b.c?subject=", ["s", 8200], "&body=x"], refused=True)
add("a subject past the bound once escaped: refused", ["mailto:a@b.c?subject=", ["%3C", 2800]], refused=True)
add("cc past the bound: refused", ["mailto:a@b.c?cc=", ["c", 8200], "@d.e"], refused=True)
add("sms: numbers past the bound: refused", ["sms:", ["5", 8200], "?body=x"], refused=True)
add("tel: one byte past the bound: refused", ["tel:", ["5", 8189]], refused=True)
add("tel: exactly at the bound", ["tel:", ["5", 8188]])
add("an address past the bound once escaped: refused", ["mailto:", ["%25", 2729]], refused=True)
add("an address at the bound once escaped", ["mailto:", ["%25", 2728]], expected=["mailto:", ["%25", 2728]])
add("the hold's bound (under 4096)", ["mailto:a@b.c?body=", ["x", 5000]], bound=4095,
    expected=["mailto:a@b.c?body=", ["x", 4095 - 18]])
add("a bound below the scheme", "mailto:", bound=5, refused=True)
# the reading stops at the bound (review F1)
add("recipients' characters past the bound: refused before the rest is read", ["mailto:", ["a,", 4096], "a"], refused=True)
add("recipients' characters at the bound", ["mailto:", ["a,", 4092], "a"])
add("cc and bcc under the same bound", ["mailto:", ["a,", 2000], "a?cc=", ["b,", 2000], "b&bcc=", ["c,", 100], "c"], refused=True)
add("a list longer than four times the bound: refused though it names no one", ["mailto:", [",", 4 * 8192 + 1]], refused=True)
add("a list of four times the bound is read", ["mailto:", [",", 4 * 8192]], expected="mailto:")
add("a 4 MB list of recipients: refused", ["mailto:", ["a,", 2000000]], refused=True)
add("a 4 MB body: read as far as the bound", ["mailto:a@b.c?body=", ["%E2%82%AC", 500000]],
    expected=["mailto:a@b.c?body=", ["%E2%82%AC", (8192 - 18) // 9]])
add("a 4 MB subject of control characters: one space", ["mailto:a@b.c?subject=", ["%00", 1400000], "&body=x"],
    expected="mailto:a@b.c?subject=%20&body=x")
add("a 4 MB field name: not read", ["mailto:a@b.c?", ["x", 4000000], "=1&subject=s"], expected="mailto:a@b.c?subject=s")


# --- the body cut at every byte offset around the bound, for each kind of character
def nbytes(s):
    return len(s.encode("utf-8"))


# a mailto: body's unit: its pieces as (in the link, the character it reads as); each piece one character of the body
MAIL_UNITS = [
    ("an escaped 2-byte character", [("%C3%A9", "é")]),
    ("an escaped 3-byte character", [("%E2%82%AC", "€")]),
    ("an escaped 4-byte character", [("%F0%9F%98%80", "\U0001F600")]),
    ("a raw 2-byte character", [("é", "é")]),
    ("a raw 3-byte character", [("€", "€")]),
    ("a raw 4-byte character", [("\U0001F600", "\U0001F600")]),
    ("an escaped CR LF (one <br>)", [("%0D%0A", "\n")]),
    ("an escaped LF", [("%0A", "\n")]),
    ("an escaped CR and a letter", [("%0D", "\n"), ("x", "x")]),
    ("an escaped U+2028", [("%E2%80%A8", "\n")]),
    ("a raw U+2029", [(" ", "\n")]),
    ("an escaped '<'", [("%3C", "<")]),
    ("an escaped '&'", [("%26", "&")]),
    ("a quote", [("%22", "\"")]),
    ("an apostrophe", [("'", "'")]),
    ("a '>'", [("%3E", ">")]),
    ("a <br> written by the page", [("%3C", "<"), ("b", "b"), ("r", "r"), ("%3E", ">")]),
    ("an &lt; written by the page", [("%26", "&"), ("l", "l"), ("t", "t"), ("%3B", ";")]),
    ("ASCII, raw and escaped", [("a", "a"), ("%41", "A")]),
    ("a '%' alone", [("a", "a"), ("%", "%")]),
    ("%ZZ", [("%", "%"), ("Z", "Z"), ("Z", "Z")]),
    ("escapes cut short of a character", [("%E2%82", FFFD), ("x", "x")]),
    ("a 4-byte character's escapes cut short", [("%F0%9F%98", FFFD), ("-", "-")]),
    ("a tab and a dropped control", [("%09", "\t"), ("%00", "")]),
    ("two spaces and a letter", [("%20", " "), ("%20", " "), ("x", "x")]),
    ("a space starting a line", [("%0A", "\n"), ("%20", " "), ("y", "y")]),
    ("a space after a tab", [("%09", "\t"), ("%20", " "), ("z", "z")]),
    ("a mixture", [("%C3%A9", "é"), ("€", "€"), ("a", "a"), ("\U0001F600", "\U0001F600"),
                   ("%e2%82%ac", "€"), ("%3C", "<"), ("%0A", "\n")]),
]

# an sms: body's unit: (in the link, as handed on, as read)
SMS_UNITS = [
    ("an escaped 3-byte character", [("%E2%82%AC", "%E2%82%AC", "€")]),
    ("a raw 4-byte character", [("\U0001F600", "\U0001F600", "\U0001F600")]),
    ("%ZZ", [("%", "%25", "%"), ("Z", "Z", "Z"), ("Z", "Z", "Z")]),
    ("escapes cut short of a character", [("%E2%82", "%EF%BF%BD", FFFD), ("x", "x", "x")]),
]


def runs(items):   # consecutive equal strings as [string, count] pieces
    out = []
    for x in items:
        if out and out[-1][0] == x:
            out[-1][1] += 1
        else:
            out.append([x, 1])
    return [p if p[1] > 1 else p[0] for p in out]


def cut_case(kind, pieces, bound, sms, pad):
    if sms:
        head, pre, parts = "sms:+1" + "5" * pad, "?body=", {"numbers": ["+1" + "5" * pad]}
    else:
        subject = "s" * (pad + 1)
        head, pre = "mailto:a@b.c?subject=" + subject, "&body="
        parts = {"to": ["a@b.c"], "cc": [], "bcc": [], "subject": subject}
    unit_in = "".join(p[0] for p in pieces)
    avail = bound - nbytes(head) - len(pre)
    count = avail // max(1, len(unit_in)) + avail // 2 + 3   # more than the bound holds
    count = min(count, avail + 3)
    if sms:
        toks = [(p[1], p[2]) for p in pieces] * count
    else:   # the markup's pieces in their context (a space after a space or at a line's start is &nbsp;)
        text = "".join(p[1] for p in pieces) * count
        toks = [(enc(t), t) for t in markup_tokens(text)]
    per_unit = len(toks) // count
    used, kept = 0, 0
    for out, _ in toks:
        if used + nbytes(out) > avail:
            break
        used += nbytes(out)
        kept += 1
    units_out = ["".join(o for o, _ in toks[u * per_unit:min((u + 1) * per_unit, kept)]) for u in range((kept + per_unit - 1) // per_unit)]
    units_read = ["".join(r for _, r in toks[u * per_unit:min((u + 1) * per_unit, kept)]) for u in range((kept + per_unit - 1) // per_unit)]
    parts["body"] = runs(units_read) if units_read else ""
    expected = [head] + ([pre] + runs(units_out) if kept else [])
    if count > 0 and nbytes("".join(o for o, _ in toks)) <= avail:
        raise SystemExit("a cut case that does not reach the bound: " + kind)
    add("%s: %s cut at the bound %d, offset %d" % ("sms" if sms else "mailto", kind, bound, pad),
        [head + pre, [unit_in, count]], bound=bound, expected=expected, parts=parts)


for kind, pieces in MAIL_UNITS:
    span = max(12, nbytes(enc_body("".join(t for _, t in pieces) * 2)) // 2 + 1)
    for bound in (8192, 4095):
        for pad in range(span):
            cut_case(kind, pieces, bound, False, pad)
for kind, pieces in SMS_UNITS:
    for pad in range(12):
        cut_case(kind, pieces, 8192, True, pad)

here = os.path.dirname(os.path.abspath(__file__))
with open(os.path.join(here, "personal-link-clean.json"), "w", encoding="utf-8") as f:
    f.write('{"cases": [\n' + ",\n".join(json.dumps(c, ensure_ascii=True) for c in cases) + "\n]}\n")
print("%d cases" % len(cases))
