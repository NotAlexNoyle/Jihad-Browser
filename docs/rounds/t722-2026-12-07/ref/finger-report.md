# Finger suite report — 2026-12-07T14:23:58

Shells: mojo. Scripts: 1. 564 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | mojo-toolbar-icons | **fail** | 113 ok, 31 failed | icon personas: 5 of 5 put; the framework's pictures from /usr/palm/frameworks/mojo/submissions/506/images: 4 of 4; frames: kept/mojo-mojo-toolbar-icons-39-launch_.jpg, icons/mojo-mojo-toolbar-icons-none-white_.png, icons/mojo-mojo-toolbar-icons-none_.png, icons/mojo-mojo-toolbar-icons-p-none-back_.png, icons/mojo-mojo-toolbar-icons-p-none-forward_.png, icons/mojo-mojo-toolbar-icons-p-none-home_.png, icons/mojo-mojo-toolbar-icons-p-none-new_.png, icons/mojo-mojo-toolbar-icons-p-none-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-none-share_.png, icons/mojo-mojo-toolbar-icons-p-none-find_.png, icons/mojo-mojo-toolbar-icons-Red_.png, icons/mojo-mojo-toolbar-icons-p-Red-back_.png, icons/mojo-mojo-toolbar-icons-p-Red-forward_.png, icons/mojo-mojo-toolbar-icons-p-Red-home_.png, icons/mojo-mojo-toolbar-icons-p-Red-new_.png, icons/mojo-mojo-toolbar-icons-p-Red-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-Red-share_.png, icons/mojo-mojo-toolbar-icons-p-Red-find_.png, icons/mojo-mojo-toolbar-icons-Red-load_.png, icons/mojo-mojo-toolbar-icons-Red-card2_.png, icons/mojo-mojo-toolbar-icons-Blue-icons_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-back_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-forward_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-home_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-new_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-share_.png, icons/mojo-mojo-toolbar-icons-p-Blue-icons-find_.png, icons/mojo-mojo-toolbar-icons-Blue-icons-load_.png, icons/mojo-mojo-toolbar-icons-Blue-icons-card2_.png, icons/mojo-mojo-toolbar-icons-none-again_.png, icons/mojo-mojo-toolbar-icons-White_.png, icons/mojo-mojo-toolbar-icons-p-White-back_.png, icons/mojo-mojo-toolbar-icons-p-White-forward_.png, icons/mojo-mojo-toolbar-icons-p-White-home_.png, icons/mojo-mojo-toolbar-icons-p-White-new_.png, icons/mojo-mojo-toolbar-icons-p-White-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-White-share_.png, icons/mojo-mojo-toolbar-icons-p-White-find_.png, icons/mojo-mojo-toolbar-icons-White-load_.png, icons/mojo-mojo-toolbar-icons-White-card2_.png, icons/mojo-mojo-toolbar-icons-Black_.png, icons/mojo-mojo-toolbar-icons-p-Black-back_.png, icons/mojo-mojo-toolbar-icons-p-Black-forward_.png, icons/mojo-mojo-toolbar-icons-p-Black-home_.png, icons/mojo-mojo-toolbar-icons-p-Black-new_.png, icons/mojo-mojo-toolbar-icons-p-Black-bookmark_.png, icons/mojo-mojo-toolbar-icons-p-Black-share_.png, icons/mojo-mojo-toolbar-icons-p-Black-find_.png, icons/mojo-mojo-toolbar-icons-Black-load_.png, icons/mojo-mojo-toolbar-icons-Black-card2_.png, icons/mojo-mojo-toolbar-icons-Ink_.png, icons/mojo-mojo-toolbar-icons-Black-dis_.png, icons/mojo-mojo-toolbar-icons-Red-dis_.png, icons/mojo-mojo-toolbar-icons-Blue-icons-dis_.png, icons/mojo-mojo-toolbar-icons-White-dis_.png, icons/mojo-mojo-toolbar-icons-none-dis_.png | cavekit-mojo-toolbar-icons.md R1 R2 R3 R4 |

## The device at the end

```
DEVICE ok job-enyo: (41959/199554245) jihad (start) running, process 18876
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (41974/206489205) jihad-mochi (start) running, process 31791
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (41980/135477205) jihad-mojo (start) running, process 10115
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
DEVICE ok overall: 4% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mojo / mojo-toolbar-icons — fail

    mojo card on about:personas: connected at +3 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 33-rect sel:#mine .card
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 271 landed on document y 198)
    WAIT ok 37-pref lightweightThemes.isThemeSelected = [false]
    CHECK FAIL 39-launch: no load done for about:blank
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
    STREAM fs-mojo-mojo-toolbar-icons.fbs: 93 samples (9.8/s asked 10, read median 2.85 ms max 40.18 ms, mmap stride 8, re-read 2, torn 0), 31 flips, cpu 8.4% of a core, polls 767/s | shown frames while moving: 28 gaps, median 20.0 ms, p90 24 ms, max 245 ms | shown scroll: 0 rows over the stream (0 samples with the shift unknown); stale bands 0, uniform bands 0, still rows moved 0; the columns outside 0-768 changed in 0 samples | tracking (finger down, 1 samples): error median 0 px, max 0 px; lag median 82 ms, max 82 ms |   gesture at 1796671669892: the finger travelled 0 rows, the page showed 0 by the l
    CHECK FAIL 44-icons-r1-white: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none-white.png (the script's `icons none-white`))
    CHECK FAIL 52-icons-r1: no reading (CHECK FAIL icons: no kept frame mojo-mojo-toolbar-icons-none.png (the script's `icons none`))
    CHECK FAIL 53-icons-same: no reference frame docs/rounds/t722-2026-12-07/reference-bar.png (the bar before T-722, kept on the device first)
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

