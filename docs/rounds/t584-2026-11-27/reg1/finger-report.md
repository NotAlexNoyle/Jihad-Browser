# Finger suite report — 2026-12-05T17:55:54

Shells: enyo, mochi, mojo. Scripts: 22. 5581 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-crash | **fail** | 38 ok, 1 failed | CHECK FAIL 73-rss-within: the daemon's resident memory 164168 kB, 34672 kB over the mark (at most 30720); frames: kept/enyo-flash-crash-stopped_.jpg, kept/enyo-flash-crash-held_.jpg, kept/enyo-flash-crash-73-rss-within_.jpg | cavekit-flash.md R10 |
| enyo | flash-fullscreen | **pass** | 8 ok, 0 failed | CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes); frames: kept/enyo-flash-fullscreen-fullscreen_.jpg | cavekit-flash.md R4 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 113 max 176 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 151.5 ms after its picture, the median 62.2 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.0 ms after it at the median, 115.8 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 80.9 ms after its picture, the median 60.4 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 38.5 ms after its picture, the median -4.7 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-video-bbb-512kb | **pass** | 9 ok, 0 failed | CHECK ok 23-plugin: plugin-container 19600: alive (state S, cpu ticks 3170 to 3425) | cavekit-flash.md R8 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 23457: alive (state S, cpu ticks 2348 to 2363) | cavekit-flash.md R8 |
| enyo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 30187: alive (state S, cpu ticks 912 to 929) | cavekit-flash.md R8 |
| enyo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 1940: alive (state S, cpu ticks 1550 to 1568) | cavekit-flash.md R8 |
| enyo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 6113: alive (state S, cpu ticks 1394 to 1411) | cavekit-flash.md R8 |
| enyo | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 10148: alive (state S, cpu ticks 1490 to 1503) | cavekit-flash.md R8 |
| enyo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 14258: alive (state S, cpu ticks 725 to 735) | cavekit-flash.md R8 |
| enyo | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 17736: alive (state S, cpu ticks 1123 to 1135) | cavekit-flash.md R8 |
| enyo | flash-video-real-camtasia | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| enyo | flash-video-real-getty | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| enyo | flash-video-real-jwplayer | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| enyo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 21633: alive (state S, cpu ticks 809 to 828) | cavekit-flash.md R8 |
| enyo | flash-video-spark-240 | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 26987: alive (state S, cpu ticks 633 to 650) | cavekit-flash.md R8 |
| enyo | flash-video-vp6-176 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 31007: alive (state S, cpu ticks 2978 to 2998) | cavekit-flash.md R8 |
| mochi | flash-crash | **fail** | 38 ok, 1 failed | CHECK FAIL 73-rss-within: the daemon's resident memory 216776 kB, 89920 kB over the mark (at most 30720); frames: kept/mochi-flash-crash-stopped_.jpg, kept/mochi-flash-crash-held_.jpg, kept/mochi-flash-crash-73-rss-within_.jpg | cavekit-flash.md R10 |
| mochi | flash-fullscreen | **pass** | 8 ok, 0 failed | CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes); frames: kept/mochi-flash-fullscreen-fullscreen_.jpg | cavekit-flash.md R4 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 121 max 181 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -46.4 ms against its picture without the sink's latency (-46.4 with it), the median 65.5 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 58.6 ms after it at the median, 420.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 153.3 ms after its picture, the median 77.5 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 36.2 ms after its picture, the median -1.0 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-video-bbb-512kb | **pass** | 9 ok, 0 failed | CHECK ok 23-plugin: plugin-container 10794: alive (state R, cpu ticks 3502 to 3755) | cavekit-flash.md R8 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 14494: alive (state S, cpu ticks 2356 to 2371) | cavekit-flash.md R8 |
| mochi | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 20958: alive (state S, cpu ticks 928 to 941) | cavekit-flash.md R8 |
| mochi | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 24960: alive (state S, cpu ticks 1535 to 1554) | cavekit-flash.md R8 |
| mochi | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 28925: alive (state S, cpu ticks 1448 to 1465) | cavekit-flash.md R8 |
| mochi | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 561: alive (state S, cpu ticks 1532 to 1547) | cavekit-flash.md R8 |
| mochi | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 4843: alive (state S, cpu ticks 770 to 784) | cavekit-flash.md R8 |
| mochi | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 8517: alive (state S, cpu ticks 1084 to 1098) | cavekit-flash.md R8 |
| mochi | flash-video-real-camtasia | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| mochi | flash-video-real-getty | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| mochi | flash-video-real-jwplayer | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| mochi | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 12479: alive (state S, cpu ticks 814 to 836) | cavekit-flash.md R8 |
| mochi | flash-video-spark-240 | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 17735: alive (state S, cpu ticks 619 to 640) | cavekit-flash.md R8 |
| mochi | flash-video-vp6-176 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 21735: alive (state S, cpu ticks 2938 to 2960) | cavekit-flash.md R8 |
| mojo | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 73-rss-within: the daemon's resident memory 145524 kB, 17944 kB from the mark (at most 30720); frames: kept/mojo-flash-crash-stopped_.jpg, kept/mojo-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mojo | flash-fullscreen | **pass** | 8 ok, 0 failed | CHECK ok 20-flash-behind: the colour 00ff00 in 192 of 192 cells (wanted yes); frames: kept/mojo-flash-fullscreen-fullscreen_.jpg | cavekit-flash.md R4 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 149 max 201 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.0 ms after it at the median, 147.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.6 ms after it at the median, 140.7 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 95.2 ms after its picture, the median 69.3 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 46.7 ms after its picture, the median -3.2 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-video-bbb-512kb | **pass** | 9 ok, 0 failed | CHECK ok 23-plugin: plugin-container 1710: alive (state R, cpu ticks 3252 to 3517) | cavekit-flash.md R8 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 5497: alive (state S, cpu ticks 2446 to 2460) | cavekit-flash.md R8 |
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 12475: alive (state S, cpu ticks 914 to 931) | cavekit-flash.md R8 |
| mojo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 16412: alive (state S, cpu ticks 1529 to 1549) | cavekit-flash.md R8 |
| mojo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 20443: alive (state S, cpu ticks 1445 to 1461) | cavekit-flash.md R8 |
| mojo | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 24616: alive (state S, cpu ticks 1502 to 1518) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 28607: alive (state S, cpu ticks 739 to 752) | cavekit-flash.md R8 |
| mojo | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 32318: alive (state S, cpu ticks 1083 to 1099) | cavekit-flash.md R8 |
| mojo | flash-video-real-camtasia | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| mojo | flash-video-real-getty | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| mojo | flash-video-real-jwplayer | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-flash.md R8 |
| mojo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 3810: alive (state S, cpu ticks 766 to 784) | cavekit-flash.md R8 |
| mojo | flash-video-spark-240 | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 9320: alive (state S, cpu ticks 610 to 627) | cavekit-flash.md R8 |
| mojo | flash-video-vp6-176 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 13558: alive (state S, cpu ticks 2960 to 2981) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (546673/185157957) jihad (start) running, process 5200
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (546682/216442845) jihad-mochi (start) running, process 28313
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (546692/883761360) jihad-mojo (start) running, process 20030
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

