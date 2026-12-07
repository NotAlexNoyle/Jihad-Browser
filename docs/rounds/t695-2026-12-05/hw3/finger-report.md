# Finger suite report — 2026-12-06T06:08:20

First run 2026-12-06T05:30:12; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 2353 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-360-base | **fail** | 7 ok, 1 failed | CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound; frames: kept/enyo-hw-360-base-15-wait-line_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-360-base (rerun) | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=317/149 first=936ms painted=117 decoded=316 stall=142 ok EV seeked@3.30+7234 seeking@14.97+7784 canplay@14.97+8092 seeked@14.97+8092 seeking@25.00+8856 canplay@25.00+9198 seeked@25.00+9198 playing@25.00+9892 pause@30.02+15086 ended@ | cavekit-youtube-acceleration.md R1 |
| enyo | hw-360-main (rerun) | **fail** | 7 ok, 1 failed | CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound; frames: kept/enyo-hw-360-main-15-wait-line_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-360-main (rerun) | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=313/117 first=1108ms painted=151 decoded=354 stall=92 ok EV seeked@3.30+7712 seeking@14.97+8792 canplay@14.97+9200 seeked@14.97+9200 seeking@25.00+10492 canplay@25.00+10990 seeked@25.00+10992 playing@25.00+11678 pause@30.02+16964 en | cavekit-youtube-acceleration.md R1 |
| enyo | hw-480-high (rerun) | **fail** | 7 ok, 1 failed | CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound; frames: kept/enyo-hw-480-high-15-wait-line_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-480-high (rerun) | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=299/209 first=1338ms painted=65 decoded=253 stall=112 ok EV seeked@3.30+7826 seeking@14.97+8482 canplay@14.97+9310 seeked@14.97+9310 seeking@25.00+10108 canplay@25.00+11048 seeked@25.00+11054 playing@25.00+11856 pause@30.02+17114 en | cavekit-youtube-acceleration.md R1 |
| enyo | hw-720-high (rerun) | **fail** | 7 ok, 1 failed | CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound; frames: kept/enyo-hw-720-high-15-wait-line_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-720-high (rerun) | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=290/238 first=1630ms painted=35 decoded=226 stall=506 ok EV seeked@3.30+9714 seeking@14.97+10880 canplay@14.97+12770 seeked@14.97+12798 seeking@25.00+13674 canplay@25.00+15434 seeked@25.00+15434 playing@25.00+16242 pause@30.02+2193 | cavekit-youtube-acceleration.md R1 |
| enyo | hw-mse-360 (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 21-quiet: no line jihad-omx. not taken for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | sw-mse-360 (rerun) | **pass** | 6 ok, 0 failed | WAIT ok 19-text info = [size=640x360 t=30.067 dur=30.07 rs=4 frames=220/0 first=1348ms painted=177 decoded=345 stall=8 ok EV stalled@3.30+4380 seeking@14.97+5480 canplay@14.97+6098 seeked@14.97+6098 seeking@25.00+7096 canplay@25.00+7736 seeked@25.00+7736 playing@25.00+8804 pause@30.07+13780 ended@30 | cavekit-youtube-acceleration.md R1 |
| enyo | hw-mse-switch (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1 | cavekit-youtube-acceleration.md R1 |
| enyo | sw-mse-switch (rerun) | **fail** | 6 ok, 1 failed | CHECK FAIL 20-wait-text: tm never read ok within the bound; frames: kept/enyo-sw-mse-switch-20-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-360-main (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/40 first=1300ms painted=679 decoded=900 stall=74 ok EV waiting@0.00+166 resize@0.00+722 loadedmetadata@0.00+724 canplay@0.00+1268 playing@0.00+1268 pause@30.02+31556 ended@30.02+31556] | cavekit-youtube-acceleration.md R1 |
| enyo | sw-play-360-main (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/109 first=1100ms painted=604 decoded=815 stall=76 ok EV waiting@0.00+240 resize@0.00+892 loadedmetadata@0.00+892 canplay@0.00+1112 playing@0.00+1112 pause@30.02+31546 ended@30.02+31546] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-480-high (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/139 first=1824ms painted=561 decoded=822 stall=72 ok EV waiting@0.00+210 resize@0.00+866 loadedmetadata@0.00+866 canplay@0.00+1628 playing@0.00+1628 pause@30.02+31864 ended@30.02+31864] | cavekit-youtube-acceleration.md R1 |
| enyo | sw-play-480-high (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/632 first=1204ms painted=228 decoded=732 stall=104 ok EV waiting@0.00+112 resize@0.00+974 loadedmetadata@0.00+976 canplay@0.00+1030 playing@0.00+1030 pause@30.02+31618 ended@30.02+31620] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-720-high (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=902/633 first=1388ms painted=202 decoded=670 stall=112 ok EV waiting@0.00+114 resize@0.00+566 loadedmetadata@0.00+566 canplay@0.00+1206 playing@0.00+1206 pause@30.02+31998 ended@30.02+32000] | cavekit-youtube-acceleration.md R1 |
| enyo | sw-play-720-high (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 13-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=905/798 first=1460ms painted=67 decoded=319 stall=850 ok EV waiting@0.00+588 resize@0.00+1138 loadedmetadata@0.00+1138 canplay@0.00+1322 playing@0.00+1322 pause@30.02+32992 ended@30.02+32992] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-steps (rerun) | **fail** | 10 ok, 8 failed | CHECK FAIL 19-wait-text: info never read  t=5. within the bound / CHECK FAIL 22-wait-text: tm never read ok within the bound / CHECK FAIL 23-wait-text: info never read  t=21. within the bound / CHECK FAIL 25-wait-text: tm never read tm seek= within the bound / CHECK FAIL 26-wait-text: tm never read ; frames: kept/enyo-hw-steps-19-wait-text_.jpg, kept/enyo-hw-steps-22-wait-text_.jpg, kept/enyo-hw-steps-23-wait-text_.jpg, kept/enyo-hw-steps-25-wait-text_.jpg, kept/enyo-hw-steps-26-wait-text_.jpg, kept/enyo-hw-steps-27-wait-text_.jpg, kept/enyo-hw-steps-30-wait-text_.jpg, kept/enyo-hw-steps-33-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-steps (rerun) | **fail** | 10 ok, 7 failed | CHECK FAIL 21-wait-text: tm never read ok within the bound / CHECK FAIL 22-wait-text: info never read  t=21. within the bound / CHECK FAIL 25-wait-text: tm never read ok within the bound / CHECK FAIL 26-wait-text: info never read  t=6. within the bound / CHECK FAIL 28-wait-text: tm never read tm see; frames: kept/enyo-sw-steps-21-wait-text_.jpg, kept/enyo-sw-steps-22-wait-text_.jpg, kept/enyo-sw-steps-25-wait-text_.jpg, kept/enyo-sw-steps-26-wait-text_.jpg, kept/enyo-sw-steps-28-wait-text_.jpg, kept/enyo-sw-steps-29-wait-text_.jpg, kept/enyo-sw-steps-32-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-sync (rerun) | **fail** | 6 ok, 1 failed | CHECK FAIL 18-av-sync-early-max: the earliest sound -229.9 ms against its picture without the sink's latency (-229.9 with it), the median -111.3 (at most 100 early) | cavekit-youtube-acceleration.md R1 |
| enyo | sw-sync (rerun) | **fail** | 5 ok, 1 failed | CHECK FAIL 17-av-sync-early-max: the earliest sound -161.9 ms against its picture without the sink's latency (-161.9 with it), the median -109.3 (at most 100 early) | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (585159/464597762) jihad (start) running, process 24597
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (585164/72942057) jihad-mochi (start) running, process 8812
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (585168/761760130) jihad-mojo (start) running, process 12515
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

### enyo / hw-360-base — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-base.mp4: connected at +2 s, load done at +9 s, 38 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 14-text st = [playing]
    CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound
    WAIT ok 17-text cap = [cap t=3.300 640x360 sum=88471955 grid=780b0437ac0453ff02fbf60a4c01f5c20bb7c860a616fee9fe000059a50a36d454beaf520500fda308f5aa55fa30febcb353093ac43b53fd09ffff020001fd9e0ff7ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda501fdac53fd01fffffe0000a95651a3af51ffff020000fd823de0817ddf01fffffe0000a95651a3af51ffff020000fd8832e58b74e501fffffe0000629d0a5cf60bffff0200]
    WAIT ok 19-text cap = [cap t=14.967 640x360 sum=87322331 grid=780b0438ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60153ff02ffff022900fac607c6ac60c901fffffe000059a60139ea2db1aa5b2000fd9f07fbac53fe01ffffd62b023ac53550f630ffff020000fda40af9ac53fe01ffffdf2f0159a60153ff02ffff020000fda501fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fde01fffffe0000609f085af809ffff020000fd8832e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 21-text cap = [cap t=25.000 640x360 sum=87190639 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60153ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfc0f0559a60153ff02ffff020000fda600fda957fa01fffffb3b015dc50253ff05ffff020000fda500fdac53fd01fffffe00005ca30438fc21a5f1560009fd823ce0807fdd01fffffe00005ca30456fc05feff030308fd8132e58a75e201fffffe000059a60153ff02ffff020]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=501/24 first=2496ms painted=369 decoded=609 stall=140 ok EV seeked@3.30+15130 seeking@14.97+16278 canplay@14.97+16656 seeked@14.97+16656 seeking@25.00+17350 canplay@25.00+17732 seeked@25.00+17732 playing@25.00+18354 pause@30.02+23604 ended@30.02+23608]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### enyo / sw-360-base — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-base.mp4: connected at +2 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88471955 grid=780b0437ac0453ff02fbf60a4c01f5c20bb7c860a616fee9fe000059a50a36d454beaf520500fda308f5aa55fa30febcb353093ac43b53fd09ffff020001fd9e0ff7ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda501fdac53fd01fffffe0000a95651a3af51ffff020000fd823de0817ddf01fffffe0000a95651a3af51ffff020000fd8832e58b74e501fffffe0000629d0a5cf60bffff0200]
    WAIT ok 18-text cap = [cap t=14.967 640x360 sum=87322331 grid=780b0438ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60153ff02ffff022900fac607c6ac60c901fffffe000059a60139ea2db1aa5b2000fd9f07fbac53fe01ffffd62b023ac53550f630ffff020000fda40af9ac53fe01ffffdf2f0159a60153ff02ffff020000fda501fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fde01fffffe0000609f085af809ffff020000fd8832e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 20-text cap = [cap t=25.000 640x360 sum=87190639 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60153ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfc0f0559a60153ff02ffff020000fda600fda957fa01fffffb3b015dc50253ff05ffff020000fda500fdac53fd01fffffe00005ca30438fc21a5f1560009fd823ce0807fdd01fffffe00005ca30456fc05feff030308fd8132e58a75e201fffffe000059a60153ff02ffff020]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=317/149 first=936ms painted=117 decoded=316 stall=142 ok EV seeked@3.30+7234 seeking@14.97+7784 canplay@14.97+8092 seeked@14.97+8092 seeking@25.00+8856 canplay@25.00+9198 seeked@25.00+9198 playing@25.00+9892 pause@30.02+15086 ended@30.02+15088]

### enyo / hw-360-main — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +3 s, load done at +9 s, 32 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 14-text st = [playing]
    CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound
    WAIT ok 17-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 19-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 21-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=519/50 first=1520ms painted=322 decoded=627 stall=138 ok EV seeked@3.30+14640 seeking@14.97+15152 canplay@14.97+15580 seeked@14.97+15580 seeking@25.00+16858 canplay@25.00+17312 seeked@25.00+17312 playing@25.00+18312 pause@30.02+23562 ended@30.02+23562]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### enyo / sw-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 24 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 18-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 20-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=313/117 first=1108ms painted=151 decoded=354 stall=92 ok EV seeked@3.30+7712 seeking@14.97+8792 canplay@14.97+9200 seeked@14.97+9200 seeking@25.00+10492 canplay@25.00+10990 seeked@25.00+10992 playing@25.00+11678 pause@30.02+16964 ended@30.02+16968]

### enyo / hw-480-high — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +9 s, 24 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 14-text st = [playing]
    CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound
    WAIT ok 17-text cap = [cap t=3.300 854x480 sum=157948477 grid=a0090453ac0153ff02fcf9083d02f5bd08c7bf61ba19fee5fe000053ab073edd42cfc23f0502fba706f6a758fb1bffd6c241083dc12d53fe05ffff020304faa30cf9aa56fe01fffffc030053ac0153ff02ffff020202fba900fdaa56fe01fffffe00005ba40a5bf70affff020202fba900fda956fe01fffffe0000a45b52a2b150ffff020202fb8140de7e80e001fffffe0000a45b52a2b150ffff020202fb8836e3847ae501fffffe00005ba30a5bf70affff020]
    WAIT ok 19-text cap = [cap t=14.967 854x480 sum=155874676 grid=a10a0453ac0153ff02ffff020202fba900fdc350d83bfbbbfe000053ac0153ff02ffff022203f8c005d3a861d601fffffe000053ac013eee22c5bf451a02fba406fbaa56fe01ffffe020023dc12853f925ffff020202fba707faaa56fe01ffffe6240153ac0253ff02ffff020202fba900fda956fe01fffffe000059a60758fa07ffff020302fb8140de7f80e101fffffe000059a60758fa07ffff020202fb8836e2857ae401fffffe000053ac0153ff02ffff02]
    WAIT ok 21-text cap = [cap t=25.000 854x480 sum=155690909 grid=a10a0353ac0153ff02ffff020202fba900fdaa55fc01fffffe000053ac0153ff02ffff020202fba900fda35cfb01fffffe000053ac0153ff02ffff020202fba900fda95ef103fefdfd0b0353ac0153ff02ffff020202fba900fda758fb01fffffb2d0157c20254ff04ffff020202fba900fda956fd01fffffe000055a9043ffd1bbbf4420209fb8240de7d81e001fffffe000055a90455fd04ffff020508fa8437e2857be301fffffe000053ac0153ff02ffff02]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=497/159 first=1644ms painted=261 decoded=516 stall=60 ok EV seeked@3.30+14002 seeking@14.97+14744 canplay@14.97+15174 seeked@14.97+15174 seeking@25.00+15980 canplay@25.00+16424 seeked@25.00+16432 playing@25.00+17708 pause@30.02+22884 ended@30.02+22884]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### enyo / sw-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 854x480 sum=157948477 grid=a0090453ac0153ff02fcf9083d02f5bd08c7bf61ba19fee5fe000053ab073edd42cfc23f0502fba706f6a758fb1bffd6c241083dc12d53fe05ffff020304faa30cf9aa56fe01fffffc030053ac0153ff02ffff020202fba900fdaa56fe01fffffe00005ba40a5bf70affff020202fba900fda956fe01fffffe0000a45b52a2b150ffff020202fb8140de7e80e001fffffe0000a45b52a2b150ffff020202fb8836e3847ae501fffffe00005ba30a5bf70affff020]
    WAIT ok 18-text cap = [cap t=14.967 854x480 sum=155874676 grid=a10a0453ac0153ff02ffff020202fba900fdc350d83bfbbbfe000053ac0153ff02ffff022203f8c005d3a861d601fffffe000053ac013eee22c5bf451a02fba406fbaa56fe01ffffe020023dc12853f925ffff020202fba707faaa56fe01ffffe6240153ac0253ff02ffff020202fba900fda956fe01fffffe000059a60758fa07ffff020302fb8140de7f80e101fffffe000059a60758fa07ffff020202fb8836e2857ae401fffffe000053ac0153ff02ffff02]
    WAIT ok 20-text cap = [cap t=25.000 854x480 sum=155690909 grid=a10a0353ac0153ff02ffff020202fba900fdaa55fc01fffffe000053ac0153ff02ffff020202fba900fda35cfb01fffffe000053ac0153ff02ffff020202fba900fda95ef103fefdfd0b0353ac0153ff02ffff020202fba900fda758fb01fffffb2d0157c20254ff04ffff020202fba900fda956fd01fffffe000055a9043ffd1bbbf4420209fb8240de7d81e001fffffe000055a90455fd04ffff020508fa8437e2857be301fffffe000053ac0153ff02ffff02]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=299/209 first=1338ms painted=65 decoded=253 stall=112 ok EV seeked@3.30+7826 seeking@14.97+8482 canplay@14.97+9310 seeked@14.97+9310 seeking@25.00+10108 canplay@25.00+11048 seeked@25.00+11054 playing@25.00+11856 pause@30.02+17114 ended@30.02+17114]

