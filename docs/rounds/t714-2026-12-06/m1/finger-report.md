# Finger suite report — 2026-12-06T12:48:37

Shells: enyo, mochi, mojo. Scripts: 10. 2241 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | email-menu-copy | **pass** | 4 ok, 0 failed | CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/enyo-email-menu-copy-email-menu_-screen.jpg, kept/enyo-email-menu-copy-email-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| enyo | email-menu-image | **pass** | 7 ok, 0 failed | WAIT ok 34-word: the card said [Image address copied]; frames: kept/enyo-email-menu-image-email-image-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| enyo | email-menu-logs | **pass** | 24 ok, 0 failed | CHECK ok 105-file-lacks: /var/log/messages (1320561 bytes) lacks [212-555-01] | cavekit-email-phone-links.md R7 |
| enyo | email-menu-page-hold | **pass** | 12 ok, 0 failed | CHECK ok 40-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/enyo-email-menu-page-hold-handled_-screen.jpg, kept/enyo-email-menu-page-hold-heard-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| enyo | email-menu-persona | **pass** | 13 ok, 0 failed | persona file: put; frames: kept/enyo-email-menu-persona-email-menu-persona_-screen.jpg, kept/enyo-email-menu-persona-phone-menu-persona_-screen.jpg | cavekit-email-phone-links.md R1 |
| enyo | email-menu-refused | **pass** | 9 ok, 0 failed | CHECK ok 44-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/enyo-email-menu-refused-none-menu_-screen.jpg, kept/enyo-email-menu-refused-long-menu_-screen.jpg, kept/enyo-email-menu-refused-long-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| enyo | email-menu-web | **pass** | 3 ok, 0 failed | CHECK ok 23-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-image-one.html?k=plain]; frames: kept/enyo-email-menu-web-web-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| enyo | phone-menu-copy | **pass** | 7 ok, 0 failed | CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]; frames: kept/enyo-phone-menu-copy-tel-menu_-screen.jpg, kept/enyo-phone-menu-copy-sms-menu_-screen.jpg | cavekit-email-phone-links.md R3 |
| enyo | phone-menu-image | **pass** | 7 ok, 0 failed | WAIT ok 33-word: the card said [Image address copied]; frames: kept/enyo-phone-menu-image-phone-image-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| enyo | phone-menu-refused | **pass** | 11 ok, 0 failed | CHECK ok 51-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/enyo-phone-menu-refused-sms-none-menu_-screen.jpg, kept/enyo-phone-menu-refused-sms-long-menu_-screen.jpg | cavekit-email-phone-links.md R3 |
| mochi | email-menu-copy | **pass** | 4 ok, 0 failed | CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/mochi-email-menu-copy-email-menu_-screen.jpg, kept/mochi-email-menu-copy-email-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| mochi | email-menu-image | **pass** | 7 ok, 0 failed | WAIT ok 34-word: the card said [Image address copied]; frames: kept/mochi-email-menu-image-email-image-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mochi | email-menu-logs | **pass** | 24 ok, 0 failed | CHECK ok 105-file-lacks: /var/log/messages (1829855 bytes) lacks [212-555-01] | cavekit-email-phone-links.md R7 |
| mochi | email-menu-page-hold | **pass** | 12 ok, 0 failed | CHECK ok 40-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/mochi-email-menu-page-hold-handled_-screen.jpg, kept/mochi-email-menu-page-hold-heard-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mochi | email-menu-persona | **pass** | 13 ok, 0 failed | persona file: put; frames: kept/mochi-email-menu-persona-email-menu-persona_-screen.jpg, kept/mochi-email-menu-persona-phone-menu-persona_-screen.jpg | cavekit-email-phone-links.md R1 |
| mochi | email-menu-refused | **pass** | 9 ok, 0 failed | CHECK ok 44-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mochi-email-menu-refused-none-menu_-screen.jpg, kept/mochi-email-menu-refused-long-menu_-screen.jpg, kept/mochi-email-menu-refused-long-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| mochi | email-menu-web | **pass** | 3 ok, 0 failed | CHECK ok 23-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-image-one.html?k=plain]; frames: kept/mochi-email-menu-web-web-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mochi | phone-menu-copy | **pass** | 7 ok, 0 failed | CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]; frames: kept/mochi-phone-menu-copy-tel-menu_-screen.jpg, kept/mochi-phone-menu-copy-sms-menu_-screen.jpg | cavekit-email-phone-links.md R3 |
| mochi | phone-menu-image | **pass** | 7 ok, 0 failed | WAIT ok 33-word: the card said [Image address copied]; frames: kept/mochi-phone-menu-image-phone-image-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mochi | phone-menu-refused | **pass** | 11 ok, 0 failed | CHECK ok 51-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mochi-phone-menu-refused-sms-none-menu_-screen.jpg, kept/mochi-phone-menu-refused-sms-long-menu_-screen.jpg | cavekit-email-phone-links.md R3 |
| mojo | email-menu-copy | **pass** | 4 ok, 0 failed | CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/mojo-email-menu-copy-email-menu_-screen.jpg, kept/mojo-email-menu-copy-email-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| mojo | email-menu-image | **pass** | 7 ok, 0 failed | WAIT ok 34-word: the card said [Image address copied]; frames: kept/mojo-email-menu-image-email-image-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | email-menu-logs | **pass** | 24 ok, 0 failed | CHECK ok 105-file-lacks: /var/log/messages (153058 bytes) lacks [212-555-01] | cavekit-email-phone-links.md R7 |
| mojo | email-menu-page-hold | **pass** | 12 ok, 0 failed | CHECK ok 40-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]; frames: kept/mojo-email-menu-page-hold-handled_-screen.jpg, kept/mojo-email-menu-page-hold-heard-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | email-menu-persona | **pass** | 13 ok, 0 failed | persona file: put; frames: kept/mojo-email-menu-persona-email-menu-persona_-screen.jpg, kept/mojo-email-menu-persona-phone-menu-persona_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | email-menu-refused | **pass** | 9 ok, 0 failed | CHECK ok 44-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mojo-email-menu-refused-none-menu_-screen.jpg, kept/mojo-email-menu-refused-long-menu_-screen.jpg, kept/mojo-email-menu-refused-long-word_-screen.jpg | cavekit-email-phone-links.md R2 |
| mojo | email-menu-web | **pass** | 3 ok, 0 failed | CHECK ok 23-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-image-one.html?k=plain]; frames: kept/mojo-email-menu-web-web-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | phone-menu-copy | **pass** | 7 ok, 0 failed | CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]; frames: kept/mojo-phone-menu-copy-tel-menu_-screen.jpg, kept/mojo-phone-menu-copy-sms-menu_-screen.jpg | cavekit-email-phone-links.md R3 |
| mojo | phone-menu-image | **pass** | 7 ok, 0 failed | WAIT ok 33-word: the card said [Image address copied]; frames: kept/mojo-phone-menu-image-phone-image-menu_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | phone-menu-refused | **pass** | 11 ok, 0 failed | CHECK ok 51-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mojo-phone-menu-refused-sms-none-menu_-screen.jpg, kept/mojo-phone-menu-refused-sms-long-menu_-screen.jpg | cavekit-email-phone-links.md R3 |