### enyo / flash-crash — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 5 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 15757: alive (state S, cpu ticks 142 to 185)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 26-probe-has: the probe's answer holds [marked]
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 31-differs sel:embed
    WAIT ok 32-still sel:embed
    WAIT ok 33-content sel:embed
    WAIT ok 36-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 37-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 38-plugin: plugin-container 16654: alive (state S, cpu ticks 94 to 176)
    CHECK ok 39-audio: the movie's audio: open running audible
    WAIT ok 40-changed sel:embed
    CHECK ok 42-probe-has: the probe's answer holds [marked]
    CHECK ok 44-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 45-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 47-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 48-plugin: plugin-container 17105: alive (state S, cpu ticks 71 to 157)
    CHECK ok 49-audio: the movie's audio: open running audible
    CHECK ok 51-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 52-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    WAIT ok 54-line: [jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so
    CHECK ok 55-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 56-plugins: plugin-containers: none (at most 0)
    WAIT ok 57-content sel:embed
    WAIT ok 60-load
    WAIT ok 61-rect sel:embed
    CHECK ok 62-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 63-plugins: plugin-containers: none (at most 0)
    WAIT ok 64-content sel:embed
    CHECK ok 65-quiet: no line InstantiatePluginInstance for 46 s
    WAIT ok 67-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 68-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 69-plugin: plugin-container 19202: alive (state S, cpu ticks 92 to 162)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-changed sel:embed
    CHECK ok 72-plugins: plugin-containers: 19202:S (at most 1)
    CHECK FAIL 73-rss-within: the daemon's resident memory 164168 kB, 34672 kB over the mark (at most 30720)

### enyo / flash-fullscreen — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-instr-features.swf&vars=fs=1: connected at +2 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames off the mai
    WAIT ok 8-text ready = [ready features ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 9-text kid = [kid w=376]
    WAIT ok 11-text fs = [fs fullScreen]
    WAIT ok 14-text fs = [fs normal]
    WAIT ok 17-text fs = [fs fullScreen]
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 42 (14.0/s), reads 47, distinct 43, spacing median 67 p90 96 max 126 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 99 max 147 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 43 (14.3/s), reads 50, distinct 44, spacing median 66 p90 89 max 126 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 48 (16.0/s), changes 28 (9.3/s), reads 49, distinct 29, spacing median 53 p90 113 max 151 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 113 max 176 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (1128 1128 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 2966: alive (state S, cpu ticks 443 to 462)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796511842989 1796511846100 1796511849351 1796511852532 1796511855829 1796511859103 1796511862308 1796511865558 1796511868879 1796511872106 | tap at 1796511842508 ms: the first sound 481 ms after it | tap at 1796511845742 ms: the first sound 358 ms after it | tap at 1796511848975 ms: the first sound 376 ms after it | tap at 1796511852211 ms: the first sound 321 ms after it | tap at 1796511855505 ms: the first sound 324 ms after it | tap at 1796511858746 ms: the first sound 357 ms after it | tap at 1796511861988 ms: the first sound 320 ms after it | tap at 1796511865225 ms: the first sound 333 ms after it | tap at 1796511868538 ms: the first sound 341 ms after it | tap at 1796511871791 ms: the first sound 315 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796511840877.3 ms by the reads' lowest (1796511841116.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 366 reads, 350 flips | 10 of 10 events paired: the sound 62.2 ms after its picture at the median, from 47.9 to 151.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796511843141.9, 4.6), (1796511847331.4, 8.3), (1796511883080.0, 11.5), (1796511886089.2, 8.3), (1796511892610.2, 11.6), (1796511896880.8, 20.2), (1796511896912.4, 28.6)] | without the sink's latency: from 47.9 to 151.5 | a tap's first changed picture 41.5 ms after it at the median, 90.2 at most | {"tap": 1796511842508.0, "picture_wait": 90.2, "sound_wait": 241.8, "offset": 151.5, "offset_mixed": 151.5} | {"tap": 1796511845742.0, "picture_wait": 54.6, "sound_wait": 126.5, "offset": 71.9, "off
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 47.9 ms against its picture without the sink's latency (47.9 with it), the median 62.2 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 151.5 ms after its picture, the median 62.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.5 ms after it at the median, 90.2 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 7715: alive (state S, cpu ticks 417 to 437)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796511966275 1796511969577 1796511972920 1796511976219 1796511979514 | tap at 1796511962553 ms: the first sound 3722 ms after it | tap at 1796511966079 ms: the first sound 196 ms after it | tap at 1796511969431 ms: the first sound 146 ms after it | tap at 1796511972726 ms: the first sound 194 ms after it | tap at 1796511976051 ms: the first sound 168 ms after it | tap at 1796511979335 ms: the first sound 179 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796511960774.2 ms by the reads' lowest (1796511960799.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 275 reads, 262 flips | 5 of 6 events paired: the sound 91.8 ms after its picture at the median, from 63.7 to 114.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796511967187.5, 3.0), (1796511995378.0, 6.1), (1796511995567.8, 10.2), (1796511995759.1, 15.7), (1796511995787.1, 20.5), (1796511995819.6, 29.7)] | without the sink's latency: from 63.7 to 114.7 | a tap's first changed picture 67.0 ms after it at the median, 115.8 at most | {"tap": 1796511962553.0, "picture_wait": 115.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796511966079.0, "picture_wait": 58.6, "sound_wait": 173.3, "offset": 114.7, "offset_mixed": 114.7} | {"tap"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 63.7 ms against its picture without the sink's latency (63.7 with it), the median 91.8 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 114.7 ms after its picture, the median 91.8 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.0 ms after it at the median, 115.8 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 10 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 11976: alive (state S, cpu ticks 2591 to 2605)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796512061335 1796512062714 1796512065001 1796512066630 1796512069338 1796512070839 1796512073214 1796512074922 1796512077501 1796512079003 1796512081422
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796512059140.2 ms by the reads' lowest (1796512059166.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 984 reads, 980 flips | 11 of 11 events paired: the sound 60.4 ms after its picture at the median, from 41.1 to 80.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796512059189.5, 3.1), (1796512086801.1, 8.7), (1796512087132.5, 15.9)] | without the sink's latency: from 41.1 to 80.9 | {"picture": 1796512061263.7, "sound": 1796512061309.7, "offset": 46.0, "offset_mixed": 46.0} | {"picture": 1796512062649.0, "sound": 1796512062690.1, "offset": 41.1, "offset_mixed": 41.1} | {"picture": 1796512064905.7, "sound": 1796512064977.1, "offset": 71.4, "offset_mixed": 71.4} | {"picture": 1796512066546.3, "sound": 1796512066605.5, "offset": 59.2, "offset_mixed": 59.2
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 41.1 ms against its picture without the sink's latency (41.1 with it), the median 60.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 80.9 ms after its picture, the median 60.4 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 15848: alive (state S, cpu ticks 777 to 798)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796512148417 1796512149797 1796512152626 1796512154005 1796512156293 1796512157922 1796512160629 1796512162130 1796512164505 1796512166214 1796512168792 1796512170295 1796512172714
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796512148094.4 ms by the reads' lowest (1796512148122.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 662 reads, 656 flips | 12 of 12 events paired: the sound -4.7 ms after its picture at the median, from -11.9 to 38.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796512150431.9, 3.4), (1796512175570.8, 7.1), (1796512176063.5, 12.2), (1796512176091.4, 16.9), (1796512176121.9, 24.2)] | without the sink's latency: from -11.9 to 38.5 | {"picture": 1796512149731.7, "sound": 1796512149770.2, "offset": 38.5, "offset_mixed": 38.5} | {"picture": 1796512152607.5, "sound": 1796512152601.6, "offset": -6.0, "offset_mixed": -6.0} | {"picture": 1796512153985.4, "sound": 1796512153979.9, "offset": -5.6, "offset_mixed": -5.6} | {"picture": 1796512156264.8, "sound": 1
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -11.9 ms against its picture without the sink's latency (-11.9 with it), the median -4.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 38.5 ms after its picture, the median -4.7 (at most 125 late)

### enyo / flash-video-bbb-512kb — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 15-rect m
    WAIT ok 16-content m
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 780 rms 174 frames 45056 hz 2103 env 534,670,615,537,780,698, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 0,83-426,321: 6.0 s, flips 174 (29.0/s), changes 123 (20.5/s), reads 175, distinct 124, spacing median 29 p90 58 max 155 ms (wanted 15..40/s)
    CHECK ok 20-quiet: no line zzzz-nothing for 14 s
    CHECK ok 21-flash-rate: content 0,83-426,321: 6.0 s, flips 213 (35.5/s), changes 139 (23.2/s), reads 214, distinct 140, spacing median 26 p90 43 max 131 ms (wanted 15..40/s)
    CHECK ok 22-flash-drawn: drawn: region 0,83-426,321: colours 4096 hash 593232f9 rows 238 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 19600: alive (state S, cpu ticks 3170 to 3425)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 5 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.959 dropped=28 fps=32.520325203252035]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1489 rms 331 frames 45056 hz 166 env 870,858,1292,1132,1400,1489, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.732]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.732]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1568 frames 45056 hz 446 env 5196,8183,8401,4820,4647,4153, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=13.792]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.501 dropped=36 fps=23.923444976076556]
    CHECK ok 34-number: vseekms = 172 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.463 (wanted 37..46)
    CHECK ok 36-number: vtime = 43.493 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.23 dropped=105 fps=24.115755627009648 710 ms before]
    CHECK ok 38-number: vendtime = 86.23 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 23457: alive (state S, cpu ticks 2348 to 2363)