### enyo / hw-720-high — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the expre
    WAIT ok 14-text st = [playing]
    CHECK FAIL 15-wait-line: no line jihad-omx. open: executing within the bound
    WAIT ok 17-text cap = [cap t=3.300 1280x720 sum=355464580 grid=d4040256a90153ff02fdfb062900f9b605d8ba5bd117fee6fe000056a90545e82edfd62b0100fda704f9ab54fc0cffebd52c0547b81f53ff03ffff020001fda507faac53fe01fffffe010056a90153ff02ffff020000fda900fdac53fe01fffffe00005da2085af809ffff020000fda900fdac53fe01fffffe0000a45b4fa1b14fffff020000fd823fde817edf01fffffe0000a45b4fa1b14fffff020000fd833edf827ce001fffffe00005da2085af809ffff02]
    WAIT ok 19-text cap = [cap t=14.967 1280x720 sum=350774046 grid=d4050256a90153ff02ffff020000fda900fdbd4fe528fcd2fe000056a90153ff02ffff021501fcb903e1ab5be301fffffe000056a90144f417d8d42f1000fda504fcac53fe01ffffea150247b81b53fb1affff020000fda805fbac53fe01ffffef180156a90253ff02ffff020000fda900fdac53fe01fffffe000059a60556fc06ffff020000fd8140de817edf01fffffe000059a60556fc05ffff020000fd843cdf827ce001fffffe000056a90153ff02ffff0]
    WAIT ok 21-text cap = [cap t=25.000 1280x720 sum=350505662 grid=d4040256a90153ff02ffff020000fda900fdad53fd01fffffe000056a90153ff02ffff020000fda900fda857fc01fffffe000056a90153ff02ffff020000fda900fdac58f502fffefd070156a90153ff02ffff020000fda900fdab54fc01fffffc1e0058b80253ff03ffff020000fda900fdac53fe01fffffe000057a80246fe12d2f82c0005fd8141de817ede01fffffe000057a80254fe03ffff020203fd813ddf837ce001fffffe000056a90153ff02ffff0]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=488/313 first=2106ms painted=136 decoded=493 stall=112 ok EV seeked@3.30+14500 seeking@14.97+15768 canplay@14.97+16716 seeked@14.97+16730 seeking@25.00+17534 canplay@25.00+18238 seeked@25.00+18250 playing@25.00+19388 pause@30.02+24648 ended@30.02+24648]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### enyo / sw-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 1280x720 sum=355464580 grid=d4040256a90153ff02fdfb062900f9b605d8ba5bd117fee6fe000056a90545e82edfd62b0100fda704f9ab54fc0cffebd52c0547b81f53ff03ffff020001fda507faac53fe01fffffe010056a90153ff02ffff020000fda900fdac53fe01fffffe00005da2085af809ffff020000fda900fdac53fe01fffffe0000a45b4fa1b14fffff020000fd823fde817edf01fffffe0000a45b4fa1b14fffff020000fd833edf827ce001fffffe00005da2085af809ffff02]
    WAIT ok 18-text cap = [cap t=14.967 1280x720 sum=350774046 grid=d4050256a90153ff02ffff020000fda900fdbd4fe528fcd2fe000056a90153ff02ffff021501fcb903e1ab5be301fffffe000056a90144f417d8d42f1000fda504fcac53fe01ffffea150247b81b53fb1affff020000fda805fbac53fe01ffffef180156a90253ff02ffff020000fda900fdac53fe01fffffe000059a60556fc06ffff020000fd8140de817edf01fffffe000059a60556fc05ffff020000fd843cdf827ce001fffffe000056a90153ff02ffff0]
    WAIT ok 20-text cap = [cap t=25.000 1280x720 sum=350505662 grid=d4040256a90153ff02ffff020000fda900fdad53fd01fffffe000056a90153ff02ffff020000fda900fda857fc01fffffe000056a90153ff02ffff020000fda900fdac58f502fffefd070156a90153ff02ffff020000fda900fdab54fc01fffffc1e0058b80253ff03ffff020000fda900fdac53fe01fffffe000057a80246fe12d2f82c0005fd8141de817ede01fffffe000057a80254fe03ffff020203fd813ddf837ce001fffffe000056a90153ff02ffff0]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=290/238 first=1630ms painted=35 decoded=226 stall=506 ok EV seeked@3.30+9714 seeking@14.97+10880 canplay@14.97+12770 seeked@14.97+12798 seeking@25.00+13674 canplay@25.00+15434 seeked@25.00+15434 playing@25.00+16242 pause@30.02+21938 ended@30.02+21938]

