# Finger suite report — 2026-11-30T17:31:41

Shells: enyo, mochi, mojo. Scripts: 2. 681 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.2 ms after it at the median, 93.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.3 ms after it at the median, 104.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -68.3 ms against its picture without the sink's latency (-68.3 with it), the median 63.2 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.7 ms after it at the median, 263.5 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.5 ms after it at the median, 245.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.2 ms after it at the median, 140.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.8 ms after it at the median, 132.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (108343/324713832) jihad (start) running, process 4379
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (108347/780655757) jihad-mochi (start) running, process 14113
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (108352/589503014) jihad-mojo (start) running, process 23168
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

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 28633: alive (state S, cpu ticks 389 to 402)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796077945818 1796077950300 1796077954549 1796077959216 1796077963814 1796077967947 1796077972661 1796077976863 1796077981020 1796077985617 | tap at 1796077945466 ms: the first sound 352 ms after it | tap at 1796077949936 ms: the first sound 364 ms after it | tap at 1796077954188 ms: the first sound 361 ms after it | tap at 1796077958857 ms: the first sound 359 ms after it | tap at 1796077963504 ms: the first sound 310 ms after it | tap at 1796077967540 ms: the first sound 407 ms after it | tap at 1796077972293 ms: the first sound 368 ms after it | tap at 1796077976515 ms: the first sound 348 ms after it | tap at 1796077980697 ms: the first sound 323 ms after it | tap at 1796077985283 ms: the first sound 334 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796077943104.6 ms by the reads' lowest (1796077943343.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 374 reads, 342 flips | 10 of 10 events paired: the sound 80.3 ms after its picture at the median, from 13.9 to 115.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796077945857.1, 3.6), (1796077948415.1, 8.1), (1796077998646.7, 11.4), (1796077999137.4, 26.3)] | without the sink's latency: from 13.9 to 115.4 | a tap's first changed picture 46.2 ms after it at the median, 93.4 at most | {"tap": 1796077945466.0, "picture_wait": 93.4, "sound_wait": 113.8, "offset": 20.3, "offset_mixed": 20.3} | {"tap": 1796077949936.0, "picture_wait": 41.7, "sound_wait": 132.5, "offset": 90.8, "offset_mixed": 90.8} | {"tap": 1796077954188.0, "picture_wait": 42.7, "sound_wa
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 13.9 ms against its picture without the sink's latency (13.9 with it), the median 80.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 115.4 ms after its picture, the median 80.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.2 ms after it at the median, 93.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1332: alive (state S, cpu ticks 368 to 379)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796078077101 1796078081261 1796078085788 1796078090457 1796078094635 | tap at 1796078072512 ms: the first sound 4589 ms after it | tap at 1796078076947 ms: the first sound 154 ms after it | tap at 1796078081087 ms: the first sound 174 ms after it | tap at 1796078085649 ms: the first sound 139 ms after it | tap at 1796078090300 ms: the first sound 157 ms after it | tap at 1796078094462 ms: the first sound 173 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796078069954.7 ms by the reads' lowest (1796078069973.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 284 reads, 259 flips | 5 of 6 events paired: the sound 89.3 ms after its picture at the median, from 68.4 to 97.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078083057.4, 3.8), (1796078104781.8, 10.0), (1796078104938.9, 15.0), (1796078104965.7, 18.5), (1796078104998.7, 28.3)] | without the sink's latency: from 68.4 to 97.8 | a tap's first changed picture 59.3 ms after it at the median, 104.0 at most | {"tap": 1796078072512.0, "picture_wait": 104.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796078076947.0, "picture_wait": 67.4, "sound_wait": 135.8, "offset": 68.4, "offset_mixed": 68.4} | {"tap": 1796078081087.0, "picture_
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 68.4 ms against its picture without the sink's latency (68.4 with it), the median 89.3 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 97.8 ms after its picture, the median 89.3 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.3 ms after it at the median, 104.0 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 5782: alive (state S, cpu ticks 406 to 419)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796078172747 1796078177321 1796078181803 1796078186307 1796078190719 1796078194945 1796078199473 1796078204164 1796078208924 1796078213823 | tap at 1796078172317 ms: the first sound 430 ms after it | tap at 1796078176983 ms: the first sound 338 ms after it | tap at 1796078181413 ms: the first sound 390 ms after it | tap at 1796078185957 ms: the first sound 350 ms after it | tap at 1796078190373 ms: the first sound 346 ms after it | tap at 1796078194610 ms: the first sound 335 ms after it | tap at 1796078199121 ms: the first sound 352 ms after it | tap at 1796078203799 ms: the first sound 365 ms after it | tap at 1796078208564 ms: the first sound 360 ms after it | tap at 1796078213512 ms: the first sound 311 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796078169547.2 ms by the reads' lowest (1796078169782.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 354 reads, 324 flips | 10 of 10 events paired: the sound 63.2 ms after its picture at the median, from -68.3 to 109.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078169805.9, 79.0), (1796078170003.7, 19.1), (1796078170063.0, 15.8), (1796078174854.9, 3.8), (1796078224426.8, 7.5), (1796078225574.2, 20.4)] | without the sink's latency: from -68.3 to 109.2 | a tap's first changed picture 47.7 ms after it at the median, 263.5 at most | {"tap": 1796078172317.0, "picture_wait": 263.5, "sound_wait": 195.2, "offset": -68.3, "offset_mixed": -68.3} | {"tap": 1796078176983.0, "picture_wait": 62.6, "sound_wait": 105.4, "offset": 42.7, "offset_mixed": 42.7} | 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -68.3 ms against its picture without the sink's latency (-68.3 with it), the median 63.2 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 109.2 ms after its picture, the median 63.2 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.7 ms after it at the median, 263.5 at most (at most 250)