### enyo / flash-video-flowplayer — pass

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,83-478,511: 3.0 s, flips 22 (7.3/s), changes 22 (7.3/s), reads 30, distinct 23, spacing median 60 p90 106 max 1597 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,83-478,511: 2.0 s, flips 29 (14.5/s), changes 29 (14.5/s), reads 30, distinct 30, spacing median 68 p90 87 max 109 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,83-478,511: colours 3650 hash aa21761c rows 428 uniform 95 light 83-510 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 24-plugin: plugin-container 30187: alive (state S, cpu ticks 912 to 929)

### enyo / flash-video-h264-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +2 s, load done at +9 s, 6 content frames at +9 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=0.549 dropped=0 fps=50.847457627118644]
    CHECK ok 19-flash-rate: content 40,123-440,421: 6.0 s, flips 133 (22.2/s), changes 97 (16.2/s), reads 136, distinct 95, spacing median 29 p90 89 max 259 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 1ffc0a65 rows 298 uniform 0 light none blue none
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3895,3897,3896,3894,3897,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 863b8a60 rows 298 uniform 0 light none blue 227-246
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.801 dropped=76 fps=53.191489361702125 260 ms before]
    CHECK ok 26-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 19.801 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 76 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash dbb3113b rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 1940: alive (state S, cpu ticks 1550 to 1568)

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=2.608 dropped=15 fps=72.46376811594203]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 127 (21.2/s), changes 91 (15.2/s), reads 129, distinct 88, spacing median 34 p90 99 max 242 ms (wanted 13.4..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 3654 hash 41d764ca rows 298 uniform 0 light none blue 123-420
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3895,3895,3894,3895,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 3937 hash 8b7eedd0 rows 298 uniform 0 light none blue 123-420
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.644 dropped=64 fps=55.55555555555556 536 ms before]
    CHECK ok 25-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.644 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 64 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,123-440,421: colours 3686 hash 9b9f2ee5 rows 298 uniform 0 light none blue 123-420
    CHECK ok 29-plugin: plugin-container 6113: alive (state S, cpu ticks 1394 to 1411)

### enyo / flash-video-h264-480 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +9 s, 8 content frames at +9 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=1.593 dropped=13 fps=49.66887417218543]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 100 (16.7/s), changes 81 (13.5/s), reads 104, distinct 78, spacing median 44 p90 121 max 267 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 3349 hash 8d68232f rows 298 uniform 0 light none blue 123-420
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3896,3893,3895,3895,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 3398 hash 60ef91ed rows 298 uniform 0 light none blue 123-420
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.278 dropped=98 fps=50.67567567567568 790 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.278 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 98 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,123-440,421: colours 3453 hash 9b0abca1 rows 298 uniform 0 light none blue 123-420
    CHECK ok 29-plugin: plugin-container 10148: alive (state S, cpu ticks 1490 to 1503)

### enyo / flash-video-h264-mp4 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +2 s, load done at +9 s, 5 content frames at +9 s
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=1.867 dropped=28 fps=0]
    CHECK ok 16-flash-rate: content 40,123-440,421: 3.0 s, flips 84 (28.0/s), changes 60 (20.0/s), reads 85, distinct 60, spacing median 27 p90 77 max 178 ms (wanted 8.7..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash cf9c4487 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.933 dropped=33 fps=59.7609561752988 110 ms before]
    CHECK ok 20-number: vendtime = 9.933 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 33 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash a0c5f82b rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 14258: alive (state S, cpu ticks 725 to 735)

