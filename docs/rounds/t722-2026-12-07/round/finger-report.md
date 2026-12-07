# Finger suite report — 2026-12-07T15:03:47

Shells: mojo. Scripts: 2. 672 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | links-noapp | **pass** | 60 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, read as the card store; bookmarks not read: Mojo keeps its bookmarks in the card's localStorage, read as the card store; thumbnails rea; frames: kept/mojo-links-noapp-noapp-mailto_-screen.jpg, kept/mojo-links-noapp-noapp-tel_-screen.jpg, kept/mojo-links-noapp-noapp-sms_-screen.jpg, kept/mojo-links-noapp-open-mailto_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | mojo-toolbar-icons | **fail** | 114 ok, 30 failed | icon personas: 5 of 5 put; the framework's pictures from /usr/palm/frameworks/mojo/submissions/506/images: 4 of 4; frames: icons/mojo-mojo-toolbar-icons-none-white_.png, icons/mojo-mojo-toolbar-icons-none_.png, icons/mojo-mojo-toolbar-icons-p-none-back_.png, icons/mojo-mojo-toolbar-icons-p-none-forward_.png, icons/mojo-mojo-toolbar-icons-p-none-home_.png, icons/mojo-mojo-toolbar-icons-p-none-new_.png, icons/mojo-mojo-toolbar-icons-p-none-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-none-share_.png, icons/mojo-mojo-toolbar-icons-p-none-find_.png, icons/mojo-mojo-toolbar-icons-Red_.png, icons/mojo-mojo-toolbar-icons-p-Red-back_.png, icons/mojo-mojo-toolbar-icons-p-Red-forward_.png, icons/mojo-mojo-toolbar-icons-p-Red-home_.png, icons/mojo-mojo-toolbar-icons-p-Red-new_.png, icons/mojo-mojo-toolbar-icons-p-Red-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-Red-share_.png, icons/mojo-mojo-toolbar-icons-p-Red-find_.png, icons/mojo-mojo-toolbar-icons-Red-load_.png, icons/mojo-mojo-toolbar-icons-Red-card2_.png, icons/mojo-mojo-toolbar-icons-Blue-icons_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-back_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-forward_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-home_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-new_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-share_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-find_.png, icons/mojo-mojo-toolbar-icons-Blue-icons-load_.png, icons/mojo-mojo-toolbar-icons-Blue-icons-card2_.png, icons/mojo-mojo-toolbar-icons-none-again_.png, icons/mojo-mojo-toolbar-icons-White_.png, icons/mojo-mojo-toolbar-icons-p-White-back_.png, icons/mojo-mojo-toolbar-icons-p-White-forward_.png, icons/mojo-mojo-toolbar-icons-p-White-home_.png, icons/mojo-mojo-toolbar-icons-p-White-new_.png, icons/mojo-mojo-toolbar-icons-p-White-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-White-share_.png, icons/mojo-mojo-toolbar-icons-p-White-find_.png, icons/mojo-mojo-toolbar-icons-White-load_.png, icons/mojo-mojo-toolbar-icons-White-card2_.png, icons/mojo-mojo-toolbar-icons-Black_.png, icons/mojo-mojo-toolbar-icons-p-Black-back_.png, icons/mojo-mojo-toolbar-icons-p-Black-forward_.png, icons/mojo-mojo-toolbar-icons-p-Black-home_.png, icons/mojo-mojo-toolbar-icons-p-Black-new_.png, icons/mojo-mojo-toolbar-icons-p-Black-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-Black-share_.png, icons/mojo-mojo-toolbar-icons-p-Black-find_.png, icons/mojo-mojo-toolbar-icons-Black-load_.png, icons/mojo-mojo-toolbar-icons-Black-card2_.png, icons/mojo-mojo-toolbar-icons-Ink_.png, icons/mojo-mojo-toolbar-icons-Black-dis_.png, icons/mojo-mojo-toolbar-icons-Red-dis_.png, icons/mojo-mojo-toolbar-icons-Blue-icons-dis_.png, icons/mojo-mojo-toolbar-icons-White-dis_.png, icons/mojo-mojo-toolbar-icons-none-dis_.png | cavekit-mojo-toolbar-icons.md R1 R2 R3 R4 |

## The device at the end