## The device at the end

```
DEVICE ok job-enyo: (611309/582819362) jihad (start) running, process 11380
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (611314/552132546) jihad-mochi (start) running, process 18325
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (611319/813909286) jihad-mojo (start) running, process 26707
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
DEVICE ok overall: 3% of /tmp used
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

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 22-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 32-word: the card said [Email address copied]
    CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### enyo / email-menu-image — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 14-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Email address copied]
    CHECK ok 25-clipboard: the system clipboard holds [gail.quillon@example.com]
    WAIT ok 32-line: [jihad-bs] imageInfo q=3: an image (2x2 image/png)
    CHECK ok 33-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 34-word: the card said [Image address copied]

### enyo / email-menu-logs — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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
    CHECK ok 98-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (206738 bytes) lacks [quillon]
    CHECK ok 101-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (207229 bytes) lacks [212-555-01]
    CHECK ok 104-file-lacks: /var/log/messages (1320139 bytes) lacks [quillon]
    CHECK ok 105-file-lacks: /var/log/messages (1320561 bytes) lacks [212-555-01]

### enyo / email-menu-page-hold — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html?hold=handled: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 17-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 19-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 20-still 230,200,756,700
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 24-text note = [handled contextmenu=1]
    CHECK ok 27-region-equal: region 230,200-756,700: colours 1 hash 8ccbf15d rows 500 uniform 500 light 200-699 blue none = the sample's hash
    WAIT ok 28-launch: load done
    WAIT ok 29-text state = [loaded]
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 33-text note = [heard contextmenu=1]
    WAIT ok 39-word: the card said [Email address copied]
    CHECK ok 40-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### enyo / email-menu-persona — pass

    enyo card on about:personas: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 15-rect sel:#mine .card
    WAIT ok 17-rect sel:#files button
    CHECK ok 19-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    CHECK ok 21-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 22-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 34-word: the card said [Email address copied]
    CHECK ok 35-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]
    CHECK ok 36-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 44-word: the card said [Phone number copied]
    CHECK ok 45-clipboard: the system clipboard holds [+1-212-555-0147]

### enyo / email-menu-refused — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 13-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [This link has no email address to copy\.]
    CHECK ok 24-clipboard: the system clipboard holds [before-the-none]
    WAIT ok 31-word: the card said [This link.s email address holds characters that cannot be copied\.]
    CHECK ok 32-clipboard: the system clipboard holds [before-the-unsafe]
    WAIT ok 40-word: the card said [This link.s email addresses cannot be copied: the link is too long\.]
    CHECK ok 42-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 44-clipboard: the system clipboard holds [before-the-long-one]

### enyo / email-menu-web — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 13-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 23-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-image-one.html?k=plain]

### enyo / phone-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 14-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Phone number copied]
    CHECK ok 25-clipboard: the system clipboard holds [+1-212-555-0147]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 34-word: the card said [Phone number copied]
    CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]

### enyo / phone-menu-image — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 13-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [Phone number copied]
    CHECK ok 24-clipboard: the system clipboard holds [+1-212-555-0150]
    WAIT ok 31-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 32-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 33-word: the card said [Image address copied]

### enyo / phone-menu-refused — pass

    enyo card on http://192.168.1.245:8077/jihad-links.html?k=phone: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-text state = [loaded]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [This link has no phone number to copy\.]
    CHECK ok 24-clipboard: the system clipboard holds [before-the-sms-none]
    WAIT ok 31-word: the card said [This link has no phone number to copy\.]
    CHECK ok 32-clipboard: the system clipboard holds [before-the-tel-none]
    WAIT ok 39-word: the card said [This link.s phone number holds characters that cannot be copied\.]
    CHECK ok 40-clipboard: the system clipboard holds [before-the-unsafe]
    WAIT ok 48-word: the card said [This link.s phone numbers cannot be copied: the link is too long\.]
    CHECK ok 49-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 51-clipboard: the system clipboard holds [before-the-long-one]

### mochi / email-menu-copy — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 22-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 32-word: the card said [Email address copied]
    CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### mochi / email-menu-image — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 14-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Email address copied]
    CHECK ok 25-clipboard: the system clipboard holds [gail.quillon@example.com]
    WAIT ok 32-line: [jihad-bs] imageInfo q=3: an image (2x2 image/png)
    CHECK ok 33-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 34-word: the card said [Image address copied]

### mochi / email-menu-logs — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +2 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 17-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 19-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-word: the card said [Email address copied]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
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
    CHECK ok 99-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (213323 bytes) lacks [quillon]
    CHECK ok 102-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (213463 bytes) lacks [212-555-01]
    CHECK ok 104-file-lacks: /var/log/messages (1829855 bytes) lacks [quillon]
    CHECK ok 105-file-lacks: /var/log/messages (1829855 bytes) lacks [212-555-01]

### mochi / email-menu-page-hold — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html?hold=handled: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 17-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 19-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 20-still 230,200,756,700
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 24-text note = [handled contextmenu=1]
    CHECK ok 27-region-equal: region 230,200-756,700: colours 1 hash 8ccbf15d rows 500 uniform 500 light 200-699 blue none = the sample's hash
    WAIT ok 28-launch: load done
    WAIT ok 29-text state = [loaded]
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 33-text note = [heard contextmenu=1]
    WAIT ok 39-word: the card said [Email address copied]
    CHECK ok 40-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### mochi / email-menu-persona — pass

    mochi card on about:personas: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 15-rect sel:#mine .card
    WAIT ok 17-rect sel:#files button
    CHECK ok 19-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    CHECK ok 21-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 22-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 34-word: the card said [Email address copied]
    CHECK ok 35-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]
    CHECK ok 36-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 44-word: the card said [Phone number copied]
    CHECK ok 45-clipboard: the system clipboard holds [+1-212-555-0147]

### mochi / email-menu-refused — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 17 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [This link has no email address to copy\.]
    CHECK ok 24-clipboard: the system clipboard holds [before-the-none]
    WAIT ok 31-word: the card said [This link.s email address holds characters that cannot be copied\.]
    CHECK ok 32-clipboard: the system clipboard holds [before-the-unsafe]
    WAIT ok 40-word: the card said [This link.s email addresses cannot be copied: the link is too long\.]
    CHECK ok 42-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 44-clipboard: the system clipboard holds [before-the-long-one]

### mochi / email-menu-web — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +6 s, 10 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 23-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-image-one.html?k=plain]

### mochi / phone-menu-copy — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 14-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Phone number copied]
    CHECK ok 25-clipboard: the system clipboard holds [+1-212-555-0147]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 34-word: the card said [Phone number copied]
    CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]

### mochi / phone-menu-image — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [Phone number copied]
    CHECK ok 24-clipboard: the system clipboard holds [+1-212-555-0150]
    WAIT ok 31-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 32-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 33-word: the card said [Image address copied]

### mochi / phone-menu-refused — pass

    mochi card on http://192.168.1.245:8077/jihad-links.html?k=phone: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 13-text state = [loaded]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [This link has no phone number to copy\.]
    CHECK ok 24-clipboard: the system clipboard holds [before-the-sms-none]
    WAIT ok 31-word: the card said [This link has no phone number to copy\.]
    CHECK ok 32-clipboard: the system clipboard holds [before-the-tel-none]
    WAIT ok 39-word: the card said [This link.s phone number holds characters that cannot be copied\.]
    CHECK ok 40-clipboard: the system clipboard holds [before-the-unsafe]
    WAIT ok 48-word: the card said [This link.s phone numbers cannot be copied: the link is too long\.]
    CHECK ok 49-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 51-clipboard: the system clipboard holds [before-the-long-one]

### mojo / email-menu-copy — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 22-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 32-word: the card said [Email address copied]
    CHECK ok 33-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### mojo / email-menu-image — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 14-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Email address copied]
    CHECK ok 25-clipboard: the system clipboard holds [gail.quillon@example.com]
    WAIT ok 32-line: [jihad-bs] imageInfo q=7: an image (2x2 image/png)
    CHECK ok 33-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 34-word: the card said [Image address copied]

### mojo / email-menu-logs — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 17-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 19-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-word: the card said [Email address copied]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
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
    CHECK ok 100-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194736 bytes) lacks [quillon]
    CHECK ok 103-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (195391 bytes) lacks [212-555-01]
    CHECK ok 104-file-lacks: /var/log/messages (153058 bytes) lacks [quillon]
    CHECK ok 105-file-lacks: /var/log/messages (153058 bytes) lacks [212-555-01]

### mojo / email-menu-page-hold — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html?hold=handled: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 17-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 19-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 20-still 230,200,756,700
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 24-text note = [handled contextmenu=1]
    CHECK ok 27-region-equal: region 230,200-756,700: colours 1 hash 8ccbf15d rows 500 uniform 500 light 200-699 blue none = the sample's hash
    WAIT ok 28-launch: load done
    WAIT ok 29-text state = [loaded]
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 33-text note = [heard contextmenu=1]
    WAIT ok 39-word: the card said [Email address copied]
    CHECK ok 40-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]

### mojo / email-menu-persona — pass

    mojo card on about:personas: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 15-rect sel:#mine .card
    WAIT ok 17-rect sel:#files button
    CHECK ok 19-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK ok 21-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 22-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 34-word: the card said [Email address copied]
    CHECK ok 35-clipboard: the system clipboard holds [ann.quillon@example.com, chérie.quillon@example.com, bert+quillon@example.org]
    CHECK ok 36-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 44-word: the card said [Phone number copied]
    CHECK ok 45-clipboard: the system clipboard holds [+1-212-555-0147]

### mojo / email-menu-refused — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +6 s, 9 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 13-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [This link has no email address to copy\.]
    CHECK ok 24-clipboard: the system clipboard holds [before-the-none]
    WAIT ok 31-word: the card said [This link.s email address holds characters that cannot be copied\.]
    CHECK ok 32-clipboard: the system clipboard holds [before-the-unsafe]
    WAIT ok 40-word: the card said [This link.s email addresses cannot be copied: the link is too long\.]
    CHECK ok 42-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 44-clipboard: the system clipboard holds [before-the-long-one]

### mojo / email-menu-web — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 13-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 23-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-image-one.html?k=plain]

### mojo / phone-menu-copy — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +6 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 14-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 16-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-word: the card said [Phone number copied]
    CHECK ok 25-clipboard: the system clipboard holds [+1-212-555-0147]
    CHECK ok 26-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 34-word: the card said [Phone number copied]
    CHECK ok 35-clipboard: the system clipboard holds [+1-212-555-0148, +1-212-555-0149]

### mojo / phone-menu-image — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +6 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 13-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [Phone number copied]
    CHECK ok 24-clipboard: the system clipboard holds [+1-212-555-0150]
    WAIT ok 31-line: [jihad-bs] imageInfo q=7: an image (200x150 image/svg+xml)
    CHECK ok 32-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 33-word: the card said [Image address copied]

### mojo / phone-menu-refused — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html?k=phone: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 15-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 23-word: the card said [This link has no phone number to copy\.]
    CHECK ok 24-clipboard: the system clipboard holds [before-the-sms-none]
    WAIT ok 31-word: the card said [This link has no phone number to copy\.]
    CHECK ok 32-clipboard: the system clipboard holds [before-the-tel-none]
    WAIT ok 39-word: the card said [This link.s phone number holds characters that cannot be copied\.]
    CHECK ok 40-clipboard: the system clipboard holds [before-the-unsafe]
    WAIT ok 48-word: the card said [This link.s phone numbers cannot be copied: the link is too long\.]
    CHECK ok 49-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 51-clipboard: the system clipboard holds [before-the-long-one]