### enyo / flash-video-mediaelement — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +2 s, load done at +14 s, 22 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,83-640,441: 3.0 s, flips 114 (38.0/s), changes 90 (30.0/s), reads 115, distinct 91, spacing median 24 p90 36 max 86 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash 96325afc rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 17736: alive (state S, cpu ticks 1123 to 1135)

### enyo / flash-video-real-camtasia — not run

    needs internet (run with --with internet)

### enyo / flash-video-real-getty — not run

    needs internet (run with --with internet)

### enyo / flash-video-real-jwplayer — not run

    needs internet (run with --with internet)

### enyo / flash-video-slow — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +2 s, load done at +9 s, 7 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4004 hash 03060258 rows 298 uniform 0 light none blue 198-217
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.989]
    CHECK ok 19-plugin: plugin-container 21633: alive (state S, cpu ticks 279 to 303)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.989]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.696 dropped=2 fps=25.157232704402517 652 ms before]
    CHECK ok 24-number: vmaxgap = 17438 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.989 (wanted 3..16)
    CHECK ok 26-number: vendtime = 19.696 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 21633: alive (state S, cpu ticks 809 to 828)

### enyo / flash-video-spark-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +1 s, load done at +8 s, 6 content frames at +8 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=2.064 dropped=3 fps=25.6]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 141 (23.5/s), changes 141 (23.5/s), reads 142, distinct 141, spacing median 40 p90 60 max 144 ms (wanted 12.5..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 8155dea8 rows 298 uniform 0 light none blue none
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3894,3895,3897,3895,3897,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash ee204738 rows 298 uniform 0 light none blue 215-234
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=31 fps=24.883359253499222 212 ms before]
    CHECK ok 24-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 19.853 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 31 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 26987: alive (state S, cpu ticks 633 to 650)

### enyo / flash-video-vp6-176 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +2 s, load done at +9 s, 12 content fra
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=2.716 dropped=15 fps=24.67105263157895]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,123-440,421: 10.0 s, flips 238 (23.8/s), changes 238 (23.8/s), reads 239, distinct 239, spacing median 40 p90 57 max 168 ms (wanted 8.7..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 22d1ace6 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=18.782]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=64.705 dropped=21 fps=24.193548387096776]
    CHECK ok 22-number: vtime = 64.705 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.36 dropped=96 fps=24.232633279483036 846 ms before]
    CHECK ok 24-audio-watched: the audio watched: 95 readings over 102 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.36 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 31007: alive (state S, cpu ticks 2978 to 2998)