### enyo / hw-mse-360 — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4: connected at +2 s, load done at +7 s, 14 content frames at +7 s; the GPU path, frames off the main threa
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 539 ms in all
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 15-text cap = [cap t=14.967 640x360 sum=87364061 grid=780b0439ad0453ff02ffff020000fda600fdc34ce24ff9a7fe000059a60253ff02ffff021500fbc606c9b55eb502fffefe000059a60242f416b2ac5a3300fca007fbac53fe01ffffea14023bc43346ed47fefe030000fda20afaac53fe01ffffcb460158a70253ff02ffff020000fda600fdac53fd01fffffe0000639c0c5df50cffff020000fd833ae07f81dd01fffffe0000639b0c5df50cffff020000fd8831e48a74e501fffffe000059a60153ff02ffff020]
    WAIT ok 17-text cap = [cap t=25.000 640x360 sum=87196319 grid=790b0438ad0453ff02ffff020000fda600fdad52fa01fffffe000059a60253ff02ffff020000fda600fda55bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb1d0559a60153ff02ffff020000fda600fda956fa01fffffb2c0160c50252ff09ffff020000fda500fcac53fd01fffffe00005da1063cfa1ca5f256000efd823be0807fdd01fffffe00005da10657fa07ffff020303fd8231e58c73de01fffffe000059a60153ff02ffff020]
    WAIT ok 19-text st = [ended]
    WAIT ok 20-text info = [size=640x360 t=30.067 dur=30.07 rs=4 frames=169/0 first=2786ms painted=151 decoded=273 stall=0 ok EV stalled@3.30+4708 seeking@14.97+5176 canplay@14.97+5678 seeked@14.97+5678 seeking@25.00+7012 canplay@25.00+7474 seeked@25.00+7474 playing@25.00+8416 pause@30.07+13460 ended@30.07+13462]
    CHECK ok 21-quiet: no line jihad-omx. not taken for 2 s

