# T-707: the adversarial review of the link parser and the hold's new fields (2026-12-06, 10:05 AM)

One review (Codex and Fable out: ck:inspector on Opus), read only, of `render/goanna/JihadLinkParts.h` (one parser for
`mailto:`, `tel:` and `sms:` links, RFC 6068, 3966, 5724), its host test, the hold's answer in GoannaRenderPage.cpp
(`linkKind`, `linkCopy` or `linkCopyRefused`) and the adapter's schema for it. Its host test passed 110 of 110 and some
fifty probes more, built with library assertions, found no fault.

**Verdict: revise; one major, six minors, nits.** All fixed by the builder the same hour; the test 166 of 166.

| # | sev | finding | fixed |
|---|---|---|---|
| F1 | major | U+2028 and U+2029 (Unicode line breaks, JavaScript line terminators) passed the control filter: `mailto:a%E2%80%A8b@c.d` copied the break (R2, R3: a recipient or number holding an escaped line break is left out) | counted as line breaks: left out of recipients and numbers, a space in a subject, `\n` in a body; the test's own check knows them (and no longer lets a NUL through) |
| F2 | minor | Bidi and invisible format characters passed (`mailto:%E2%80%AEmoc.liame@a` shows reversed) | a recipient or number holding U+200B-200F, 202A-202E, 2060-2064, 2066-2069 or FEFF is left out |
| F3 | minor | A comma inside a quoted name split it; an address read out of a name only when the recipient ended in `>` | no split inside a quoted string or a comment; the last `<...>` taken; the kit's R2 comma rule made exact |
| F4 | minor | Only space and tab trimmed | U+00A0, U+2000-200A, U+3000 too |
| F5 | minor (R7) | The adapter's schema-rejection log printed the answer's first 200 bytes (the link's address, now the copy) | the size and the key names only |
| F6 | minor | The cards' page-hold path (a page that listens for the hold) keeps only the link's address and text | written into T-708, T-709, T-710 |
| F7 | minor | The answer's emission untested | a pure function (`JihadHoldAnswer.h`) tested: a web link's answer byte for byte the old one, the withheld answer, a JSON round trip, every answer against the schema's names |
| F8 | nit | The 16,000-byte rule refused copies inside the kit's 4096-character bound when the link's address and words were long | the link's words cut first, then the copy refused |
| F9 | nits | `#` in an `sms:` number; every recipient collected before refusing; the schema's free strings | `#` ends an `sms:` link; collection stops at the bound; the schema left (no `enum` in any of the adapter's schemas) |

**Checked and found sound:** percent-decoding (truncated `%`, `%zz`, `%00`), the UTF-8 decoder against the WHATWG one
(overlongs, surrogates, past U+10FFFF, truncations), splitting before decoding, the order of recipients, the UTF-16
length count and the bound at exactly 4096, memory and speed (4 MB of body and 200,000 recipients in 45 ms), JSON
escaping and the YAP size, a web link's answer unchanged, nothing new logged.