### mochi / flash-crash — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +11 s, 3 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 6647: alive (state S, cpu ticks 128 to 172)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 26-probe-has: the probe's answer holds [marked]
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 31-differs sel:embed
    WAIT ok 32-still sel:embed
    WAIT ok 33-content sel:embed
    WAIT ok 36-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 37-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 38-plugin: plugin-container 7592: alive (state S, cpu ticks 100 to 184)
    CHECK ok 39-audio: the movie's audio: open running audible
    WAIT ok 40-changed sel:embed
    CHECK ok 42-probe-has: the probe's answer holds [marked]
    CHECK ok 44-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 45-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 47-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 48-plugin: plugin-container 8016: alive (state S, cpu ticks 71 to 157)
    CHECK ok 49-audio: the movie's audio: open running audible
    CHECK ok 51-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 52-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    WAIT ok 54-line: [jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so
    CHECK ok 55-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 56-plugins: plugin-containers: none (at most 0)
    WAIT ok 57-content sel:embed
    WAIT ok 60-load
    WAIT ok 61-rect sel:embed
    CHECK ok 62-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 63-plugins: plugin-containers: none (at most 0)
    WAIT ok 64-content sel:embed
    CHECK ok 65-quiet: no line InstantiatePluginInstance for 46 s
    WAIT ok 67-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 68-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 69-plugin: plugin-container 10056: alive (state S, cpu ticks 88 to 174)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-changed sel:embed
    CHECK ok 72-plugins: plugin-containers: 10056:S (at most 1)
    CHECK FAIL 73-rss-within: the daemon's resident memory 216776 kB, 89920 kB over the mark (at most 30720)

### mochi / flash-fullscreen — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-instr-features.swf&vars=fs=1: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main
    WAIT ok 8-text ready = [ready features ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 9-text kid = [kid w=376]
    WAIT ok 11-text fs = [fs fullScreen]
    WAIT ok 14-text fs = [fs normal]
    WAIT ok 17-text fs = [fs fullScreen]
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 42 (14.0/s), reads 50, distinct 43, spacing median 58 p90 103 max 150 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 99 max 163 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 49, distinct 48, spacing median 62 p90 108 max 154 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 47 (15.7/s), changes 28 (9.3/s), reads 49, distinct 29, spacing median 56 p90 111 max 232 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 121 max 181 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (1151 1151 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26388: alive (state S, cpu ticks 456 to 476)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796513694873 1796513698147 1796513701374 1796513704625 1796513707574 1796513710894 1796513714401 1796513717628 1796513720902 1796513724176 | tap at 1796513694510 ms: the first sound 363 ms after it | tap at 1796513697780 ms: the first sound 367 ms after it | tap at 1796513701023 ms: the first sound 351 ms after it | tap at 1796513704288 ms: the first sound 337 ms after it | tap at 1796513707248 ms: the first sound 326 ms after it | tap at 1796513710556 ms: the first sound 338 ms after it | tap at 1796513714076 ms: the first sound 325 ms after it | tap at 1796513717315 ms: the first sound 313 ms after it | tap at 1796513720555 ms: the first sound 347 ms after it | tap at 1796513723839 ms: the first sound 337 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796513692770.1 ms by the reads' lowest (1796513693009.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 350 reads, 329 flips | 10 of 10 events paired: the sound 65.5 ms after its picture at the median, from -46.4 to 77.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796513695362.6, 5.4), (1796513699223.0, 8.7), (1796513748744.6, 14.4), (1796513748772.7, 19.3), (1796513748805.2, 28.6)] | without the sink's latency: from -46.4 to 77.0 | a tap's first changed picture 46.0 ms after it at the median, 170.3 at most | {"tap": 1796513694510.0, "picture_wait": 170.3, "sound_wait": 123.8, "offset": -46.4, "offset_mixed": -46.4} | {"tap": 1796513697780.0, "picture_wait": 64.1, "sound_wait": 136.2, "offset": 72.1, "offset_mixed": 72.1} | {"tap": 1796513701023.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -46.4 ms against its picture without the sink's latency (-46.4 with it), the median 65.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 77.0 ms after its picture, the median 65.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.0 ms after it at the median, 170.3 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 31090: alive (state S, cpu ticks 385 to 407)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796513817476 1796513820731 1796513823958 1796513827048 1796513830320 | tap at 1796513814086 ms: the first sound 3390 ms after it | tap at 1796513817313 ms: the first sound 163 ms after it | tap at 1796513820571 ms: the first sound 160 ms after it | tap at 1796513823809 ms: the first sound 149 ms after it | tap at 1796513826916 ms: the first sound 132 ms after it | tap at 1796513830158 ms: the first sound 162 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796513812603.0 ms by the reads' lowest (1796513812628.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 250 reads, 244 flips | 5 of 6 events paired: the sound 75.0 ms after its picture at the median, from 56.0 to 84.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796513819053.2, 3.2), (1796513846582.1, 7.7), (1796513847564.2, 15.2), (1796513847591.8, 19.6), (1796513847623.5, 23.4)] | without the sink's latency: from 56.0 to 84.7 | a tap's first changed picture 58.6 ms after it at the median, 420.1 at most | {"tap": 1796513814086.0, "picture_wait": 420.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796513817313.0, "picture_wait": 68.0, "sound_wait": 141.1, "offset": 73.1, "offset_mixed": 73.1} | {"tap": 1796513820571.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 56.0 ms against its picture without the sink's latency (56.0 with it), the median 75.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 84.7 ms after its picture, the median 75.0 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 58.6 ms after it at the median, 420.1 at most (at most 250)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 4 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 3063: alive (state S, cpu ticks 2478 to 2498)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796513909357 1796513911062 1796513912442 1796513915271 1796513916650 1796513918938 1796513920567 1796513923274 1796513924775 1796513927150 1796513928859 1796513931437 1796513932940 1796513935359
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796513908830.2 ms by the reads' lowest (1796513908844.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1044 reads, 1040 flips | 12 of 12 events paired: the sound 77.5 ms after its picture at the median, from 27.5 to 153.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796513911305.3, 5.4), (1796513922078.8, 10.3), (1796513924645.1, 5.8), (1796513928722.3, 8.9), (1796513936667.7, 16.4), (1796513936831.9, 21.7)] | without the sink's latency: from 27.5 to 153.3 | {"picture": 1796513912281.1, "sound": 1796513912434.4, "offset": 153.3, "offset_mixed": 153.3} | {"picture": 1796513915137.0, "sound": 1796513915263.6, "offset": 126.6, "offset_mixed": 126.6} | {"picture": 1796513916496.6, "sound": 1796513916641.2, "offset": 144.6, "offset_mixed": 144.6} | {"pictu
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 27.5 ms against its picture without the sink's latency (27.5 with it), the median 77.5 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 153.3 ms after its picture, the median 77.5 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 5 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 6958: alive (state S, cpu ticks 774 to 795)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796513996528 1796513997908 1796514000737 1796514002116 1796514004404 1796514006033 1796514008740 1796514010241 1796514012616 1796514014325 1796514016903 1796514018406 1796514020825
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796513995363.8 ms by the reads' lowest (1796513995363.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 673 reads, 670 flips | 13 of 13 events paired: the sound -1.0 ms after its picture at the median, from -3.5 to 36.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796513995426.1, 4.2), (1796514004486.0, 8.3), (1796514022877.8, 12.7), (1796514023336.6, 16.0), (1796514023386.9, 19.8)] | without the sink's latency: from -3.5 to 36.2 | {"picture": 1796513996496.6, "sound": 1796513996532.8, "offset": 36.2, "offset_mixed": 36.2} | {"picture": 1796513997885.6, "sound": 1796513997912.4, "offset": 26.8, "offset_mixed": 26.8} | {"picture": 1796514000743.8, "sound": 1796514000742.6, "offset": -1.2, "offset_mixed": -1.2} | {"picture": 1796514002126.6, "sound": 179
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -3.5 ms against its picture without the sink's latency (-3.5 with it), the median -1.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 36.2 ms after its picture, the median -1.0 (at most 125 late)

### mochi / flash-video-bbb-512kb — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +1 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 15-rect m
    WAIT ok 16-content m
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 780 rms 182 frames 45056 hz 2017 env 537,780,698,655,620,572, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 0,79-426,317: 6.0 s, flips 181 (30.2/s), changes 133 (22.2/s), reads 183, distinct 134, spacing median 30 p90 47 max 263 ms (wanted 15..40/s)
    CHECK ok 20-quiet: no line zzzz-nothing for 14 s
    CHECK ok 21-flash-rate: content 0,79-426,317: 6.0 s, flips 186 (31.0/s), changes 135 (22.5/s), reads 187, distinct 136, spacing median 30 p90 47 max 97 ms (wanted 15..40/s)
    CHECK ok 22-flash-drawn: drawn: region 0,79-426,317: colours 4096 hash 41ac64a3 rows 238 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 10794: alive (state R, cpu ticks 3502 to 3755)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 5 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=0.574 dropped=2 fps=0]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 870 rms 165 frames 45056 hz 109 env 54,165,395,870,735,644, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.209]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.209]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 6235 rms 1373 frames 45056 hz 483 env 3741,4567,4799,5724,6235,4695, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=13.113]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.168 dropped=34 fps=23.696682464454977]
    CHECK ok 34-number: vseekms = 942 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.168 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.187 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.439 dropped=71 fps=25.31645569620253 684 ms before]
    CHECK ok 38-number: vendtime = 86.439 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 14494: alive (state S, cpu ticks 2356 to 2371)

### mochi / flash-video-flowplayer — pass

    mochi card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,79-478,507: 3.0 s, flips 40 (13.3/s), changes 40 (13.3/s), reads 42, distinct 41, spacing median 67 p90 103 max 331 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,79-478,507: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 80 max 103 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,79-478,507: colours 3067 hash 7ab40ed6 rows 428 uniform 57 light 79-506 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    CHECK ok 24-plugin: plugin-container 20958: alive (state S, cpu ticks 928 to 941)