### enyo / sw-mse-360 — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main threa
    WAIT ok 10-text st = [playing]
    WAIT ok 12-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 14-text cap = [cap t=14.967 640x360 sum=87364061 grid=780b0439ad0453ff02ffff020000fda600fdc34ce24ff9a7fe000059a60253ff02ffff021500fbc606c9b55eb502fffefe000059a60242f416b2ac5a3300fca007fbac53fe01ffffea14023bc43346ed47fefe030000fda20afaac53fe01ffffcb460158a70253ff02ffff020000fda600fdac53fd01fffffe0000639c0c5df50cffff020000fd833ae07f81dd01fffffe0000639b0c5df50cffff020000fd8831e48a74e501fffffe000059a60153ff02ffff020]
    WAIT ok 16-text cap = [cap t=25.000 640x360 sum=87196319 grid=790b0438ad0453ff02ffff020000fda600fdad52fa01fffffe000059a60253ff02ffff020000fda600fda55bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb1d0559a60153ff02ffff020000fda600fda956fa01fffffb2c0160c50252ff09ffff020000fda500fcac53fd01fffffe00005da1063cfa1ca5f256000efd823be0807fdd01fffffe00005da10657fa07ffff020303fd8231e58c73de01fffffe000059a60153ff02ffff020]
    WAIT ok 18-text st = [ended]
    WAIT ok 19-text info = [size=640x360 t=30.067 dur=30.07 rs=4 frames=220/0 first=1348ms painted=177 decoded=345 stall=8 ok EV stalled@3.30+4380 seeking@14.97+5480 canplay@14.97+6098 seeked@14.97+6098 seeking@25.00+7096 canplay@25.00+7736 seeked@25.00+7736 playing@25.00+8804 pause@30.07+13780 ended@30.07+13780]

