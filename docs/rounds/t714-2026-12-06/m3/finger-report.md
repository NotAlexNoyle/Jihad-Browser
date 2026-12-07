# Finger suite report — 2026-12-07T04:43:06

Shells: enyo. Scripts: 3. 279 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | email-menu-copy | **pass** | 4 ok, 0 failed | CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/enyo-email-menu-copy-email-menu_-screen.jpg, kept/enyo-email-menu-copy-email-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| enyo | email-menu-logs | **pass** | 24 ok, 0 failed | CHECK ok 105-file-lacks: /var/log/messages (1171194 bytes) lacks [212-555-01] | cavekit-email-phone-links.md R7 |
| enyo | phone-menu-copy | **pass** | 7 ok, 0 failed | CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]; frames: kept/enyo-phone-menu-copy-tel-menu_-screen.jpg, kept/enyo-phone-menu-copy-sms-menu_-screen.jpg | cavekit-email-phone-links.md R3 |

## The device at the end

```
DEVICE ok job-enyo: (06834/577139123) jihad (start) running, process 20347
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06840/450410826) jihad-mochi (start) running, process 25802
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06844/944826529) jihad-mojo (start) running, process 4980
DEVICE ok daemons-mojo: one daemon
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE ok cards-mojo: none
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: {"returnValue":true,"theme":null}
DEVICE ok gate-files: none in /tmp
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 2% of /tmp used
grep: invalid option -- 'x'
BusyBox v1.17.3 () multi-call binary.

Usage: grep [-HhnlLoqvsriwFE] [-m N] [-A/B/C N] PATTERN/-e PATTERN.../-f FILE [FILE]...

Search for PATTERN in FILEs (or stdin)

Options:
	-H	Add 'filename:' prefix
	-h	Do not add 'filename:' prefix
	-n	Add 'line_no:' prefix
	-l	Show only names of files that match
	-L	Show only names of files that don't match
	-c	Show only count of matching lines
	-o	Show only the matching part of line
	-q	Quiet. Return 0 if PATTERN is found, 1 otherwise
	-v	Select non-matching lines
	-s	Suppress open and read errors
	-r	Recurse
	-i	Ignore case
	-w	Match whole words only
	-F	PATTERN is a literal (not regexp)
	-E	PATTERN is an extended regexp
	-m N	Match up to N times per file
	-A N	Print N lines of trailing context
	-B N	Print N lines of leading context
	-C N	Same as '-A N -B N'
	-e PTRN	Pattern to match
	-f FILE	Read pattern from file
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / email-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 22-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 32-word: the card said [Email address copied]
    CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### enyo / email-menu-logs — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 17-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 19-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-word: the card said [Email address copied]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 32-word: the card said [This link has no email address to copy\.]
    WAIT ok 38-word: the card said [This link.s email address holds characters that cannot be copied\.]
    WAIT ok 44-word: the card said [This link.s email addresses cannot be copied: the link is too long\.]
    WAIT ok 50-word: the card said [Phone number copied]
    WAIT ok 56-word: the card said [Phone number copied]
    WAIT ok 62-word: the card said [Email address copied]
    WAIT ok 68-word: the card said [Phone number copied]
    WAIT ok 69-launch: load done
    WAIT ok 70-text state = [loaded]
    WAIT ok 76-word: the card said [This link has no phone number to copy\.]
    WAIT ok 82-word: the card said [This link.s phone number holds characters that cannot be copied\.]
    WAIT ok 88-word: the card said [This link.s phone numbers cannot be copied: the link is too long\.]
    WAIT ok 89-launch: load done
    WAIT ok 90-text state = [loaded]
    WAIT ok 92-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 97-word: the card said [Email address copied]
    CHECK ok 98-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (211670 bytes) lacks [quillon]
    CHECK ok 101-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (212011 bytes) lacks [212-555-01]
    CHECK ok 104-file-lacks: /var/log/messages (1171194 bytes) lacks [quillon]
    CHECK ok 105-file-lacks: /var/log/messages (1171194 bytes) lacks [212-555-01]

### enyo / phone-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 14-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Phone number copied]
    CHECK ok 25-clipboard: the system clipboard holds [+1-212-555-0147]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 34-word: the card said [Phone number copied]
    CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]

