# Finger suite report — 2026-12-01T18:59:53

Shells: enyo, mochi, mojo. Scripts: 4. 1066 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 11849: alive (state S, cpu ticks 286 to 314) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,287: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 86 max 151 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2056 frames 45056 hz 440 env 2950,2955,2943,2938,2951,2915, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 27015: alive (state S, cpu ticks 289 to 317) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 46, distinct 1, spacing median 62 p90 138 max 194 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2950,2955,2943,2938,2951,2926, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 9768: alive (state S, cpu ticks 293 to 321) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 89 max 174 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2938,2951,2957,2944,2952,2938, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (200416/159977032) jihad (start) running, process 21697
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (200421/563592587) jihad-mochi (start) running, process 4311
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (200426/287998364) jihad-mojo (start) running, process 19595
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

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 7 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 50 (16.7/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 44 p90 105 max 220 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 49 (24.5/s), changes 49 (24.5/s), reads 50, distinct 50, spacing median 39 p90 59 max 93 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 25]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 55 (18.3/s), changes 34 (11.3/s), reads 56, distinct 35, spacing median 51 p90 90 max 144 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 54, spacing median 53 p90 81 max 134 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 54 (18.0/s), changes 12 (4.0/s), reads 55, distinct 4, spacing median 55 p90 84 max 133 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 53 (17.7/s), changes 36 (12.0/s), reads 54, distinct 37, spacing median 55 p90 83 max 133 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 11849: alive (state S, cpu ticks 286 to 314)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +10 s, 20 content frames at +10 s; the GPU path, frames off
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 50 (16.7/s), changes 45 (15.0/s), reads 51, distinct 46, spacing median 49 p90 103 max 134 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 46, distinct 1, spacing median 67 p90 105 max 141 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 46 (15.3/s), reads 50, distinct 47, spacing median 67 p90 94 max 137 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 135
    CHECK ok 16-flash-rate: content 40,1-440,287: 3.0 s, flips 47 (15.7/s), changes 27 (9.0/s), reads 48, distinct 28, spacing median 68 p90 89 max 116 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,287: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 86 max 151 ms (wanted 0..4/s)

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31139,31133,31135,31134,31134,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2056 frames 45056 hz 440 env 2950,2955,2943,2938,2951,2915, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 9 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 39 p90 88 max 199 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 47 (23.5/s), changes 47 (23.5/s), reads 48, distinct 47, spacing median 39 p90 57 max 116 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 23]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 52 (17.3/s), changes 34 (11.3/s), reads 53, distinct 35, spacing median 53 p90 96 max 134 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 55 (18.3/s), changes 54 (18.0/s), reads 56, distinct 52, spacing median 53 p90 86 max 100 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 55 (18.3/s), changes 12 (4.0/s), reads 56, distinct 4, spacing median 53 p90 89 max 144 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 53 (17.7/s), changes 36 (12.0/s), reads 54, distinct 37, spacing median 55 p90 88 max 105 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 27015: alive (state S, cpu ticks 289 to 317)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 42 (14.0/s), reads 47, distinct 43, spacing median 62 p90 119 max 197 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 122 max 149 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 67 p90 97 max 106 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 48 (16.0/s), changes 26 (8.7/s), reads 49, distinct 27, spacing median 67 p90 95 max 111 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 46, distinct 1, spacing median 62 p90 138 max 194 ms (wanted 0..4/s)

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31139,31133,31135,31134,31134,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2950,2955,2943,2938,2951,2926, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 7 content frames at +8
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 41 p90 84 max 199 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 39 p90 76 max 128 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 24]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 53 (17.7/s), changes 36 (12.0/s), reads 54, distinct 37, spacing median 56 p90 85 max 107 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 57, distinct 52, spacing median 54 p90 77 max 132 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 55 (18.3/s), changes 12 (4.0/s), reads 56, distinct 4, spacing median 56 p90 88 max 95 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 36 (12.0/s), reads 55, distinct 37, spacing median 57 p90 82 max 142 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 9768: alive (state S, cpu ticks 293 to 321)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 38 (12.7/s), reads 43, distinct 39, spacing median 58 p90 127 max 185 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 98 max 195 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 49 (16.3/s), changes 45 (15.0/s), reads 50, distinct 46, spacing median 66 p90 97 max 142 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 90
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 48 (16.0/s), changes 40 (13.3/s), reads 49, distinct 41, spacing median 67 p90 96 max 113 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 89 max 174 ms (wanted 0..4/s)

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31128,31144,31139,31134,31135,31129, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2938,2951,2957,2944,2952,2938, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