### mochi / flash-video-h264-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +8 s, 6 content frames at +8 
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=1.019 dropped=0 fps=48.38709677419355]
    CHECK ok 19-flash-rate: content 40,119-440,417: 6.0 s, flips 126 (21.0/s), changes 93 (15.5/s), reads 127, distinct 92, spacing median 31 p90 102 max 207 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b64acb79 rows 298 uniform 0 light none blue none
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3895,3897,3895,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 3ee7bed2 rows 298 uniform 0 light none blue 386-405
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.461 dropped=62 fps=49.01960784313726 638 ms before]
    CHECK ok 26-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 19.461 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 62 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash dbb3113b rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 24960: alive (state S, cpu ticks 1535 to 1554)

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +9 s, 10 content frames at +9
    WAIT ok 15-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=0.575 dropped=0 fps=71.42857142857143]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 124 (20.7/s), changes 89 (14.8/s), reads 126, distinct 90, spacing median 31 p90 115 max 226 ms (wanted 13.4..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 3879 hash b7be06d0 rows 298 uniform 0 light none blue 119-416
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3895,3897,3895,3895,3898,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 3338 hash 86b9e000 rows 298 uniform 0 light none blue 119-416
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.357 dropped=66 fps=64.37768240343348 786 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.357 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 66 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,119-440,417: colours 3686 hash 9b9f2ee5 rows 298 uniform 0 light none blue 119-416
    CHECK ok 29-plugin: plugin-container 28925: alive (state S, cpu ticks 1448 to 1465)

### mochi / flash-video-h264-480 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +9 s, 11 content frames at +9
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=2.483 dropped=13 fps=41.666666666666664]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 106 (17.7/s), changes 88 (14.7/s), reads 108, distinct 83, spacing median 41 p90 114 max 206 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 3372 hash 6db905c7 rows 298 uniform 0 light none blue 119-416
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3895,3895,3895,3895,3894,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 3480 hash a1f812e5 rows 298 uniform 0 light none blue 119-416
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.252 dropped=79 fps=40.87193460490463 910 ms before]
    CHECK ok 25-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.252 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 79 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,119-440,417: colours 3569 hash 35c5d77c rows 298 uniform 0 light none blue 119-416
    CHECK ok 29-plugin: plugin-container 561: alive (state S, cpu ticks 1532 to 1547)

### mochi / flash-video-h264-mp4 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +9 s, 13 content frames at +9
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=0.7 dropped=4 fps=0]
    CHECK ok 16-flash-rate: content 40,119-440,417: 3.0 s, flips 89 (29.7/s), changes 60 (20.0/s), reads 90, distinct 61, spacing median 21 p90 57 max 166 ms (wanted 8.7..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 21a8573f rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.167 dropped=19 fps=56.60377358490566 868 ms before]
    CHECK ok 20-number: vendtime = 9.167 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 19 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 48d56f1b rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 4843: alive (state S, cpu ticks 770 to 784)

### mochi / flash-video-mediaelement — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,79-640,437: 3.0 s, flips 112 (37.3/s), changes 84 (28.0/s), reads 113, distinct 85, spacing median 25 p90 42 max 75 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash dfc5e8b5 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash 561b5711 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 8517: alive (state S, cpu ticks 1084 to 1098)

### mochi / flash-video-real-camtasia — not run

    needs internet (run with --with internet)

### mochi / flash-video-real-getty — not run

    needs internet (run with --with internet)

### mochi / flash-video-real-jwplayer — not run

    needs internet (run with --with internet)

### mochi / flash-video-slow — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +2 s, load done at +9 s, 7
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 4004 hash 03060258 rows 298 uniform 0 light none blue 194-213
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.676]
    CHECK ok 19-plugin: plugin-container 12479: alive (state S, cpu ticks 270 to 292)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.676]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=19.984 after video t=19.54 dropped=3 fps=24.154589371980677 830 ms before]
    CHECK ok 24-number: vmaxgap = 17480 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.676 (wanted 3..16)
    CHECK ok 26-number: vendtime = 19.54 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 12479: alive (state S, cpu ticks 814 to 836)

### mochi / flash-video-spark-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +2 s, load done at +9 s, 9 content frames at +9
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=1.776 dropped=21 fps=28.268551236749115]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 136 (22.7/s), changes 135 (22.5/s), reads 137, distinct 136, spacing median 40 p90 68 max 179 ms (wanted 12.5..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 75d77c9c rows 298 uniform 0 light none blue none
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3896,3897,3894,3895,3895, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash c6e2f362 rows 298 uniform 0 light none blue 299-318
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.696 dropped=60 fps=25.396825396825395 422 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 19.696 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 60 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 17735: alive (state S, cpu ticks 619 to 640)

### mochi / flash-video-vp6-176 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +1 s, load done at +8 s, 12 content fr
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=1.04 dropped=3 fps=28.571428571428573]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,119-440,417: 10.0 s, flips 237 (23.7/s), changes 228 (22.8/s), reads 238, distinct 229, spacing median 40 p90 57 max 185 ms (wanted 8.7..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash ce6f89d5 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=18.703]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=64.444 dropped=17 fps=24.922118380062305]
    CHECK ok 22-number: vtime = 64.444 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.804 dropped=87 fps=24.316109422492403 622 ms before]
    CHECK ok 24-audio-watched: the audio watched: 96 readings over 103 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.804 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 21735: alive (state S, cpu ticks 2938 to 2960)