### mochi / flash-sync-app-piano — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 11175: alive (state S, cpu ticks 374 to 386)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796078295692 1796078300479 1796078305123 1796078309652 1796078314364 | tap at 1796078291028 ms: the first sound 4664 ms after it | tap at 1796078295540 ms: the first sound 152 ms after it | tap at 1796078300351 ms: the first sound 128 ms after it | tap at 1796078304953 ms: the first sound 170 ms after it | tap at 1796078309468 ms: the first sound 184 ms after it | tap at 1796078314188 ms: the first sound 176 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796078288358.3 ms by the reads' lowest (1796078288376.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 258 reads, 240 flips | 5 of 6 events paired: the sound 102.5 ms after its picture at the median, from 43.2 to 110.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078292588.2, 3.9), (1796078323019.2, 8.3), (1796078323341.3, 13.7), (1796078323368.1, 17.4), (1796078323398.9, 24.9)] | without the sink's latency: from 43.2 to 110.4 | a tap's first changed picture 63.5 ms after it at the median, 245.2 at most | {"tap": 1796078291028.0, "picture_wait": 245.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796078295540.0, "picture_wait": 74.9, "sound_wait": 135.7, "offset": 60.8, "offset_mixed": 60.8} | {"tap": 1796078300351.0, "pictur
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 43.2 ms against its picture without the sink's latency (43.2 with it), the median 102.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 110.4 ms after its picture, the median 102.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.5 ms after it at the median, 245.2 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 15509: alive (state S, cpu ticks 387 to 397)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796078391890 1796078396325 1796078400992 1796078405915 1796078410675 1796078415435 1796078419754 1796078424514 1796078429413 1796078434173 | tap at 1796078391448 ms: the first sound 442 ms after it | tap at 1796078395950 ms: the first sound 375 ms after it | tap at 1796078400672 ms: the first sound 320 ms after it | tap at 1796078405527 ms: the first sound 388 ms after it | tap at 1796078410339 ms: the first sound 336 ms after it | tap at 1796078415092 ms: the first sound 343 ms after it | tap at 1796078419408 ms: the first sound 346 ms after it | tap at 1796078424155 ms: the first sound 359 ms after it | tap at 1796078429043 ms: the first sound 370 ms after it | tap at 1796078433794 ms: the first sound 379 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796078388600.8 ms by the reads' lowest (1796078388832.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 336 flips | 10 of 10 events paired: the sound 77.3 ms after its picture at the median, from 30.6 to 111.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078388856.1, 78.2), (1796078389035.4, 19.7), (1796078389056.2, 15.1), (1796078398206.1, 3.1), (1796078444406.7, 6.6), (1796078444627.8, 20.4)] | without the sink's latency: from 30.6 to 111.2 | a tap's first changed picture 50.2 ms after it at the median, 140.2 at most | {"tap": 1796078391448.0, "picture_wait": 140.2, "sound_wait": 210.9, "offset": 70.7, "offset_mixed": 70.7} | {"tap": 1796078395950.0, "picture_wait": 41.7, "sound_wait": 146.2, "offset": 104.6, "offset_mixed": 104.6} | {"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 30.6 ms against its picture without the sink's latency (30.6 with it), the median 77.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 111.2 ms after its picture, the median 77.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.2 ms after it at the median, 140.2 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 20359: alive (state S, cpu ticks 376 to 389)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796078515255 1796078519926 1796078524779 1796078529610 1796078534043 | tap at 1796078510422 ms: the first sound 4833 ms after it | tap at 1796078515058 ms: the first sound 197 ms after it | tap at 1796078519759 ms: the first sound 167 ms after it | tap at 1796078524572 ms: the first sound 207 ms after it | tap at 1796078529431 ms: the first sound 179 ms after it | tap at 1796078533905 ms: the first sound 138 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796078507998.4 ms by the reads' lowest (1796078508019.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 260 reads, 241 flips | 5 of 6 events paired: the sound 98.2 ms after its picture at the median, from 61.7 to 124.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078513977.0, 3.3), (1796078542984.9, 17.2), (1796078543037.4, 23.2)] | without the sink's latency: from 61.7 to 124.2 | a tap's first changed picture 61.8 ms after it at the median, 132.4 at most | {"tap": 1796078510422.0, "picture_wait": 132.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796078515058.0, "picture_wait": 74.4, "sound_wait": 176.2, "offset": 101.8, "offset_mixed": 101.8} | {"tap": 1796078519759.0, "picture_wait": 56.6, "sound_wait": 148.3, "offset": 91
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 61.7 ms against its picture without the sink's latency (61.7 with it), the median 98.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 124.2 ms after its picture, the median 98.2 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.8 ms after it at the median, 132.4 at most (at most 250)