### enyo / hw-mse-switch — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4&v2=clip30h264-480-high-frag.mp4&at=10: connected at +3 s, load done at +8 s, 10 content frames at +8 s; t
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 474 ms in all
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 15-text cap = [cap t=14.967 854x480 sum=155936724 grid=a10a0353ac0153ff02ffff020202fba900fdbb51e93bfabcfe000053ac0153ff02ffff021203f9c105d5b05fc601fffffe000053ac0146f611c5bf452a02faa406fbaa56fe01fffff00e013ec1284bf136ffff020202fba707faaa56fe01ffffd6350253ac0253ff02ffff020202fba900fda956fd01fffffe00005ca30a5bf809ffff020302fb8140dd7f80e001fffffe00005ca30a5bf809ffff020202fb8836e3847be401fffffe000053ac0153ff02ffff02]
    WAIT ok 17-text cap = [cap t=8.500 640x360 sum=87407480 grid=790b0438ac0553ff02ffff020000fd9d09faa95cf501ffffed001b59a60153ff02ffff020000fda204fca75cf701ffffe9013f936c3f6ee406ffff020000fda600fdaa55fb01fffffe000059a50174cb04fcec02121be2a600fdb050fa01fffffe000059a60153ff02ffff02173fbf6b5abf916ef901fffffe0000609f185be819ffff020000fd833be0678fdd04b7fefc0005609f185be818ffff020000fd8931e58a75e601fffffe000059a60153ff02ffff0200]
    WAIT ok 19-text info = [size=854x480 t=10.900 dur=30.07 rs=4 frames=100/22 first=4584ms painted=68 decoded=191 stall=456 ok EV seeking@14.97+7490 canplay@14.97+8400 resize@14.97+8400 seeked@14.97+8402 seeking@8.50+9540 canplay@8.50+10392 resize@8.50+10392 seeked@8.50+10392 playing@8.50+11442 resize@10.80+13766]
    WAIT ok 21-text tm = [tm seek=810 ok]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1