### mojo / flash-crash — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +11 s, 6 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 29774: alive (state S, cpu ticks 127 to 178)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 26-probe-has: the probe's answer holds [marked]
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 31-differs sel:embed
    WAIT ok 32-still sel:embed
    WAIT ok 33-content sel:embed
    WAIT ok 36-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 37-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 38-plugin: plugin-container 30708: alive (state S, cpu ticks 106 to 198)
    CHECK ok 39-audio: the movie's audio: open running audible
    WAIT ok 40-changed sel:embed
    CHECK ok 42-probe-has: the probe's answer holds [marked]
    CHECK ok 44-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 45-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 47-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 48-plugin: plugin-container 31332: alive (state S, cpu ticks 72 to 166)
    CHECK ok 49-audio: the movie's audio: open running audible
    CHECK ok 51-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 52-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    WAIT ok 54-line: [jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so
    CHECK ok 55-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 56-plugins: plugin-containers: none (at most 0)
    WAIT ok 57-content sel:embed
    WAIT ok 60-load
    WAIT ok 61-rect sel:embed
    CHECK ok 62-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 63-plugins: plugin-containers: none (at most 0)
    WAIT ok 64-content sel:embed
    CHECK ok 65-quiet: no line InstantiatePluginInstance for 46 s
    WAIT ok 67-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 68-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 69-plugin: plugin-container 995: alive (state S, cpu ticks 95 to 186)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-changed sel:embed
    CHECK ok 72-plugins: plugin-containers: 995:S (at most 1)
    CHECK ok 73-rss-within: the daemon's resident memory 145524 kB, 17944 kB from the mark (at most 30720)

### mojo / flash-fullscreen — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-instr-features.swf&vars=fs=1: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main
    WAIT ok 8-text ready = [ready features ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 9-text kid = [kid w=376]
    WAIT ok 11-text fs = [fs fullScreen]
    WAIT ok 14-text fs = [fs normal]
    WAIT ok 17-text fs = [fs fullScreen]
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-behind: the colour 00ff00 in 192 of 192 cells (wanted yes)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 49 (16.3/s), changes 45 (15.0/s), reads 50, distinct 46, spacing median 55 p90 126 max 159 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 103 max 150 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 54 p90 110 max 133 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 90
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 44 (14.7/s), changes 36 (12.0/s), reads 46, distinct 37, spacing median 63 p90 125 max 210 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 149 max 201 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (1174 1174 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 17643: alive (state S, cpu ticks 497 to 518)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796515541939 1796515545097 1796515548162 1796515551343 1796515554664 1796515557891 1796515561026 1796515564068 1796515567295 1796515570546 | tap at 1796515541490 ms: the first sound 449 ms after it | tap at 1796515544760 ms: the first sound 337 ms after it | tap at 1796515547778 ms: the first sound 384 ms after it | tap at 1796515551032 ms: the first sound 311 ms after it | tap at 1796515554321 ms: the first sound 343 ms after it | tap at 1796515557533 ms: the first sound 358 ms after it | tap at 1796515560729 ms: the first sound 297 ms after it | tap at 1796515563740 ms: the first sound 328 ms after it | tap at 1796515566979 ms: the first sound 316 ms after it | tap at 1796515570241 ms: the first sound 305 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796515540031.5 ms by the reads' lowest (1796515540278.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 356 reads, 339 flips | 10 of 10 events paired: the sound 53.1 ms after its picture at the median, from 9.4 to 96.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796515542785.7, 6.2), (1796515546487.8, 10.1), (1796515554048.7, 13.4), (1796515559927.5, 10.4), (1796515595845.6, 15.8), (1796515596035.1, 20.3), (1796515596066.0, 27.9)] | without the sink's latency: from 9.4 to 96.4 | a tap's first changed picture 46.0 ms after it at the median, 147.6 at most | {"tap": 1796515541490.0, "picture_wait": 147.6, "sound_wait": 202.8, "offset": 55.1, "offset_mixed": 55.1} | {"tap": 1796515544760.0, "picture_wait": 45.5, "sound_wait": 99.3, "offset": 53.8, "offset
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 9.4 ms against its picture without the sink's latency (9.4 with it), the median 53.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 96.4 ms after its picture, the median 53.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.0 ms after it at the median, 147.6 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 22245: alive (state S, cpu ticks 413 to 432)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796515659046 1796515662324 1796515665644 1796515668804 1796515672122 | tap at 1796515655619 ms: the first sound 3427 ms after it | tap at 1796515658871 ms: the first sound 175 ms after it | tap at 1796515662182 ms: the first sound 142 ms after it | tap at 1796515665466 ms: the first sound 178 ms after it | tap at 1796515668654 ms: the first sound 150 ms after it | tap at 1796515671958 ms: the first sound 164 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796515654021.7 ms by the reads' lowest (1796515654045.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 246 flips | 5 of 6 events paired: the sound 87.7 ms after its picture at the median, from -8.3 to 101.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796515657797.6, 3.0), (1796515688659.1, 8.7), (1796515688957.4, 11.7), (1796515689007.3, 16.3), (1796515689038.1, 20.5)] | without the sink's latency: from -8.3 to 101.1 | a tap's first changed picture 62.6 ms after it at the median, 140.7 at most | {"tap": 1796515655619.0, "picture_wait": 140.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796515658871.0, "picture_wait": 64.9, "sound_wait": 152.6, "offset": 87.7, "offset_mixed": 87.7} | {"tap": 1796515662182.0, "picture
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound -8.3 ms against its picture without the sink's latency (-8.3 with it), the median 87.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 101.1 ms after its picture, the median 87.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.6 ms after it at the median, 140.7 at most (at most 250)

### mojo / flash-sync-video-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 26529: alive (state S, cpu ticks 2487 to 2508)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796515748500 1796515750205 1796515751585 1796515754414 1796515755793 1796515758081 1796515759710 1796515762417 1796515763918 1796515766293 1796515768002 1796515770580 1796515772083 1796515774502
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796515747965.0 ms by the reads' lowest (1796515747974.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1098 reads, 1096 flips | 13 of 13 events paired: the sound 69.3 ms after its picture at the median, from 37.1 to 95.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796515748179.0, 3.7), (1796515749144.1, 7.1), (1796515750580.2, 11.6), (1796515760431.4, 15.7), (1796515760728.0, 10.6), (1796515763260.0, 14.9), (1796515769578.1, 10.6), (1796515773708.1, 14.1)] | without the sink's latency: from 37.1 to 95.2 | {"picture": 1796515750135.3, "sound": 1796515750204.6, "offset": 69.3, "offset_mixed": 69.3} | {"picture": 1796515751528.8, "sound": 1796515751586.7, "offset": 57.9, "offset_mixed": 57.9} | {"picture": 1796515754377.6, "sound": 1796515754414.7, "off
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 37.1 ms against its picture without the sink's latency (37.1 with it), the median 69.3 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 95.2 ms after its picture, the median 69.3 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 26 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 30353: alive (state S, cpu ticks 786 to 804)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796515836505 1796515839335 1796515840714 1796515843001 1796515844630 1796515847337 1796515848839 1796515851214 1796515852922 1796515855501 1796515857003 1796515859422
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796515835130.1 ms by the reads' lowest (1796515835157.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 658 reads, 653 flips | 12 of 12 events paired: the sound -3.2 ms after its picture at the median, from -19.6 to 46.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796515837629.7, 3.0), (1796515862770.7, 6.6), (1796515862959.7, 12.1), (1796515862992.0, 15.2), (1796515863152.0, 18.6)] | without the sink's latency: from -19.6 to 46.7 | {"picture": 1796515836433.3, "sound": 1796515836480.0, "offset": 46.7, "offset_mixed": 46.7} | {"picture": 1796515839312.3, "sound": 1796515839312.3, "offset": -0.0, "offset_mixed": -0.0} | {"picture": 1796515840697.9, "sound": 1796515840690.3, "offset": -7.6, "offset_mixed": -7.6} | {"picture": 1796515842997.4, "sound": 1
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -19.6 ms against its picture without the sink's latency (-19.6 with it), the median -3.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 46.7 ms after its picture, the median -3.2 (at most 125 late)

### mojo / flash-video-bbb-512kb — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 15-rect m
    WAIT ok 16-content m
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 780 rms 181 frames 45056 hz 2068 env 615,537,697,780,655,603, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 0,74-426,312: 6.0 s, flips 184 (30.7/s), changes 131 (21.8/s), reads 185, distinct 132, spacing median 29 p90 51 max 122 ms (wanted 15..40/s)
    CHECK ok 20-quiet: no line zzzz-nothing for 14 s
    CHECK ok 21-flash-rate: content 0,74-426,312: 6.0 s, flips 174 (29.0/s), changes 131 (21.8/s), reads 175, distinct 132, spacing median 30 p90 60 max 122 ms (wanted 15..40/s)
    CHECK ok 22-flash-drawn: drawn: region 0,74-426,312: colours 4096 hash a7e85d38 rows 238 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 1710: alive (state R, cpu ticks 3252 to 3517)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 10 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=0.835 dropped=1 fps=0]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2065 rms 387 frames 45056 hz 167 env 870,1292,1085,1400,2065,1466, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.916]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.916]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3977 rms 1054 frames 45056 hz 505 env 3977,3539,3465,3928,3519,3626, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=15.751]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.24 dropped=38 fps=24.84472049689441]
    CHECK ok 34-number: vseekms = 54 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.25 (wanted 37..46)
    CHECK ok 36-number: vtime = 43.18 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.099 dropped=91 fps=24.279210925644918 1010 ms before]
    CHECK ok 38-number: vendtime = 86.099 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 5497: alive (state S, cpu ticks 2446 to 2460)

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 67 p90 81 max 106 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,74-478,502: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 81 max 95 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,74-478,502: colours 2818 hash cc5ecb6e rows 428 uniform 96 light 74-501 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 24-plugin: plugin-container 12475: alive (state S, cpu ticks 914 to 931)

