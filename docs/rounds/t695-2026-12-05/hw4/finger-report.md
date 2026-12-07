# Finger suite report — 2026-12-06T06:36:21

First run 2026-12-06T06:20:53; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 1001 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | fb-open-fail | **pass** | 6 ok, 0 failed | CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | fb-open-hang (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | fb-error (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | fb-no-picture (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | gb-pause (rerun) | **pass** | 10 ok, 0 failed | WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01ff | cavekit-youtube-acceleration.md R1 |
| enyo | gb-behind (rerun) | **fail** | 8 ok, 1 failed | CHECK FAIL 14-wait-log: no line hardware given back in the daemon log within the bound; frames: kept/enyo-gb-behind-14-wait-log_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | two-videos (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 13-text st = [A:playing B:playing] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-360-main (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | hw-720-high (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | hw-steps (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 24-text cap = [cap t=30.023 640x360 sum=87172181 grid=790b0439ac0553ff02ffff020000fda600fdac53fe01fffffe000059a60253ff02ffff020000fda600fdac53fe01fffffe000059a60153ff02ffff020100fda806f7a45ff501fffffe000059a60153ff02ffff020000fda600fdaf52f806fcf9fe000059a60153ff02ffff020000fda10bf3828aac03fa | cavekit-youtube-acceleration.md R1 |
| enyo | hw-mse-switch (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1 | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (586828/783046919) jihad (start) running, process 15747
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (586833/134782326) jihad-mochi (start) running, process 18960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (586837/525395659) jihad-mojo (start) running, process 20067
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

### enyo / fb-open-fail — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] fallback: the hardware decoder could not be opened (the open failed): software plays this video, 8 ms after the hardware was asked for
    WAIT ok 11-text info = [size=640x360 t=6.588 dur=30.02 rs=4 frames=198/109 first=798ms painted=66 decoded=116 stall=2 ok EV waiting@0.00+220 resize@0.00+594 loadedmetadata@0.00+594 canplay@0.00+740 playing@0.00+742]
    WAIT ok 12-text st = [playing]
    WAIT ok 13-text info = [size=640x360 t=7.325 dur=30.02 rs=4 frames=221/109 first=798ms painted=80 decoded=136 stall=2 ok EV waiting@0.00+220 resize@0.00+594 loadedmetadata@0.00+594 canplay@0.00+740 playing@0.00+742]
    CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s

### enyo / fb-open-hang — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +9 s, 21 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] fallback: the hardware decoder could not be opened (the open was not answered in time): software plays this video, 1500 ms after the hardware was asked for
    WAIT ok 11-text info = [size=640x360 t=6.957 dur=30.02 rs=4 frames=209/113 first=2416ms painted=70 decoded=136 stall=0 ok EV waiting@0.00+80 resize@0.00+536 loadedmetadata@0.00+536 canplay@0.00+2126 playing@0.00+2126]
    WAIT ok 12-text st = [playing]
    WAIT ok 13-text info = [size=640x360 t=7.975 dur=30.02 rs=4 frames=239/113 first=2416ms painted=92 decoded=162 stall=90 ok EV waiting@0.00+80 resize@0.00+536 loadedmetadata@0.00+536 canplay@0.00+2126 playing@0.00+2126]
    CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s

### enyo / fb-error — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 20 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] fallback: the hardware decoder was given up in mid-stream (the component reported error 0x80001009); the reader was told 1579 ms after that, 1631 ms after the hardware's last picture (or its open or flush); software goes on from the last picture returned
    WAIT ok 11-text info = [size=640x360 t=6.289 dur=30.02 rs=4 frames=189/120 first=1768ms painted=47 decoded=109 stall=54 ok EV waiting@0.00+84 resize@0.00+702 loadedmetadata@0.00+702 canplay@0.00+1546 playing@0.00+1546]
    WAIT ok 12-text st = [playing]
    WAIT ok 13-text info = [size=640x360 t=7.056 dur=30.02 rs=4 frames=212/123 first=1768ms painted=62 decoded=134 stall=60 ok EV waiting@0.00+84 resize@0.00+702 loadedmetadata@0.00+702 canplay@0.00+1546 playing@0.00+1546]
    CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s

### enyo / fb-no-picture — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] fallback: the hardware decoder was given up in mid-stream (170 samples in and no picture for 2004 ms); the reader was told 10 ms after that, 2056 ms after the hardware's last picture (or its open or flush); software goes on from the last picture returned
    WAIT ok 11-text info = [size=640x360 t=6.472 dur=30.02 rs=4 frames=194/107 first=1528ms painted=56 decoded=125 stall=2 ok EV waiting@0.00+194 resize@0.00+838 loadedmetadata@0.00+838 canplay@0.00+1404 playing@0.00+1406]
    WAIT ok 12-text st = [playing]
    WAIT ok 13-text info = [size=640x360 t=7.207 dur=30.02 rs=4 frames=217/107 first=1528ms painted=70 decoded=140 stall=94 ok EV waiting@0.00+194 resize@0.00+838 loadedmetadata@0.00+838 canplay@0.00+1404 playing@0.00+1406]
    CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s

### enyo / gb-pause — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +8 s, 33 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 518 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.384 dur=30.02 rs=4 frames=101/27 first=1626ms painted=52 decoded=105 stall=160 ok EV waiting@0.00+196 resize@0.00+1090 loadedmetadata@0.00+1090 canplay@0.00+1518 playing@0.00+1518]
    WAIT ok 13-text tm = [tm pause=4 ok]
    WAIT ok 14-log: [jihad-omx] give back: the video is paused
    WAIT ok 15-log: [jihad-omx] shutdown: closed and the hardware given back, 21 ms; 129 samples in, 123 pictures out
    WAIT ok 17-text tm = [tm play=1504 slow]
    WAIT ok 18-text info = [size=640x360 t=8.173 dur=30.02 rs=4 frames=244/27 first=1626ms painted=165 decoded=309 stall=1538 ok EV waiting@0.00+196 resize@0.00+1090 loadedmetadata@0.00+1090 canplay@0.00+1518 playing@0.00+1518 pause@3.90+5854 playing@3.90+10444]
    WAIT ok 19-text st = [playing]
    WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]

### enyo / gb-behind — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +4 s, load done at +10 s, 26 content frames at +10 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 433 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.399 dur=30.02 rs=4 frames=104/37 first=1626ms painted=53 decoded=107 stall=90 ok EV waiting@0.00+286 resize@0.00+786 loadedmetadata@0.00+790 canplay@0.00+1380 playing@0.00+1380]
    WAIT ok 13-log: [jihad-omx] give back: the video plays in a page that is not shown
    CHECK FAIL 14-wait-log: no line hardware given back in the daemon log within the bound
    WAIT ok 16-text st = [playing]
    WAIT ok 18-text cap = [cap t=15.871 640x360 sum=87362457 grid=790b0437ac0453ff02ffff020000fda600fda95cf501fffffe000059a60153ff02ffff020000fda600fda95bf601fffffe000059a60155fa07ffff020000fda600fda25df701fffffe000059a60153ff02ffff020000fda600fda956fa02fefefe000059a60153ff02ffff020000fda500fdac53fd20cefefe000066990e60f30fffff020000fd605adf547ddc0ed6fefe000e66990e60f30fdfff02025aba7f4ce18b74e501fffffd003593730b8fe602f1ff020]
    WAIT ok 20-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 22-text info = [size=640x360 t=17.742 dur=30.02 rs=4 frames=587/139 first=1626ms painted=120 decoded=651 stall=518 ok EV waiting@0.00+286 resize@0.00+786 loadedmetadata@0.00+790 canplay@0.00+1380 playing@0.00+1380 pause@14.97+20382 seeking@14.97+20410 canplay@14.97+20896 seeked@14.97+20896 playing@14.97+22042]

### enyo / two-videos — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo2.html: connected at +2 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-text st = [A:playing B:playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 434 ms in all
    WAIT ok 11-log: [jihad-omx] not taken: the hardware decoder is held, software plays this video
    WAIT ok 12-text info = [A size=640x360 t=4.33 frames=131/103 B size=640x360 t=2.56 frames=76/4 both moving]
    WAIT ok 13-text st = [A:playing B:playing]

### enyo / hw-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +9 s, 41 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 14-text st = [playing]
    WAIT ok 15-log: [jihad-omx] open: executing, 444 ms in all
    WAIT ok 17-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 19-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 21-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=261/26 first=1682ms painted=177 decoded=369 stall=318 ok EV seeked@3.30+6150 seeking@14.97+7184 canplay@14.97+7688 seeked@14.97+7688 seeking@25.00+8994 canplay@25.00+9502 seeked@25.00+9528 playing@25.00+10584 pause@30.02+15958 ended@30.02+15960]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### enyo / hw-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 14-text st = [playing]
    WAIT ok 15-log: [jihad-omx] open: executing, 503 ms in all
    WAIT ok 17-text cap = [cap t=3.300 1280x720 sum=355464580 grid=d4040256a90153ff02fdfb062900f9b605d8ba5bd117fee6fe000056a90545e82edfd62b0100fda704f9ab54fc0cffebd52c0547b81f53ff03ffff020001fda507faac53fe01fffffe010056a90153ff02ffff020000fda900fdac53fe01fffffe00005da2085af809ffff020000fda900fdac53fe01fffffe0000a45b4fa1b14fffff020000fd823fde817edf01fffffe0000a45b4fa1b14fffff020000fd833edf827ce001fffffe00005da2085af809ffff02]
    WAIT ok 19-text cap = [cap t=14.967 1280x720 sum=350774046 grid=d4050256a90153ff02ffff020000fda900fdbd4fe528fcd2fe000056a90153ff02ffff021501fcb903e1ab5be301fffffe000056a90144f417d8d42f1000fda504fcac53fe01ffffea150247b81b53fb1affff020000fda805fbac53fe01ffffef180156a90253ff02ffff020000fda900fdac53fe01fffffe000059a60556fc06ffff020000fd8140de817edf01fffffe000059a60556fc05ffff020000fd843cdf827ce001fffffe000056a90153ff02ffff0]
    WAIT ok 21-text cap = [cap t=25.000 1280x720 sum=350505662 grid=d4040256a90153ff02ffff020000fda900fdad53fd01fffffe000056a90153ff02ffff020000fda900fda857fc01fffffe000056a90153ff02ffff020000fda900fdac58f502fffefd070156a90153ff02ffff020000fda900fdab54fc01fffffc1e0058b80253ff03ffff020000fda900fdac53fe01fffffe000057a80246fe12d2f82c0005fd8141de817ede01fffffe000057a80254fe03ffff020203fd813ddf837ce001fffffe000056a90153ff02ffff0]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=271/201 first=2054ms painted=54 decoded=274 stall=134 ok EV seeked@3.30+6990 seeking@14.97+7992 canplay@14.97+8772 seeked@14.97+8778 seeking@25.00+9974 canplay@25.00+10676 seeked@25.00+10678 playing@25.00+11804 pause@30.02+17048 ended@30.02+17048]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### enyo / hw-steps — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 24 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 450 ms in all
    WAIT ok 13-text tm = [tm pause=10 ok]
    WAIT ok 15-text tm = [tm play=96 ok]
    WAIT ok 17-text tm = [tm seek=1048 slow]
    WAIT ok 19-text tm = [tm seek=720 ok]
    WAIT ok 21-text tm = [tm seek=1132 slow]
    WAIT ok 22-text st = [ended]
    WAIT ok 24-text cap = [cap t=30.023 640x360 sum=87172181 grid=790b0439ac0553ff02ffff020000fda600fdac53fe01fffffe000059a60253ff02ffff020000fda600fdac53fe01fffffe000059a60153ff02ffff020100fda806f7a45ff501fffffe000059a60153ff02ffff020000fda600fdaf52f806fcf9fe000059a60153ff02ffff020000fda10bf3828aac03fadefe00005ca30456fc05fff403551faa8e75a57c84d901fffffe000060980f7da755feb0250600f78831e58b74e501ffffa43b5a437b5056f907ffff020]

### enyo / hw-mse-switch — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4&v2=clip30h264-480-high-frag.mp4&at=10: connected at +2 s, load done at +7 s, 12 content frames at +7 s; t
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 432 ms in all
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 15-text cap = [cap t=14.967 854x480 sum=155936724 grid=a10a0353ac0153ff02ffff020202fba900fdbb51e93bfabcfe000053ac0153ff02ffff021203f9c105d5b05fc601fffffe000053ac0146f611c5bf452a02faa406fbaa56fe01fffff00e013ec1284bf136ffff020202fba707faaa56fe01ffffd6350253ac0253ff02ffff020202fba900fda956fd01fffffe00005ca30a5bf809ffff020302fb8140dd7f80e001fffffe00005ca30a5bf809ffff020202fb8836e3847be401fffffe000053ac0153ff02ffff02]
    WAIT ok 17-text cap = [cap t=8.500 640x360 sum=87407480 grid=790b0438ac0553ff02ffff020000fd9d09faa95cf501ffffed001b59a60153ff02ffff020000fda204fca75cf701ffffe9013f936c3f6ee406ffff020000fda600fdaa55fb01fffffe000059a50174cb04fcec02121be2a600fdb050fa01fffffe000059a60153ff02ffff02173fbf6b5abf916ef901fffffe0000609f185be819ffff020000fd833be0678fdd04b7fefc0005609f185be818ffff020000fd8931e58a75e601fffffe000059a60153ff02ffff0200]
    WAIT ok 19-text info = [size=854x480 t=11.105 dur=30.07 rs=4 frames=132/21 first=4016ms painted=88 decoded=224 stall=404 ok EV seeking@14.97+7636 canplay@14.97+8614 resize@14.97+8614 seeked@14.97+8616 seeking@8.50+9516 canplay@8.50+10260 resize@8.50+10262 seeked@8.50+10262 playing@8.50+11398 resize@10.80+13702]
    WAIT ok 21-text tm = [tm seek=822 ok]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1

