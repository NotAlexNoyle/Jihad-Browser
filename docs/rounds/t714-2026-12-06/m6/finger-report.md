# Finger suite report — 2026-12-07T05:12:56

Shells: mojo. Scripts: 5. 849 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | links-r5-bare | **fail** | 26 ok, 1 failed | mail account (mojo): kept: the bench up and its account on the device since this bench's password (up before the run: left as found at down) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localSto; frames: kept/mojo-links-r5-bare-30-file_.jpg, kept/mojo-links-r5-bare-r5-bare_-screen.jpg | cavekit-email-phone-links.md R5 |
| mojo | links-r5-full | **fail** | 23 ok, 4 failed | mail account (mojo): kept: the bench up and its account on the device since this bench's password (up before the run: left as found at down) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localSto; frames: kept/mojo-links-r5-full-36-file_.jpg, kept/mojo-links-r5-full-r5-full_-screen.jpg, kept/mojo-links-r5-full-50-no-file_.jpg, kept/mojo-links-r5-full-51-file_.jpg, kept/mojo-links-r5-full-54-region-equal_.jpg | cavekit-email-phone-links.md R5 |
| mojo | links-r5-hostile | **fail** | 26 ok, 4 failed | mail account (mojo): kept: the bench up and its account on the device since this bench's password (up before the run: left as found at down) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localSto; frames: kept/mojo-links-r5-hostile-39-file_.jpg, kept/mojo-links-r5-hostile-r5-hostile_-screen.jpg, kept/mojo-links-r5-hostile-53-no-file_.jpg, kept/mojo-links-r5-hostile-54-file_.jpg, kept/mojo-links-r5-hostile-57-region-equal_.jpg | cavekit-email-phone-links.md R5 |
| mojo | links-r5-long | **fail** | 26 ok, 1 failed | mail account (mojo): kept: the bench up and its account on the device since this bench's password (up before the run: left as found at down) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localSto; frames: kept/mojo-links-r5-long-37-file_.jpg, kept/mojo-links-r5-long-r5-long_-screen.jpg | cavekit-email-phone-links.md R5 |
| mojo | links-r5-split | **fail** | 23 ok, 4 failed | mail account (mojo): kept: the bench up and its account on the device since this bench's password (up before the run: left as found at down) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localSto; frames: kept/mojo-links-r5-split-32-file_.jpg, kept/mojo-links-r5-split-r5-split_-screen.jpg, kept/mojo-links-r5-split-46-no-file_.jpg, kept/mojo-links-r5-split-47-file_.jpg, kept/mojo-links-r5-split-50-region-equal_.jpg | cavekit-email-phone-links.md R5 |

## The device at the end