### mojo / flash-video-h264-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=0.679 dropped=0 fps=50.67567567567568]
    CHECK ok 19-flash-rate: content 40,114-440,412: 6.0 s, flips 112 (18.7/s), changes 89 (14.8/s), reads 114, distinct 87, spacing median 39 p90 109 max 229 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 26d4239e rows 298 uniform 0 light none blue none
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3896,3897,3895,3898,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash e07dc42a rows 298 uniform 0 light none blue 383-402 (TORN)
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.749 dropped=71 fps=47.46835443037975 466 ms before]
    CHECK ok 26-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 19.749 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 71 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 150f745c rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 16412: alive (state S, cpu ticks 1529 to 1549)

### mojo / flash-video-h264-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 10 content frames at +8 
    WAIT ok 15-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=1.942 dropped=2 fps=59.523809523809526]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 110 (18.3/s), changes 87 (14.5/s), reads 111, distinct 86, spacing median 37 p90 111 max 201 ms (wanted 13.4..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 3580 hash d1ab831d rows 298 uniform 0 light none blue 114-411
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3894,3895,3897,3895,3895, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 3726 hash c99622ac rows 298 uniform 0 light none blue 114-411
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.095 dropped=54 fps=51.19453924914676 1004 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.095 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 54 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,114-440,412: colours 3686 hash 9b9f2ee5 rows 298 uniform 0 light none blue 114-411
    CHECK ok 29-plugin: plugin-container 20443: alive (state S, cpu ticks 1445 to 1461)

### mojo / flash-video-h264-480 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +8 s, 7 content frames at +8 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=0.858 dropped=0 fps=46.43962848297214]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 85 (14.2/s), changes 71 (11.8/s), reads 86, distinct 70, spacing median 52 p90 144 max 191 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 3367 hash aa4a1a06 rows 298 uniform 0 light none blue 114-411
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3898 rms 2749 frames 45056 hz 440 env 3898,3896,3895,3895,3894,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 3424 hash 22509198 rows 298 uniform 0 light none blue 114-411
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.067 dropped=95 fps=39.8936170212766 998 ms before]
    CHECK ok 25-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.067 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 95 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,114-440,412: colours 3521 hash b775ab06 rows 298 uniform 0 light none blue 114-411
    CHECK ok 29-plugin: plugin-container 24616: alive (state S, cpu ticks 1502 to 1518)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +8 s, 6 content frames at +8 s
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=1 dropped=5 fps=0]
    CHECK ok 16-flash-rate: content 40,114-440,412: 3.0 s, flips 91 (30.3/s), changes 66 (22.0/s), reads 92, distinct 65, spacing median 23 p90 73 max 126 ms (wanted 8.7..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 616c56b6 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.8 dropped=28 fps=57.915057915057915 240 ms before]
    CHECK ok 20-number: vendtime = 9.8 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 28 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash e03af1b8 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 28607: alive (state S, cpu ticks 739 to 752)

### mojo / flash-video-mediaelement — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,74-640,432: 3.0 s, flips 113 (37.7/s), changes 92 (30.7/s), reads 114, distinct 93, spacing median 26 p90 36 max 74 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash dfc5e8b5 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 7872b2b7 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 32318: alive (state S, cpu ticks 1083 to 1099)

### mojo / flash-video-real-camtasia — not run

    needs internet (run with --with internet)

### mojo / flash-video-real-getty — not run

    needs internet (run with --with internet)

### mojo / flash-video-real-jwplayer — not run

    needs internet (run with --with internet)

### mojo / flash-video-slow — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +8 s, 6 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 189-208
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.676]
    CHECK ok 19-plugin: plugin-container 3810: alive (state S, cpu ticks 239 to 261)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.676]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.513 dropped=26 fps=14.732965009208103 832 ms before]
    CHECK ok 24-number: vmaxgap = 17302 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.676 (wanted 3..16)
    CHECK ok 26-number: vendtime = 19.513 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 3810: alive (state S, cpu ticks 766 to 784)

### mojo / flash-video-spark-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +1 s, load done at +9 s, 12 content frames at +9
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=1.881 dropped=2 fps=26.936026936026938]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 137 (22.8/s), changes 137 (22.8/s), reads 138, distinct 138, spacing median 40 p90 70 max 146 ms (wanted 12.5..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 28792f2d rows 298 uniform 0 light none blue none
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3894,3897,3896,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash f06382db rows 298 uniform 0 light none blue 226-243
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.409 dropped=49 fps=24.464831804281346 694 ms before]
    CHECK ok 24-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 19.409 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 49 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 9320: alive (state S, cpu ticks 610 to 627)

### mojo / flash-video-vp6-176 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +1 s, load done at +8 s, 7 content fram
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=2.429 dropped=31 fps=26.89075630252101]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,114-440,412: 10.0 s, flips 237 (23.7/s), changes 223 (22.3/s), reads 238, distinct 224, spacing median 40 p90 59 max 136 ms (wanted 8.7..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 62414d33 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=18.494]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=63.541 dropped=35 fps=24]
    CHECK ok 22-number: vtime = 64.574 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.804 dropped=123 fps=24.615384615384617 352 ms before]
    CHECK ok 24-audio-watched: the audio watched: 95 readings over 101 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.804 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 13558: alive (state S, cpu ticks 2960 to 2981)

