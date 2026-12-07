# Finger suite report — 2026-12-07T04:14:15

Shells: mojo. Scripts: 11. 1728 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | links-way-bar-pasted | **pass** | 28 ok, 0 failed | kernel keyboard: up app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: com.palm.app.email com.palm.app.phone; frames: kept/mojo-links-way-bar-pasted-pasted-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-bar-typed | **pass** | 64 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: com.palm.app.email com.palm.app.phone com.palm.app.messag; frames: kept/mojo-links-way-bar-typed-typed-mailto_-screen.jpg, kept/mojo-links-way-bar-typed-typed-tel_-screen.jpg, kept/mojo-links-way-bar-typed-typed-sms_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-form | **pass** | 48 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-way-form-form-get-mailto_-screen.jpg, kept/mojo-links-way-form-form-post-mailto_-screen.jpg, kept/mojo-links-way-form-form-get-sms_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-frame | **pass** | 43 ok, 0 failed | second origin: :8079 already serves the test pages (another server, left running) (mojo) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 ; frames: kept/mojo-links-way-frame-frame-same-mailto_-screen.jpg, kept/mojo-links-way-frame-frame-other-mailto_-screen.jpg, kept/mojo-links-way-frame-frame-other-tel_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-new-card | **pass** | 43 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-way-new-card-blank-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-redirect-frame | **pass** | 43 ok, 0 failed | redirect server: up on :8087 (pid 9026) (mojo) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; stil; frames: kept/mojo-links-way-redirect-frame-redirect-frame-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-redirect-link | **pass** | 46 ok, 0 failed | redirect server: up on :8087 (pid 23729) (mojo) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; sti; frames: kept/mojo-links-way-redirect-link-redirect-link-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-redirect-typed | **pass** | 44 ok, 0 failed | redirect server: up on :8087 (pid 9709) (mojo) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; stil; frames: kept/mojo-links-way-redirect-typed-redirect-typed-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-script | **pass** | 51 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-way-script-script-timer-mailto_-screen.jpg, kept/mojo-links-way-script-script-button-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mojo | links-way-tap-phone | **pass** | 35 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-way-tap-phone-tap-tel_-screen.jpg, kept/mojo-links-way-tap-phone-tap-sms_-screen.jpg | cavekit-email-phone-links.md R6 |
| mojo | links-way-window-open | **pass** | 45 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-way-window-open-open-tap-mailto_-screen.jpg, kept/mojo-links-way-window-open-open-timer-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (06552/385033251) jihad (start) running, process 12084
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06557/185920658) jihad-mochi (start) running, process 25802
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06562/957191768) jihad-mojo (start) running, process 4980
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