```
DEVICE ok job-enyo: (09193/940793926) jihad (start) running, process 22742
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (09200/298566961) jihad-mochi (start) running, process 19146
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (09205/124148145) jihad-mojo (start) running, process 22095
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

### mojo / links-r5-bare — fail

    mojo card on http://192.168.1.245:8077/jihad-links-r5.html: connected at +1 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 29-text state = [ready]
    CHECK FAIL 30-file: /media/internal/.jihad-mail-bench-account lacks [^[A-Za-z0-9]]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 32-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 33-still 0,140,756,930
    WAIT ok 36-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 37-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 39-quiet: no line loaderr failed=1\|createPage -> card for 6 s
    WAIT ok 40-still 0,460,740,740
    CHECK ok 44-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 45-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 46-text state = [ready]
    WAIT ok 47-still 0,140,756,930
    CHECK ok 48-region-equal: region 0,140-756,930: colours 264 hash 98e65227 rows 790 uniform 617 light 140-929 blue none = the sample's hash
    CHECK ok 49-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 50-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 53-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 54-url: load done uri=http://192.168.1.245:8077/jihad-links-r5.html
    WAIT ok 56-line: [jihad-bs] inject title=[jihad-links-r5]
    CHECK ok 59-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77821 bytes) lacks [loaderr failed=1]
    CHECK ok 62-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77821 bytes) lacks [createPage -> card]
    CHECK ok 65-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77821 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 68-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77821 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 71-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77821 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|too long to hand off]
    CHECK ok 74-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77821 bytes) lacks [zandavel]
    CHECK ok 77-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (77922 bytes) lacks [example\.\(com\|org\|net\)]
    CHECK ok 78-file-lacks: /var/log/messages (519713 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]

### mojo / links-r5-full — fail

    mojo card on http://192.168.1.245:8077/jihad-links-r5.html: connected at +1 s, load done at +6 s, 1 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 35-text state = [ready]
    CHECK FAIL 36-file: /media/internal/.jihad-mail-bench-account lacks [^[A-Za-z0-9]]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 38-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 39-still 0,140,756,930
    WAIT ok 42-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 43-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 44-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 45-quiet: no line loaderr failed=1\|createPage -> card for 6 s
    WAIT ok 46-still 0,460,740,740
    CHECK FAIL 50-no-file: still there after 30 s: /tmp/jihad-fl-apps/reads.owed 
    CHECK FAIL 51-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut on the device
    WAIT ok 52-text state = [ready]
    WAIT ok 53-still 0,140,756,930
    CHECK FAIL 54-region-equal: region 0,140-756,930: colours 360 hash 349a07e2 rows 790 uniform 0 light 140-929 blue none, the sample's hash 98e65227
    CHECK ok 55-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [email drafts read ok]
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [message drafts read ok]
    CHECK ok 59-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 60-url: load done uri=http://192.168.1.245:8077/jihad-links-r5.html
    WAIT ok 62-line: [jihad-bs] inject title=[jihad-links-r5]
    CHECK ok 65-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [loaderr failed=1]
    CHECK ok 68-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [createPage -> card]
    CHECK ok 71-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 74-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 77-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|too long to hand off]
    CHECK ok 80-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [zandavel]
    CHECK ok 83-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (72403 bytes) lacks [example\.\(com\|org\|net\)]
    CHECK ok 84-file-lacks: /var/log/messages (600022 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]

### mojo / links-r5-hostile — fail

    mojo card on http://192.168.1.245:8077/jihad-links-r5.html: connected at +1 s, load done at +6 s, 2 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 38-text state = [ready]
    CHECK FAIL 39-file: /media/internal/.jihad-mail-bench-account lacks [^[A-Za-z0-9]]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 42-still 0,140,756,930
    WAIT ok 45-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 46-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 47-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 48-quiet: no line loaderr failed=1\|createPage -> card for 6 s
    WAIT ok 49-still 0,460,740,740
    CHECK FAIL 53-no-file: still there after 30 s: /tmp/jihad-fl-apps/reads.owed 
    CHECK FAIL 54-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut on the device
    WAIT ok 55-text state = [ready]
    WAIT ok 56-still 0,140,756,930
    CHECK FAIL 57-region-equal: region 0,140-756,930: colours 360 hash 349a07e2 rows 790 uniform 0 light 140-929 blue none, the sample's hash 98e65227
    CHECK ok 58-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [email drafts read ok]
    CHECK ok 59-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [message drafts read ok]
    CHECK ok 62-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 63-url: load done uri=http://192.168.1.245:8077/jihad-links-r5.html
    WAIT ok 65-line: [jihad-bs] inject title=[jihad-links-r5]
    CHECK ok 68-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [loaderr failed=1]
    CHECK ok 71-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [createPage -> card]
    CHECK ok 74-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 77-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 80-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|too long to hand off]
    CHECK ok 83-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [zandavel]
    CHECK ok 86-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [example\.\(com\|org\|net\)]
    CHECK ok 87-file-lacks: /var/log/messages (680213 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 90-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (75104 bytes) lacks [pwned]
    CHECK ok 91-file-lacks: /var/log/messages (680213 bytes) lacks [jihad-browser[a-z-]*: .*pwned]
    CHECK ok 92-file-lacks: /var/log/messages (680962 bytes) lacks [pwned]

### mojo / links-r5-long — fail

    mojo card on http://192.168.1.245:8077/jihad-links-r5.html: connected at +1 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 36-text state = [ready]
    CHECK FAIL 37-file: /media/internal/.jihad-mail-bench-account lacks [^[A-Za-z0-9]]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 39-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 40-still 0,140,756,930
    WAIT ok 43-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 44-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 45-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 46-quiet: no line loaderr failed=1\|createPage -> card for 6 s
    WAIT ok 47-still 0,460,740,740
    CHECK ok 51-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 52-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 53-text state = [ready]
    WAIT ok 54-still 0,140,756,930
    CHECK ok 55-region-equal: region 0,140-756,930: colours 264 hash 98e65227 rows 790 uniform 617 light 140-929 blue none = the sample's hash
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 57-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 60-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 61-url: load done uri=http://192.168.1.245:8077/jihad-links-r5.html
    WAIT ok 63-line: [jihad-bs] inject title=[jihad-links-r5]
    CHECK ok 66-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [loaderr failed=1]
    CHECK ok 69-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [createPage -> card]
    CHECK ok 72-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 75-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 78-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|too long to hand off]
    CHECK ok 81-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [zandavel]
    CHECK ok 84-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (76642 bytes) lacks [example\.\(com\|org\|net\)]
    CHECK ok 85-file-lacks: /var/log/messages (768043 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]

### mojo / links-r5-split — fail

    mojo card on http://192.168.1.245:8077/jihad-links-r5.html: connected at +1 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 31-text state = [ready]
    CHECK FAIL 32-file: /media/internal/.jihad-mail-bench-account lacks [^[A-Za-z0-9]]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 34-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 35-still 0,140,756,930
    WAIT ok 38-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 39-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 41-quiet: no line loaderr failed=1\|createPage -> card for 6 s
    WAIT ok 42-still 0,460,740,740
    CHECK FAIL 46-no-file: still there after 30 s: /tmp/jihad-fl-apps/reads.owed 
    CHECK FAIL 47-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut on the device
    WAIT ok 48-text state = [ready]
    WAIT ok 49-still 0,140,756,930
    CHECK FAIL 50-region-equal: region 0,140-756,930: colours 360 hash 349a07e2 rows 790 uniform 0 light 140-929 blue none, the sample's hash 98e65227
    CHECK ok 51-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [email drafts read ok]
    CHECK ok 52-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [message drafts read ok]
    CHECK ok 55-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 56-url: load done uri=http://192.168.1.245:8077/jihad-links-r5.html
    WAIT ok 58-line: [jihad-bs] inject title=[jihad-links-r5]
    CHECK ok 61-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [loaderr failed=1]
    CHECK ok 64-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [createPage -> card]
    CHECK ok 67-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 70-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 73-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|too long to hand off]
    CHECK ok 76-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [zandavel]
    CHECK ok 79-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (74673 bytes) lacks [example\.\(com\|org\|net\)]
    CHECK ok 80-file-lacks: /var/log/messages (847182 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]