### enyo / sw-mse-switch — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4&v2=clip30h264-480-high-frag.mp4&at=10: connected at +2 s, load done at +7 s, 10 content frames at +7 s; t
    WAIT ok 10-text st = [playing]
    WAIT ok 12-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 14-text cap = [cap t=14.967 854x480 sum=155936724 grid=a10a0353ac0153ff02ffff020202fba900fdbb51e93bfabcfe000053ac0153ff02ffff021203f9c105d5b05fc601fffffe000053ac0146f611c5bf452a02faa406fbaa56fe01fffff00e013ec1284bf136ffff020202fba707faaa56fe01ffffd6350253ac0253ff02ffff020202fba900fda956fd01fffffe00005ca30a5bf809ffff020302fb8140dd7f80e001fffffe00005ca30a5bf809ffff020202fb8836e3847be401fffffe000053ac0153ff02ffff02]
    WAIT ok 16-text cap = [cap t=8.500 640x360 sum=87407480 grid=790b0438ac0553ff02ffff020000fd9d09faa95cf501ffffed001b59a60153ff02ffff020000fda204fca75cf701ffffe9013f936c3f6ee406ffff020000fda600fdaa55fb01fffffe000059a50174cb04fcec02121be2a600fdb050fa01fffffe000059a60153ff02ffff02173fbf6b5abf916ef901fffffe0000609f185be819ffff020000fd833be0678fdd04b7fefc0005609f185be818ffff020000fd8931e58a75e601fffffe000059a60153ff02ffff0200]
    WAIT ok 18-text info = [size=854x480 t=10.593 dur=30.07 rs=4 frames=93/0 first=3300ms painted=79 decoded=210 stall=72 ok EV stalled@14.97+6598 canplay@14.97+7138 resize@14.97+7138 seeked@14.97+7138 seeking@8.50+8098 canplay@8.50+8418 resize@8.50+8418 seeked@8.50+8420 playing@8.50+9582 resize@10.09+11180]
    CHECK FAIL 20-wait-text: tm never read ok within the bound
    WAIT ok 21-text st = [ended]