### mojo / links-way-bar-pasted — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +2 s, load done at +8 s, 2 content frames at +38 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 24-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 27-still 0,140,756,930
    WAIT ok 33-still 80,38,680,64
    CHECK ok 41-quiet: no line loaderr failed=1\|createPage -> card for 3 s
    CHECK ok 42-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 43-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 48-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 50-text state = [ready]
    WAIT ok 51-still 0,140,756,930
    CHECK ok 52-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 57-still 80,38,680,64
    CHECK ok 58-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 60-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 61-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 64-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 65-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 67-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 70-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [loaderr failed=1]
    CHECK ok 73-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [createPage -> card]
    CHECK ok 76-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 79-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 82-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 85-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [zandavel]
    CHECK ok 88-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83539 bytes) lacks [312-555-01]
    CHECK ok 89-file-lacks: /var/log/messages (1412059 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 90-file-lacks: /var/log/messages (1412059 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-bar-typed — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +2 s, load done at +7 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 26-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 28-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 29-still 0,140,756,930
    WAIT ok 35-still 80,38,680,64
    CHECK ok 38-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 41-quiet: no line loaderr failed=1\|createPage -> card for 3 s
    CHECK ok 42-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 43-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 48-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 50-text state = [ready]
    WAIT ok 51-still 0,140,756,930
    CHECK ok 52-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 57-still 80,38,680,64
    CHECK ok 58-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 60-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 63-quiet: no line loaderr failed=1\|createPage -> card for 3 s
    CHECK ok 64-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 65-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 68-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 69-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 70-text state = [ready]
    WAIT ok 71-still 0,140,756,930
    CHECK ok 72-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 77-still 80,38,680,64
    CHECK ok 78-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 80-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 83-quiet: no line loaderr failed=1\|createPage -> card for 3 s
    CHECK ok 84-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 85-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 90-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 91-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 92-text state = [ready]
    WAIT ok 93-still 0,140,756,930
    CHECK ok 94-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 99-still 80,38,680,64
    CHECK ok 100-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 102-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 105-quiet: no line loaderr failed=1\|createPage -> card for 3 s
    CHECK ok 106-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 107-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 112-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 113-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 114-text state = [ready]
    WAIT ok 115-still 0,140,756,930
    CHECK ok 116-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 121-still 80,38,680,64
    CHECK ok 122-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 123-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 124-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 127-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 128-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 129-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 130-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 132-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 135-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [loaderr failed=1]
    CHECK ok 138-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [createPage -> card]
    CHECK ok 141-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 144-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 147-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 150-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [zandavel]
    CHECK ok 153-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (138373 bytes) lacks [312-555-01]
    CHECK ok 154-file-lacks: /var/log/messages (1953938 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 155-file-lacks: /var/log/messages (1954540 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-form — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +6 s, 1 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 22-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-still 0,140,756,930
    WAIT ok 28-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 29-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 30-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 35-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 36-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 37-text state = [ready]
    WAIT ok 38-still 0,140,756,930
    CHECK ok 39-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 41-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 42-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 43-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 48-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 50-text state = [ready]
    WAIT ok 51-still 0,140,756,930
    CHECK ok 52-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 54-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 55-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 56-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 61-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 62-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 63-text state = [ready]
    WAIT ok 64-still 0,140,756,930
    CHECK ok 65-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 66-launch: load done
    WAIT ok 67-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 68-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 69-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 3$]
    CHECK ok 72-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 73-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 74-text note = [timer: form-get fired]
    CHECK ok 75-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 76-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 79-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 80-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html?<19 bytes>
    WAIT ok 82-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 85-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [loaderr failed=1]
    CHECK ok 88-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [createPage -> card]
    CHECK ok 91-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 94-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 97-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 100-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [zandavel]
    CHECK ok 103-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (112059 bytes) lacks [312-555-01]
    CHECK ok 104-file-lacks: /var/log/messages (89218 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 105-file-lacks: /var/log/messages (89218 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-frame — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html?k=frames: connected at +1 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 22-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-still 0,140,756,930
    WAIT ok 28-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 29-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 30-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 35-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 36-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 37-text state = [ready]
    WAIT ok 38-still 0,140,756,930
    CHECK ok 39-region-equal: region 0,140-756,930: colours 182 hash 924e6621 rows 790 uniform 557 light 140-929 blue none = the sample's hash
    WAIT ok 41-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 42-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 43-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 48-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 50-text state = [ready]
    WAIT ok 51-still 0,140,756,930
    CHECK ok 52-region-equal: region 0,140-756,930: colours 182 hash 924e6621 rows 790 uniform 557 light 140-929 blue none = the sample's hash
    WAIT ok 54-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 55-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 56-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 61-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 62-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 63-text state = [ready]
    WAIT ok 64-still 0,140,756,930
    CHECK ok 65-region-equal: region 0,140-756,930: colours 182 hash 924e6621 rows 790 uniform 557 light 140-929 blue none = the sample's hash
    CHECK ok 66-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 67-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 70-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 71-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 72-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 73-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html?<8 bytes>
    WAIT ok 75-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 78-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [loaderr failed=1]
    CHECK ok 81-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [createPage -> card]
    CHECK ok 84-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 87-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 90-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 93-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [zandavel]
    CHECK ok 96-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100432 bytes) lacks [312-555-01]
    CHECK ok 97-file-lacks: /var/log/messages (223387 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 98-file-lacks: /var/log/messages (223387 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-new-card — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 21-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 23-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 24-still 0,140,756,930
    WAIT ok 27-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 28-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 29-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 34-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 35-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 36-text state = [ready]
    WAIT ok 37-still 0,140,756,930
    CHECK ok 38-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 40-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 41-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 42-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 45-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 46-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 47-text state = [ready]
    WAIT ok 48-still 0,140,756,930
    CHECK ok 49-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 51-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 52-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 56-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 57-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 58-text state = [ready]
    WAIT ok 59-still 0,140,756,930
    CHECK ok 60-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    CHECK ok 61-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 62-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 65-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 66-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 67-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 68-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 70-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 73-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [loaderr failed=1]
    CHECK ok 76-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [createPage -> card]
    CHECK ok 79-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 82-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 85-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 88-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [zandavel]
    CHECK ok 91-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (91331 bytes) lacks [312-555-01]
    CHECK ok 92-file-lacks: /var/log/messages (332253 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 93-file-lacks: /var/log/messages (332253 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-redirect-frame — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 22-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-still 0,140,756,930
    WAIT ok 27-launch: load done
    WAIT ok 28-line: [jihad-bs] a server's redirect of a frame to a mailto: address: handed off, its load ended with no document
    WAIT ok 29-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 30-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 31-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 36-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 37-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 38-text state = [ready]
    WAIT ok 39-launch: load done
    WAIT ok 40-line: [jihad-bs] a server's redirect of a frame to a tel: address: handed off, its load ended with no document
    WAIT ok 41-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 42-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 43-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 46-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 47-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 48-text state = [ready]
    WAIT ok 49-launch: load done
    WAIT ok 50-line: [jihad-bs] a server's redirect of a frame to a sms: address: handed off, its load ended with no document
    WAIT ok 51-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 52-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 56-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 57-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 58-text state = [ready]
    CHECK ok 59-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 60-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 63-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 64-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 65-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 66-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html?<20 bytes>
    WAIT ok 68-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 71-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120047 bytes) lacks [loaderr failed=1]
    CHECK ok 74-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120047 bytes) lacks [createPage -> card]
    CHECK ok 77-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120047 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 80-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120047 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 83-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120148 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 86-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120148 bytes) lacks [zandavel]
    CHECK ok 89-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (120148 bytes) lacks [312-555-01]
    CHECK ok 90-file-lacks: /var/log/messages (436051 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 91-file-lacks: /var/log/messages (436653 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-redirect-link — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +6 s, 2 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 23-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 25-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 26-still 0,140,756,930
    WAIT ok 29-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    WAIT ok 30-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 31-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 32-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 37-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 39-text state = [ready]
    WAIT ok 40-still 0,140,756,930
    CHECK ok 41-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 43-line: [jihad-bs] a server's redirect of the page to a tel: address: handed off, its load ended with no document
    WAIT ok 44-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 45-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 46-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 49-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 50-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 51-text state = [ready]
    WAIT ok 52-still 0,140,756,930
    CHECK ok 53-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 55-line: [jihad-bs] a server's redirect of the page to a sms: address: handed off, its load ended with no document
    WAIT ok 56-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 57-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 58-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 61-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 62-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 63-text state = [ready]
    WAIT ok 64-still 0,140,756,930
    CHECK ok 65-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    CHECK ok 66-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 67-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 70-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 71-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 72-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 73-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 75-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 78-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100078 bytes) lacks [loaderr failed=1]
    CHECK ok 81-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100078 bytes) lacks [createPage -> card]
    CHECK ok 84-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100180 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 87-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100180 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 90-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100180 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 93-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100180 bytes) lacks [zandavel]
    CHECK ok 96-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (100180 bytes) lacks [312-555-01]
    CHECK ok 97-file-lacks: /var/log/messages (547459 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 98-file-lacks: /var/log/messages (547459 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-redirect-typed — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 22-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 24-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 25-still 0,140,756,930
    WAIT ok 31-still 80,38,680,64
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    WAIT ok 38-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 39-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 45-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 46-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 47-text state = [ready]
    WAIT ok 48-still 0,140,756,930
    CHECK ok 49-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 54-still 80,38,680,64
    CHECK ok 55-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 57-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 60-line: [jihad-bs] a server's redirect of the page to a tel: address: handed off, its load ended with no document
    WAIT ok 61-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 62-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 63-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 66-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 67-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 68-text state = [ready]
    WAIT ok 69-still 0,140,756,930
    CHECK ok 70-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 75-still 80,38,680,64
    CHECK ok 76-region-equal: region 80,38-680,64: colours 167 hash 77d7424e rows 26 uniform 8 light 38-63 blue none = the sample's hash
    CHECK ok 77-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 78-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 81-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 82-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 83-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 84-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 86-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 89-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [loaderr failed=1]
    CHECK ok 92-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [createPage -> card]
    CHECK ok 95-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 98-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 101-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 104-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [zandavel]
    CHECK ok 107-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (114784 bytes) lacks [312-555-01]
    CHECK ok 108-file-lacks: /var/log/messages (662492 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 109-file-lacks: /var/log/messages (662492 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-script — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 23-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 25-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 26-still 0,140,756,930
    WAIT ok 28-launch: load done
    WAIT ok 29-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 30-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 31-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 36-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 37-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 38-text note = [timer: mail fired]
    WAIT ok 39-launch: load done
    WAIT ok 40-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 41-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 42-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 45-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 46-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 47-text note = [timer: tel fired]
    WAIT ok 48-launch: load done
    WAIT ok 49-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 50-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 54-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 55-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 56-text note = [timer: sms fired]
    WAIT ok 57-launch: load done
    WAIT ok 58-text state = [ready]
    WAIT ok 59-still 0,140,756,930
    WAIT ok 62-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 63-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 64-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 69-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 70-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 71-text state = [ready]
    WAIT ok 72-still 0,140,756,930
    CHECK ok 73-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    CHECK ok 74-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 75-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 78-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 79-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 80-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 81-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 83-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 86-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [loaderr failed=1]
    CHECK ok 89-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [createPage -> card]
    CHECK ok 92-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 95-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 98-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 101-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [zandavel]
    CHECK ok 104-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (142530 bytes) lacks [312-555-01]
    CHECK ok 105-file-lacks: /var/log/messages (811969 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 106-file-lacks: /var/log/messages (811969 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-tap-phone — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 24-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 27-still 0,140,756,930
    WAIT ok 30-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 31-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 32-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 37-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 39-text state = [ready]
    WAIT ok 40-still 0,140,756,930
    CHECK ok 41-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 43-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 44-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 45-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 50-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 52-text state = [ready]
    WAIT ok 53-still 0,140,756,930
    CHECK ok 54-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    CHECK ok 55-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 59-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 60-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 61-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 62-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 64-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 67-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [loaderr failed=1]
    CHECK ok 70-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [createPage -> card]
    CHECK ok 73-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 76-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 79-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 82-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [zandavel]
    CHECK ok 85-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (84699 bytes) lacks [312-555-01]
    CHECK ok 86-file-lacks: /var/log/messages (891581 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 87-file-lacks: /var/log/messages (891581 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-window-open — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +6 s, 2 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 24-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 27-still 0,140,756,930
    WAIT ok 30-line: [jihad-bs] window.open: a mailto: address handed off, no card
    WAIT ok 31-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 32-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 33-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 38-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 39-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 40-text state = [ready]
    WAIT ok 41-still 0,140,756,930
    CHECK ok 42-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 44-line: [jihad-bs] window.open: a tel: address handed off, no card
    WAIT ok 45-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 46-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 47-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 50-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 52-text state = [ready]
    WAIT ok 53-still 0,140,756,930
    CHECK ok 54-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 55-launch: load done
    WAIT ok 56-line: [jihad-bs] window.open of a mailto: address, stopped as a popup: handed off, no card
    WAIT ok 57-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 58-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 59-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 64-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 65-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 66-text note = [timer: open-mail fired]
    CHECK ok 67-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 68-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 71-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 72-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 73-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 74-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html?<20 bytes>
    WAIT ok 76-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 79-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107994 bytes) lacks [loaderr failed=1]
    CHECK ok 82-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107994 bytes) lacks [createPage -> card]
    CHECK ok 85-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (108096 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 88-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (108096 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 91-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (108096 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 94-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (108096 bytes) lacks [zandavel]
    CHECK ok 97-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (108096 bytes) lacks [312-555-01]
    CHECK ok 98-file-lacks: /var/log/messages (1030839 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 99-file-lacks: /var/log/messages (1030839 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