```
DEVICE ok job-enyo: (44444/114783838) jihad (start) running, process 28029
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (44465/529208130) jihad-mochi (start) running, process 29404
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (44475/752386646) jihad-mojo (start) running, process 26246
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mojo / links-noapp — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +7 s, 1 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 25-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 27-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 28-still 0,140,756,930
    WAIT ok 31-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 32-card: the card said [\[test-hook\] armed]
    WAIT ok 34-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    WAIT ok 35-word: the card said [No app on this device opens this link\.]
    CHECK ok 37-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 39-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 41-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 42-still 0,140,756,930
    CHECK ok 43-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 45-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 46-card: the card said [\[test-hook\] armed]
    WAIT ok 48-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    WAIT ok 49-word: the card said [No app on this device opens this link\.]
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 54-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 55-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 56-still 0,140,756,930
    CHECK ok 57-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 59-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 60-card: the card said [\[test-hook\] armed]
    WAIT ok 62-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    WAIT ok 63-word: the card said [No app on this device opens this link\.]
    CHECK ok 65-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 67-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 68-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 69-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 70-still 0,140,756,930
    CHECK ok 71-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 73-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 74-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 75-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 76-quiet-word: no card said No app on this device opens this link\. (since the mark, 3 s more)
    CHECK ok 81-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 82-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 83-text state = [ready]
    WAIT ok 84-still 0,140,756,930
    CHECK ok 85-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    CHECK ok 86-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 87-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 88-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [email drafts read ok]
    CHECK ok 89-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [message drafts read ok]
    CHECK ok 92-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 93-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 94-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 95-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 97-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 100-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [loaderr failed=1]
    CHECK ok 103-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [createPage -> card]
    CHECK ok 106-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 109-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 112-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 115-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [zandavel]
    CHECK ok 118-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (83448 bytes) lacks [312-555-01]
    CHECK ok 119-file-lacks: /var/log/messages (221569 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 120-file-lacks: /var/log/messages (221569 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / mojo-toolbar-icons — fail

    mojo card on about:personas: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 33-rect sel:#mine .card
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 271 landed on document y 198)
    WAIT ok 37-pref lightweightThemes.isThemeSelected = [false]
    WAIT ok 39-launch: load done
    WAIT ok 40-launch: load done
    WAIT ok 42-load
    WAIT ok 46-launch: load done
    WAIT ok 47-launch: load done
    WAIT ok 49-load
    WAIT ok 50-rect sel:#mine .card
    WAIT ok 64-rect sel:#files button[data-file='jihad-icons-red.xpi']
    CHECK ok 66-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK ok 69-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 70-pref lightweightThemes.isThemeSelected = [true]
    CHECK ok 71-quiet: no line FATAL for 4 s
    WAIT ok 73-rect sel:#mine .card
    WAIT ok 86-launch: load done
    WAIT ok 88-load
    WAIT ok 89-rect sel:#mine .card
    WAIT ok 94-card-open: load done
    WAIT ok 95-rect sel:#mine .card
    WAIT ok 96-launch: load done
    WAIT ok 97-launch: load done
    WAIT ok 98-launch: load done
    WAIT ok 100-load
    WAIT ok 101-rect sel:#mine .card
    WAIT ok 106-rect sel:#files button[data-file='jihad-icons-blue-icons.xpi']
    CHECK ok 108-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-2.fifo
    CHECK ok 111-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 112-pref lightweightThemes.isThemeSelected = [true]
    CHECK ok 113-quiet: no line FATAL for 4 s
    WAIT ok 115-rect sel:#mine .card
    WAIT ok 128-launch: load done
    WAIT ok 130-load
    WAIT ok 131-rect sel:#mine .card
    WAIT ok 136-card-open: load done
    WAIT ok 137-rect sel:#mine .card
    WAIT ok 138-launch: load done
    WAIT ok 139-launch: load done
    WAIT ok 140-launch: load done
    WAIT ok 142-load
    WAIT ok 143-rect sel:#mine .card
    WAIT ok 149-pref lightweightThemes.isThemeSelected = [false]
    CHECK ok 150-quiet: no line FATAL for 4 s
    WAIT ok 158-rect sel:#files button[data-file='jihad-icons-white.xpi']
    CHECK ok 160-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-3.fifo
    CHECK ok 162-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 163-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 164-rect sel:#mine .card
    WAIT ok 176-launch: load done
    WAIT ok 178-load
    WAIT ok 179-rect sel:#mine .card
    WAIT ok 184-card-open: load done
    WAIT ok 185-rect sel:#mine .card
    WAIT ok 186-launch: load done
    WAIT ok 187-launch: load done
    WAIT ok 188-launch: load done
    WAIT ok 190-load
    WAIT ok 191-rect sel:#mine .card
    WAIT ok 197-rect sel:#files button[data-file='jihad-icons-black.xpi']
    CHECK ok 199-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-4.fifo
    CHECK ok 201-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 202-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 203-rect sel:#mine .card
    WAIT ok 215-launch: load done
    WAIT ok 217-load
    WAIT ok 218-rect sel:#mine .card
    WAIT ok 223-card-open: load done
    WAIT ok 224-rect sel:#mine .card
    WAIT ok 225-launch: load done
    WAIT ok 226-launch: load done
    WAIT ok 227-launch: load done
    WAIT ok 229-load
    WAIT ok 230-rect sel:#mine .card
    WAIT ok 236-rect sel:#files button[data-file='jihad-icons-ink.xpi']
    CHECK ok 238-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-5.fifo
    CHECK ok 240-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 241-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 242-rect sel:#mine .card
    WAIT ok 246-launch: load done
    WAIT ok 247-rect sel:#mine .card
    WAIT ok 249-rect sel:#files button[data-file='jihad-icons-black.xpi']
    CHECK ok 251-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-6.fifo
    CHECK ok 253-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 254-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 255-rect sel:#mine .card
    WAIT ok 257-card-open: load done
    WAIT ok 260-launch: load done
    WAIT ok 261-rect sel:#mine .card
    WAIT ok 263-rect sel:#files button[data-file='jihad-icons-red.xpi']
    CHECK ok 265-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-7.fifo
    CHECK ok 267-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 268-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 269-rect sel:#mine .card
    WAIT ok 271-card-open: load done
    WAIT ok 274-launch: load done
    WAIT ok 275-rect sel:#mine .card
    WAIT ok 277-rect sel:#files button[data-file='jihad-icons-blue-icons.xpi']
    CHECK ok 279-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-8.fifo
    CHECK ok 281-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 282-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 283-rect sel:#mine .card
    WAIT ok 285-card-open: load done
    WAIT ok 288-launch: load done
    WAIT ok 289-rect sel:#mine .card
    WAIT ok 291-rect sel:#files button[data-file='jihad-icons-white.xpi']
    CHECK ok 293-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-9.fifo
    CHECK ok 295-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 296-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 297-rect sel:#mine .card
    WAIT ok 299-card-open: load done
    WAIT ok 302-launch: load done
    WAIT ok 303-rect sel:#mine .card
    WAIT ok 305-pref lightweightThemes.isThemeSelected = [false]
    WAIT ok 307-card-open: load done
    STREAM fs-mojo-mojo-toolbar-icons.fbs: 77 samples (10.0/s asked 10, read median 2.7 ms max 36.13 ms, mmap stride 8, re-read 1, torn 0), 18 flips, cpu 8.2% of a core, polls 790/s | shown frames while moving: 16 gaps, median 20.0 ms, p90 27 ms, max 91 ms | shown scroll: 0 rows over the stream (0 samples with the shift unknown); stale bands 0, uniform bands 0, still rows moved 0; the columns outside 0-768 changed in 0 samples | tracking (finger down, 2 samples): error median 0.0 px, max 0 px; lag median 65.5 ms, max 115 ms |   gesture at 1796674174051: the finger travelled 0 rows, the page showed 0 by t
    CHECK FAIL 44-icons-r1-white: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none-white.png (the script's `icons none-white`))
    CHECK FAIL 52-icons-r1: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 53-icons-same: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 61-icons-pressed: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 74-icons-change: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 76-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 84-icons-pressed: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 91-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 103-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 116-icons-change: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 118-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 126-icons-pressed: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 133-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 145-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 152-icons-change: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 154-icons-equal: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 166-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 174-icons-pressed: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 181-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 193-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 205-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 213-icons-pressed: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 220-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 232-icons-tint: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 244-icons-equal: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 259-icons-disabled: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 273-icons-disabled: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 287-icons-disabled: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 301-icons-disabled: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 309-icons-disabled: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))