### enyo / hw-play-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +3 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 428 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/40 first=1300ms painted=679 decoded=900 stall=74 ok EV waiting@0.00+166 resize@0.00+722 loadedmetadata@0.00+724 canplay@0.00+1268 playing@0.00+1268 pause@30.02+31556 ended@30.02+31556]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/40 first=1300ms painted=679 decoded=900 stall=74 ok EV waiting@0.00+166 resize@0.00+722 loadedmetadata@0.00+724 canplay@0.00+1268 playing@0.00+1268 pause@30.02+31556 ended@30.02+31556]

### enyo / sw-play-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 10-text st = [playing]
    WAIT ok 11-text st = [ended]
    WAIT ok 12-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/109 first=1100ms painted=604 decoded=815 stall=76 ok EV waiting@0.00+240 resize@0.00+892 loadedmetadata@0.00+892 canplay@0.00+1112 playing@0.00+1112 pause@30.02+31546 ended@30.02+31546]
    WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/109 first=1100ms painted=604 decoded=815 stall=76 ok EV waiting@0.00+240 resize@0.00+892 loadedmetadata@0.00+892 canplay@0.00+1112 playing@0.00+1112 pause@30.02+31546 ended@30.02+31546]

### enyo / hw-play-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 449 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/139 first=1824ms painted=561 decoded=822 stall=72 ok EV waiting@0.00+210 resize@0.00+866 loadedmetadata@0.00+866 canplay@0.00+1628 playing@0.00+1628 pause@30.02+31864 ended@30.02+31864]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/139 first=1824ms painted=561 decoded=822 stall=72 ok EV waiting@0.00+210 resize@0.00+866 loadedmetadata@0.00+866 canplay@0.00+1628 playing@0.00+1628 pause@30.02+31864 ended@30.02+31864]

### enyo / sw-play-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-text st = [ended]
    WAIT ok 12-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/632 first=1204ms painted=228 decoded=732 stall=104 ok EV waiting@0.00+112 resize@0.00+974 loadedmetadata@0.00+976 canplay@0.00+1030 playing@0.00+1030 pause@30.02+31618 ended@30.02+31620]
    WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/632 first=1204ms painted=228 decoded=732 stall=104 ok EV waiting@0.00+112 resize@0.00+974 loadedmetadata@0.00+976 canplay@0.00+1030 playing@0.00+1030 pause@30.02+31618 ended@30.02+31620]

### enyo / hw-play-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 496 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=902/633 first=1388ms painted=202 decoded=670 stall=112 ok EV waiting@0.00+114 resize@0.00+566 loadedmetadata@0.00+566 canplay@0.00+1206 playing@0.00+1206 pause@30.02+31998 ended@30.02+32000]
    WAIT ok 14-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=902/633 first=1388ms painted=202 decoded=670 stall=112 ok EV waiting@0.00+114 resize@0.00+566 loadedmetadata@0.00+566 canplay@0.00+1206 playing@0.00+1206 pause@30.02+31998 ended@30.02+32000]

### enyo / sw-play-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 10-text st = [playing]
    WAIT ok 11-text st = [ended]
    WAIT ok 12-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=905/798 first=1460ms painted=67 decoded=319 stall=850 ok EV waiting@0.00+588 resize@0.00+1138 loadedmetadata@0.00+1138 canplay@0.00+1322 playing@0.00+1322 pause@30.02+32992 ended@30.02+32992]
    WAIT ok 13-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=905/798 first=1460ms painted=67 decoded=319 stall=850 ok EV waiting@0.00+588 resize@0.00+1138 loadedmetadata@0.00+1138 canplay@0.00+1322 playing@0.00+1322 pause@30.02+32992 ended@30.02+32992]

### enyo / hw-steps — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 23 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 521 ms in all
    WAIT ok 12-text info = [size=640x360 t=3.616 dur=30.02 rs=4 frames=109/40 first=1474ms painted=54 decoded=113 stall=20 ok EV waiting@0.00+194 resize@0.00+876 loadedmetadata@0.00+876 canplay@0.00+1390 playing@0.00+1390]
    WAIT ok 14-text tm = [tm pause=12 ok]
    WAIT ok 15-text tm = [tm pause=12 ok]
    WAIT ok 17-text tm = [tm play=352 ok]
    WAIT ok 18-text tm = [tm play=352 ok]
    CHECK FAIL 19-wait-text: info never read  t=5. within the bound
    WAIT ok 21-text tm = [tm seek=1128 slow]
    CHECK FAIL 22-wait-text: tm never read ok within the bound
    CHECK FAIL 23-wait-text: info never read  t=21. within the bound
    CHECK FAIL 25-wait-text: tm never read tm seek= within the bound
    CHECK FAIL 26-wait-text: tm never read ok within the bound
    CHECK FAIL 27-wait-text: info never read  t=6. within the bound
    WAIT ok 29-text tm = [tm seek=never slow]
    CHECK FAIL 30-wait-text: tm never read ok within the bound
    WAIT ok 31-text st = [ended]
    CHECK FAIL 33-wait-text: cap never read cap t=30.0 within the bound

