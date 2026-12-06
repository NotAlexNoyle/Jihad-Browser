# Finger suite report — 2026-12-05T19:30:50

Shells: enyo, mochi, mojo. Scripts: 3. 704 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 51.1 ms after its picture, the median 0.7 (at most 125 late) | cavekit-flash.md R14 |
| enyo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/enyo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mochi | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 42.9 ms after its picture, the median -0.9 (at most 125 late) | cavekit-flash.md R14 |
| mochi | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mochi-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mojo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 34.8 ms after its picture, the median -2.3 (at most 125 late) | cavekit-flash.md R14 |
| mojo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mojo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (547501/817869205) jihad (start) running, process 7584
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (547507/778080018) jihad-mochi (start) running, process 18517
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (547515/399713942) jihad-mojo (start) running, process 29810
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

### enyo / flash-sound-read — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 29991: alive (state S, cpu ticks 381 to 431)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 6 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 1207: alive (state S, cpu ticks 779 to 799)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796517164499 1796517165879 1796517168708 1796517170087 1796517172375 1796517174004 1796517176711 1796517178212 1796517180587 1796517182296 1796517184874 1796517186377 1796517188796
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796517163684.2 ms by the reads' lowest (1796517163687.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 669 reads, 667 flips | 13 of 13 events paired: the sound 0.7 ms after its picture at the median, from -18.1 to 51.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796517166918.1, 4.6), (1796517191348.8, 9.7), (1796517191378.5, 14.9), (1796517191708.9, 21.4)] | without the sink's latency: from -18.1 to 51.1 | {"picture": 1796517164445.3, "sound": 1796517164496.4, "offset": 51.1, "offset_mixed": 51.1} | {"picture": 1796517165845.3, "sound": 1796517165878.4, "offset": 33.1, "offset_mixed": 33.1} | {"picture": 1796517168716.3, "sound": 1796517168709.9, "offset": -6.4, "offset_mixed": -6.4} | {"picture": 1796517170086.5, "sound": 1796517170090.0, "offset": 
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -18.1 ms against its picture without the sink's latency (-18.1 with it), the median 0.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 51.1 ms after its picture, the median 0.7 (at most 125 late)

### enyo / image-menu-daemon — pass

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +3 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 50-text paste = [paste files=1 type=image/png]
    WAIT ok 51-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]

### mochi / flash-sound-read — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +10 s, 14 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 9075: alive (state S, cpu ticks 378 to 430)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 12 content fr
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 12731: alive (state S, cpu ticks 773 to 790)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796517400801 1796517402181 1796517405010 1796517406389 1796517408677 1796517410306 1796517413013 1796517414514 1796517416889 1796517418598 1796517421176 1796517422679 1796517425098
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796517400483.4 ms by the reads' lowest (1796517400506.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 655 reads, 652 flips | 12 of 12 events paired: the sound -0.9 ms after its picture at the median, from -11.1 to 42.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796517404400.3, 3.0), (1796517428179.5, 6.6), (1796517428450.9, 10.6), (1796517428481.2, 17.7), (1796517428509.7, 23.0)] | without the sink's latency: from -11.1 to 42.9 | {"picture": 1796517402117.1, "sound": 1796517402160.1, "offset": 42.9, "offset_mixed": 42.9} | {"picture": 1796517405000.3, "sound": 1796517404989.2, "offset": -11.1, "offset_mixed": -11.1} | {"picture": 1796517406361.1, "sound": 1796517406368.4, "offset": 7.3, "offset_mixed": 7.3} | {"picture": 1796517408661.5, "sound": 1
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -11.1 ms against its picture without the sink's latency (-11.1 with it), the median -0.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 42.9 ms after its picture, the median -0.9 (at most 125 late)

### mochi / image-menu-daemon — pass

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 50-text paste = [paste files=1 type=image/png]
    WAIT ok 51-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]

### mojo / flash-sound-read — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +10 s, 5 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 19968: alive (state S, cpu ticks 390 to 442)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 23738: alive (state S, cpu ticks 775 to 792)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796517623288 1796517624668 1796517627497 1796517628876 1796517631164 1796517632793 1796517635500 1796517637001 1796517639376 1796517641085 1796517643663 1796517645165 1796517647585
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796517622551.4 ms by the reads' lowest (1796517622558.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 672 reads, 668 flips | 13 of 13 events paired: the sound -2.3 ms after its picture at the median, from -13.9 to 34.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796517623449.8, 3.4), (1796517623911.9, 7.5), (1796517650388.7, 15.8), (1796517650550.6, 19.2), (1796517650578.9, 24.3)] | without the sink's latency: from -13.9 to 34.8 | {"picture": 1796517623249.0, "sound": 1796517623283.8, "offset": 34.8, "offset_mixed": 34.8} | {"picture": 1796517624635.4, "sound": 1796517624665.9, "offset": 30.5, "offset_mixed": 30.5} | {"picture": 1796517627501.1, "sound": 1796517627495.2, "offset": -6.0, "offset_mixed": -6.0} | {"picture": 1796517628872.6, "sound": 1
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -13.9 ms against its picture without the sink's latency (-13.9 with it), the median -2.3 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 34.8 ms after its picture, the median -2.3 (at most 125 late)

### mojo / image-menu-daemon — pass

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 50-text paste = [paste files=1 type=image/png]
    WAIT ok 51-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]

