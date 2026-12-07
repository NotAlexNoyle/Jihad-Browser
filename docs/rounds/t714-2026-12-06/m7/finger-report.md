# Finger suite report — 2026-12-07T05:35:29

Shells: mochi. Scripts: 2. 329 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | links-way-script | **pass** | 52 ok, 0 failed | app watch (mochi): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mochi-links-way-script-script-timer-mailto_-screen.jpg, kept/mochi-links-way-script-script-button-mailto_-screen.jpg | cavekit-email-phone-links.md R4 |
| mochi | links-way-tap-phone | **pass** | 36 ok, 0 failed | app watch (mochi): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mochi-links-way-tap-phone-tap-tel_-screen.jpg, kept/mochi-links-way-tap-phone-tap-sms_-screen.jpg | cavekit-email-phone-links.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (10024/894326357) jihad (start) running, process 11879
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (10031/297804873) jihad-mochi (start) running, process 27111
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (10036/869499540) jihad-mojo (start) running, process 22095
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

### mochi / links-way-script — pass

    mochi card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 23-text state = [ready]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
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
    CHECK ok 73-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    CHECK ok 74-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [email drafts read ok]
    CHECK ok 75-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [message drafts read ok]
    CHECK ok 77-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [history read ok]
    CHECK ok 78-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 79-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 80-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 81-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 83-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 85-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [loaderr failed=1]
    CHECK ok 88-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [createPage -> card]
    CHECK ok 91-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 94-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 97-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 100-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [zandavel]
    CHECK ok 103-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (145661 bytes) lacks [312-555-01]
    CHECK ok 105-file-lacks: /var/log/messages (1469419 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 106-file-lacks: /var/log/messages (1470191 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mochi / links-way-tap-phone — pass

    mochi card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 24-text state = [ready]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 27-still 0,140,756,930
    WAIT ok 30-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 31-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 32-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 37-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 39-text state = [ready]
    WAIT ok 40-still 0,140,756,930
    CHECK ok 41-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    WAIT ok 43-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 44-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 45-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 50-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 52-text state = [ready]
    WAIT ok 53-still 0,140,756,930
    CHECK ok 54-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    CHECK ok 55-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [email drafts read ok]
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [message drafts read ok]
    CHECK ok 58-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [history read ok]
    CHECK ok 59-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 60-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 61-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 62-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 64-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 66-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [loaderr failed=1]
    CHECK ok 69-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [createPage -> card]
    CHECK ok 72-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 75-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 78-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 81-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [zandavel]
    CHECK ok 84-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (77957 bytes) lacks [312-555-01]
    CHECK ok 86-file-lacks: /var/log/messages (1546538 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 87-file-lacks: /var/log/messages (1546914 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