### enyo / sw-steps — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 25 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-text info = [size=640x360 t=3.421 dur=30.02 rs=4 frames=121/80 first=1570ms painted=24 decoded=56 stall=44 ok EV waiting@0.00+420 resize@0.00+1208 loadedmetadata@0.00+1216 canplay@0.00+1280 playing@0.00+1298]
    WAIT ok 13-text tm = [tm pause=4 ok]
    WAIT ok 14-text tm = [tm pause=4 ok]
    WAIT ok 16-text tm = [tm play=420 ok]
    WAIT ok 17-text tm = [tm play=420 ok]
    WAIT ok 18-text info = [size=640x360 t=5.534 dur=30.02 rs=4 frames=166/89 first=1570ms painted=42 decoded=92 stall=44 ok EV waiting@0.00+420 resize@0.00+1208 loadedmetadata@0.00+1216 canplay@0.00+1280 playing@0.00+1298 pause@3.80+5092 playing@3.84+6244]
    WAIT ok 20-text tm = [tm seek=1194 slow]
    CHECK FAIL 21-wait-text: tm never read ok within the bound
    CHECK FAIL 22-wait-text: info never read  t=21. within the bound
    WAIT ok 24-text tm = [tm seek=never slow]
    CHECK FAIL 25-wait-text: tm never read ok within the bound
    CHECK FAIL 26-wait-text: info never read  t=6. within the bound
    CHECK FAIL 28-wait-text: tm never read tm seek= within the bound
    CHECK FAIL 29-wait-text: tm never read ok within the bound
    WAIT ok 30-text st = [ended]
    CHECK FAIL 32-wait-text: cap never read cap t=30.0 within the bound

### enyo / hw-sync — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thr
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=1588ms painted=1 decoded=4 stall=0 ok EV resize@0.00+936 loadedmetadata@0.00+936 canplay@0.00+1408]
    WAIT ok 11-log: [jihad-omx] open: executing, 417 ms in all
    WAIT ok 14-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796555220894 1796555222602 1796555223977 1796555226810 1796555228185 1796555230476 1796555232102 1796555234810 1796555236310 1796555238685 1796555240394 1796555242977 1796555244477 1796555246894
    CHECK ok 16-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796555218275.3 ms by the reads' lowest (1796555218593.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 668 reads, 641 flips | 13 of 13 events paired: the sound -111.3 ms after its picture at the median, from -229.9 to -70.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796555218616.6, 71.6), (1796555220613.8, 75.5), (1796555223004.0, 79.8), (1796555224804.6, 82.9), (1796555249841.4, 12.5), (1796555254200.9, 15.6), (1796555254318.0, 28.6)] | without the sink's latency: from -229.9 to -70.3 | {"picture": 1796555220881.4, "sound": 1796555220651.5, "offset": -229.9, "offset_mixed": -229.9} | {"picture": 1796555222582.6, "sound": 1796555222362.3, "offset": -220.3, "offset_mixed": -220.3} | {"picture": 1796555226685.0, "sound": 1796555226573.8, "offset": -11
    CHECK ok 17-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 18-av-sync-early-max: the earliest sound -229.9 ms against its picture without the sink's latency (-229.9 with it), the median -111.3 (at most 100 early)
    CHECK ok 19-av-sync-late-max: the latest sound -70.3 ms after its picture, the median -111.3 (at most 100 late)

### enyo / sw-sync — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thr
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=760ms painted=1 decoded=11 stall=0 ok EV resize@0.00+604 loadedmetadata@0.00+606 canplay@0.00+622]
    WAIT ok 13-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796555336138 1796555337846 1796555339221 1796555342055 1796555343430 1796555345721 1796555347346 1796555350055 1796555351555 1796555353930 1796555355638 1796555358221 1796555359721 1796555362138
    CHECK ok 15-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796555333632.4 ms by the reads' lowest (1796555333942.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 670 reads, 644 flips | 14 of 14 events paired: the sound -109.3 ms after its picture at the median, from -161.9 to -81.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796555333965.3, 69.4), (1796555335968.5, 72.4), (1796555336458.4, 76.0), (1796555339020.2, 79.6), (1796555365152.3, 10.4), (1796555369181.9, 13.6), (1796555369489.8, 16.9), (1796555369609.8, 20.5)] | without the sink's latency: from -161.9 to -81.7 | {"picture": 1796555336036.1, "sound": 1796555335898.0, "offset": -138.0, "offset_mixed": -138.0} | {"picture": 1796555337710.4, "sound": 1796555337614.9, "offset": -95.5, "offset_mixed": -95.5} | {"picture": 1796555339142.6, "sound": 1796555
    CHECK ok 16-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK FAIL 17-av-sync-early-max: the earliest sound -161.9 ms against its picture without the sink's latency (-161.9 with it), the median -109.3 (at most 100 early)
    CHECK ok 18-av-sync-late-max: the latest sound -81.7 ms after its picture, the median -109.3 (at most 100 late)

