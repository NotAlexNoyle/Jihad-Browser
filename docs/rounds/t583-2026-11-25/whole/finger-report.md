# Finger suite report — 2026-11-27T10:06:30

First run 2026-11-25T23:41:40; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo, mochi, mojo. Scripts: 10. 53938 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-achievement-unlocked | **fail** | 6 ok, 1 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input; frames: kept/enyo-flash-title-achievement-unlocked-first.jpg, kept/enyo-flash-title-achievement-unlocked-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-age-of-war | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-alien-hominid | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-bejeweled-2 | **limit** | 6 ok, 3 failed | limit: its menu buttons take no tap on webOS Flash: CLASSIC tapped once and twice, the menu stays, the same in the stock browser (2026-11-13, docs/rounds/t576-games-2026-11-13); frames: kept/enyo-flash-title-bejeweled-2-first.jpg, kept/enyo-flash-title-bejeweled-2-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-bloons-td-5 | **known** | 9 ok, 2 failed | the open defect T-576, T-576: CHECK FAIL rate: content 8.8/s; the bar 27.0 (nine tenths of the lower of 30 authored and  / CHECK FAIL spacing: shown frames' p90 139 ms (at most 67, twice the authored period); frames: kept/enyo-flash-title-bloons-td-5-first.jpg, kept/enyo-flash-title-bloons-td-5-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-bloxorz | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-bubble-tanks-2 | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-crimson-room | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-desktop-tower-defense (rerun) | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 70 ms (at most 62, twice the authored period, or wit; frames: kept/enyo-flash-title-desktop-tower-defense-first.jpg, kept/enyo-flash-title-desktop-tower-defense-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-duck-life-4 (rerun) | **limit** | 6 ok, 3 failed | limit: after its 'How fast is your computer?' screen the device's Flash 10.3 player computes for longer than a browser lets a plugin hold it: the stock browser's BrowserServer ran at ~90 % of a core for over; frames: kept/enyo-flash-title-duck-life-4-first.jpg, kept/enyo-flash-title-duck-life-4-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-effing-meteors (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/enyo-flash-title-effing-meteors-first.jpg, kept/enyo-flash-title-effing-meteors-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-fancy-pants-1 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-fantastic-contraption (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-fireboy-watergirl (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-flight-of-the-hamsters (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-gemcraft (rerun) | **fail** | 8 ok, 3 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL rate: content 21.4/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured) / CHECK FAIL spacing: shown frames' p90 72 ms (at most 67, twice the authored period); frames: kept/enyo-flash-title-gemcraft-first.jpg, kept/enyo-flash-title-gemcraft-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-happy-wheels-demo (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-helicopter (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-hobo-2 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-impossible-quiz (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-indestructo-copter (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-learn-to-fly-3 (rerun) | **limit** | 8 ok, 3 failed | limit: played, at 3 to 4 pictures a second where it is authored at 60 (SWF 28, written for Flash 21): the device's Flash 10.3 computes it no faster. In its minute on Enyo the player's main thread held 80 % o; frames: kept/enyo-flash-title-learn-to-fly-3-first.jpg, kept/enyo-flash-title-learn-to-fly-3-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-motherload (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-papas-burgeria (rerun) | **fail** | 6 ok, 5 failed | CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input / CHECK FAIL rate: content 2.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8) / CHECK FAIL spacing: shown frames' p90 179 ms (at most 67, twice the authored period, or within ; frames: kept/enyo-flash-title-papas-burgeria-first.jpg, kept/enyo-flash-title-papas-burgeria-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-paper-airplane (rerun) | **fail** | 8 ok, 3 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL spacing: shown frames' p90 160 ms (at most 65, twice the authored period, or within a tenth of the stock's 116) / CHECK FAIL baseline: content 7.8/s against the stored middle of 5 minutes, 10.2 (a fall; frames: kept/enyo-flash-title-paper-airplane-first.jpg, kept/enyo-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-plants-vs-zombies (rerun) | **limit** | 7 ok, 4 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 12); frames: kept/enyo-flash-title-plants-vs-zombies-first.jpg, kept/enyo-flash-title-plants-vs-zombies-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-qb-typing (rerun) | **limit** | 5 ok, 2 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 10); frames: kept/enyo-flash-title-qb-typing-first.jpg, kept/enyo-flash-title-qb-typing-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-qwop (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-raft-wars (rerun) | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 64 ms (at most 57, twice the authored period, or wit; frames: kept/enyo-flash-title-raft-wars-first.jpg, kept/enyo-flash-title-raft-wars-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-ragdoll-cannon-2 (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-red-ball-4-v3 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/enyo-flash-title-red-ball-4-v3-first.jpg, kept/enyo-flash-title-red-ball-4-v3-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-robot-unicorn-attack (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-run-3 (rerun) | **limit** | 5 ok, 2 failed | limit: never draws (black): SWF 17 (Flash 11.4) on the device's Flash 10.3, the same in the stock browser (2026-11-13); frames: kept/enyo-flash-title-run-3-first.jpg, kept/enyo-flash-title-run-3-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-samorost-intro (rerun) | **limit** | 7 ok, 4 failed | limit: the archive's item is the intro alone, 47 s (1177 frames at 25 fps); at its end it asks for its first scene, lyzar1.swf, which the item does not hold (flash-serve.py logs the miss), and the movie stay; frames: kept/enyo-flash-title-samorost-intro-first.jpg, kept/enyo-flash-title-samorost-intro-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-sas-zombie-assault (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-super-mario-flash (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-wonderputt (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-achievement-unlocked-hw (rerun) | **fail** | 10 ok, 1 failed | kernel keyboard: up; frames: kept/enyo-flash-title-achievement-unlocked-hw-first.jpg, kept/enyo-flash-title-achievement-unlocked-hw-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-alien-hominid-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-bloxorz-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-bubble-tanks-2-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-fancy-pants-1-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-fireboy-watergirl-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-happy-wheels-demo-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-hobo-2-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-motherload-hw (rerun) | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| enyo | flash-title-qb-typing-hw (rerun) | **limit** | 5 ok, 3 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 10); frames: kept/enyo-flash-title-qb-typing-hw-first.jpg, kept/enyo-flash-title-qb-typing-hw-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-qwop-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-red-ball-4-v3-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/enyo-flash-title-red-ball-4-v3-hw-first.jpg, kept/enyo-flash-title-red-ball-4-v3-hw-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-robot-unicorn-attack-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-run-3-hw (rerun) | **limit** | 5 ok, 3 failed | limit: never draws (black): SWF 17 (Flash 11.4) on the device's Flash 10.3, the same in the stock browser (2026-11-13); frames: kept/enyo-flash-title-run-3-hw-first.jpg, kept/enyo-flash-title-run-3-hw-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-sas-zombie-assault-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-super-mario-flash-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-app-calculator (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 33-region-equal: region 165,181-397,237: colours 131 hash 175995c6 rows 56 uniform 0 light none blue 183-236 = the sample's hash; frames: kept/enyo-flash-app-calculator-keyed-15_.jpg, kept/enyo-flash-app-calculator-sum_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-chart (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 18-text last = [click 4 May series 0]; frames: kept/enyo-flash-app-chart-chart_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-clock (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 16-region-changed: region 0,83-300,381: colours 1340 hash 54d2fe56 rows 298 uniform 41 light 215-216 blue 101-364 against the sample's hash 719cbb45 | cavekit-flash.md R7 |
| enyo | flash-app-drums (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,338-222,449: colours 70 hash c94d1e19 rows 111 uniform 37 light 375-448 blue none; frames: kept/enyo-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-form (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8097/title/website-viewer; frames: kept/enyo-flash-app-form-asked_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-mp3 (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| enyo | flash-app-music-10min (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3894,3895,3895,3895,3894,3894, the speaker amp on, the media volume 23 | cavekit-flash.md R9 |
| enyo | flash-app-paint (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 22-region-equal: region 95,287-200,320: colours 5 hash ab012dda rows 33 uniform 21 light 287-319 blue none = the sample's hash; frames: kept/enyo-flash-app-paint-poster_.jpg, kept/enyo-flash-app-paint-painted_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-phonemic (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 26-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| enyo | flash-app-piano (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 19-sound: sound at the output sink: peak 12626 rms 1746 frames 45056 hz 493 env 0,0,12626,9159,3671,1911, the speaker amp on, the media volume 23; frames: kept/enyo-flash-app-piano-key_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-postcards (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 26-flash-drawn: drawn: region 269,370-499,543: colours 269 hash 2775de5c rows 173 uniform 68 light 413-519 blue 473-518; frames: kept/enyo-flash-app-postcards-forward_.jpg | cavekit-flash.md R7 |
| enyo | flash-video-bbb-512kb (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 23-plugin: plugin-container 22046: alive (state R, cpu ticks 3371 to 3535) | cavekit-flash.md R8 |
| enyo | flash-video-cartoon-badger-2 (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 27797: alive (state S, cpu ticks 3076 to 3300) | cavekit-flash.md R8 |
| enyo | flash-video-cartoon-end-of-the-world (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 31459: alive (state S, cpu ticks 1059 to 1142) | cavekit-flash.md R8 |
| enyo | flash-video-cartoon-salad-fingers (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 3565: alive (state S, cpu ticks 764 to 832) | cavekit-flash.md R8 |
| enyo | flash-video-controls (rerun) | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 7983: alive (state S, cpu ticks 2598 to 2609) | cavekit-flash.md R8 |
| enyo | flash-video-flowplayer (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 13299: alive (state S, cpu ticks 836 to 848) | cavekit-flash.md R8 |
| enyo | flash-video-h264-240 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 16954: alive (state S, cpu ticks 1423 to 1434) | cavekit-flash.md R8 |
| enyo | flash-video-h264-360 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 20582: alive (state S, cpu ticks 1429 to 1440) | cavekit-flash.md R8 |
| enyo | flash-video-h264-480 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 24268: alive (state S, cpu ticks 1470 to 1481) | cavekit-flash.md R8 |
| enyo | flash-video-h264-mp4 (rerun) | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 27902: alive (state S, cpu ticks 766 to 774) | cavekit-flash.md R8 |
| enyo | flash-video-mediaelement (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 31236: alive (state S, cpu ticks 1145 to 1153) | cavekit-flash.md R8 |
| enyo | flash-video-real-camtasia (rerun) | **pass** | 10 ok, 0 failed | CHECK ok 25-plugin: plugin-container 2730: alive (state R, cpu ticks 1158 to 1446) | cavekit-flash.md R8 |
| enyo | flash-video-real-getty (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 6493: alive (state S, cpu ticks 1149 to 1272) | cavekit-flash.md R8 |
| enyo | flash-video-real-jwplayer (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 12290: alive (state S, cpu ticks 433 to 448) | cavekit-flash.md R8 |
| enyo | flash-video-slow (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 16141: alive (state S, cpu ticks 728 to 739) | cavekit-flash.md R8 |
| enyo | flash-video-spark-240 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 20185: alive (state S, cpu ticks 585 to 596) | cavekit-flash.md R8 |
| enyo | flash-video-spark-360 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 24114: alive (state S, cpu ticks 698 to 709) | cavekit-flash.md R8 |
| enyo | flash-video-spark-480 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 28133: alive (state S, cpu ticks 848 to 858) | cavekit-flash.md R8 |
| enyo | flash-video-spark-sheep (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 26-plugin: plugin-container 32036: alive (state S, cpu ticks 317 to 327) | cavekit-flash.md R8 |
| enyo | flash-video-spark-small (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 3246: alive (state S, cpu ticks 464 to 475) | cavekit-flash.md R8 |
| enyo | flash-video-vp6-176 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 7607: alive (state S, cpu ticks 2802 to 2812) | cavekit-flash.md R8 |
| enyo | flash-video-vp6-272 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 14379: alive (state S, cpu ticks 2484 to 2494) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 28-plugin: plugin-container 19595: alive (state S, cpu ticks 560 to 570) | cavekit-flash.md R8 |
| mochi | flash-title-achievement-unlocked (rerun) | **fail** | 6 ok, 1 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input; frames: kept/mochi-flash-title-achievement-unlocked-first.jpg, kept/mochi-flash-title-achievement-unlocked-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-age-of-war (rerun) | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 87 ms (at most 50, twice the authored period, or wit; frames: kept/mochi-flash-title-age-of-war-first.jpg, kept/mochi-flash-title-age-of-war-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-alien-hominid (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-bejeweled-2 (rerun) | **limit** | 6 ok, 3 failed | limit: its menu buttons take no tap on webOS Flash: CLASSIC tapped once and twice, the menu stays, the same in the stock browser (2026-11-13, docs/rounds/t576-games-2026-11-13); frames: kept/mochi-flash-title-bejeweled-2-first.jpg, kept/mochi-flash-title-bejeweled-2-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-bloons-td-5 (rerun) | **known** | 9 ok, 2 failed | the open defect T-576, T-576: CHECK FAIL rate: content 8.4/s; the bar 27.0 (nine tenths of the lower of 30 authored and  / CHECK FAIL spacing: shown frames' p90 140 ms (at most 67, twice the authored period); frames: kept/mochi-flash-title-bloons-td-5-first.jpg, kept/mochi-flash-title-bloons-td-5-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-bloxorz (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-bubble-tanks-2 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-crimson-room (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-desktop-tower-defense (rerun) | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 64 ms (at most 62, twice the authored period, or wit; frames: kept/mochi-flash-title-desktop-tower-defense-first.jpg, kept/mochi-flash-title-desktop-tower-defense-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-duck-life-4 (rerun) | **limit** | 6 ok, 3 failed | limit: after its 'How fast is your computer?' screen the device's Flash 10.3 player computes for longer than a browser lets a plugin hold it: the stock browser's BrowserServer ran at ~90 % of a core for over; frames: kept/mochi-flash-title-duck-life-4-first.jpg, kept/mochi-flash-title-duck-life-4-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-effing-meteors (rerun) | **fail** | 10 ok, 1 failed | CHECK FAIL baseline: content 12.4/s against the stored middle of 3 minutes, 13.8 (a fall of more than a tenth fails); frames: kept/mochi-flash-title-effing-meteors-first.jpg, kept/mochi-flash-title-effing-meteors-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-fancy-pants-1 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-fantastic-contraption (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-fireboy-watergirl (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-flight-of-the-hamsters (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-gemcraft (rerun) | **fail** | 8 ok, 3 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL rate: content 20.2/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured) / CHECK FAIL spacing: shown frames' p90 69 ms (at most 67, twice the authored period); frames: kept/mochi-flash-title-gemcraft-first.jpg, kept/mochi-flash-title-gemcraft-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-happy-wheels-demo (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-helicopter (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-hobo-2 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-impossible-quiz (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-indestructo-copter (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-learn-to-fly-3 (rerun) | **limit** | 9 ok, 2 failed | limit: played, at 3 to 4 pictures a second where it is authored at 60 (SWF 28, written for Flash 21): the device's Flash 10.3 computes it no faster. In its minute on Enyo the player's main thread held 80 % o; frames: kept/mochi-flash-title-learn-to-fly-3-first.jpg, kept/mochi-flash-title-learn-to-fly-3-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-motherload (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-papas-burgeria (rerun) | **fail** | 6 ok, 5 failed | CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input / CHECK FAIL rate: content 2.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8) / CHECK FAIL spacing: shown frames' p90 177 ms (at most 67, twice the authored period, or within ; frames: kept/mochi-flash-title-papas-burgeria-first.jpg, kept/mochi-flash-title-papas-burgeria-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-paper-airplane (rerun) | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL spacing: shown frames' p90 176 ms (at most 65, twice the authored period, or within a tenth of the stock's 116); frames: kept/mochi-flash-title-paper-airplane-first.jpg, kept/mochi-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-plants-vs-zombies (rerun) | **limit** | 7 ok, 4 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 12); frames: kept/mochi-flash-title-plants-vs-zombies-first.jpg, kept/mochi-flash-title-plants-vs-zombies-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-qb-typing (rerun) | **limit** | 5 ok, 2 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 10); frames: kept/mochi-flash-title-qb-typing-first.jpg, kept/mochi-flash-title-qb-typing-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-qwop (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-raft-wars (rerun) | **fail** | 8 ok, 3 failed | CHECK FAIL rate: content 13.2/s; the bar 14.8 (nine tenths of the lower of 35 authored and the stock's 16.4) / CHECK FAIL spacing: shown frames' p90 70 ms (at most 57, twice the authored period, or within a tenth of the stock's 58) / CHECK FAIL baseline: content 13.2/s against the stored middle of 3; frames: kept/mochi-flash-title-raft-wars-first.jpg, kept/mochi-flash-title-raft-wars-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-ragdoll-cannon-2 (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-red-ball-4-v3 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/mochi-flash-title-red-ball-4-v3-first.jpg, kept/mochi-flash-title-red-ball-4-v3-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-robot-unicorn-attack (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-run-3 (rerun) | **limit** | 5 ok, 2 failed | limit: never draws (black): SWF 17 (Flash 11.4) on the device's Flash 10.3, the same in the stock browser (2026-11-13); frames: kept/mochi-flash-title-run-3-first.jpg, kept/mochi-flash-title-run-3-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-samorost-intro (rerun) | **limit** | 8 ok, 3 failed | limit: the archive's item is the intro alone, 47 s (1177 frames at 25 fps); at its end it asks for its first scene, lyzar1.swf, which the item does not hold (flash-serve.py logs the miss), and the movie stay; frames: kept/mochi-flash-title-samorost-intro-first.jpg, kept/mochi-flash-title-samorost-intro-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-sas-zombie-assault (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-super-mario-flash (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-wonderputt (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-achievement-unlocked-hw (rerun) | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| mochi | flash-title-alien-hominid-hw (rerun) | **fail** | 10 ok, 1 failed | CHECK FAIL spacing: shown frames' p90 85 ms (at most 83, twice the authored period, or within a tenth of the software path's 77); frames: kept/mochi-flash-title-alien-hominid-hw-first.jpg, kept/mochi-flash-title-alien-hominid-hw-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-bloxorz-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-bubble-tanks-2-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-fancy-pants-1-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-fireboy-watergirl-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-happy-wheels-demo-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-hobo-2-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-motherload-hw (rerun) | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| mochi | flash-title-qb-typing-hw (rerun) | **limit** | 5 ok, 3 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 10); frames: kept/mochi-flash-title-qb-typing-hw-first.jpg, kept/mochi-flash-title-qb-typing-hw-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-qwop-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-red-ball-4-v3-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/mochi-flash-title-red-ball-4-v3-hw-first.jpg, kept/mochi-flash-title-red-ball-4-v3-hw-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-robot-unicorn-attack-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-run-3-hw (rerun) | **limit** | 5 ok, 3 failed | limit: never draws (black): SWF 17 (Flash 11.4) on the device's Flash 10.3, the same in the stock browser (2026-11-13); frames: kept/mochi-flash-title-run-3-hw-first.jpg, kept/mochi-flash-title-run-3-hw-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-sas-zombie-assault-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-super-mario-flash-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-app-calculator (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 33-region-equal: region 165,177-397,233: colours 128 hash 6a298bcf rows 56 uniform 0 light none blue 179-232 = the sample's hash; frames: kept/mochi-flash-app-calculator-keyed-15_.jpg, kept/mochi-flash-app-calculator-sum_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-chart (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 18-text last = [click 4 May series 0]; frames: kept/mochi-flash-app-chart-chart_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-clock (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 16-region-changed: region 0,79-300,377: colours 1348 hash 5a2db956 rows 298 uniform 28 light 211-212 blue 97-360 against the sample's hash fb04daa8 | cavekit-flash.md R7 |
| mochi | flash-app-drums (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,334-222,445: colours 104 hash 8b560440 rows 111 uniform 37 light 371-444 blue none; frames: kept/mochi-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-form (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8097/title/website-viewer; frames: kept/mochi-flash-app-form-asked_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-mp3 (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mochi | flash-app-music-10min (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3895,3895,3895,3895,3894,3893, the speaker amp on, the media volume 23 | cavekit-flash.md R9 |
| mochi | flash-app-paint (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 22-region-equal: region 95,283-200,316: colours 11 hash c0bb1138 rows 33 uniform 21 light 283-315 blue none = the sample's hash; frames: kept/mochi-flash-app-paint-poster_.jpg, kept/mochi-flash-app-paint-painted_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-phonemic (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 26-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mochi | flash-app-piano (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 19-sound: sound at the output sink: peak 12626 rms 1738 frames 45056 hz 498 env 0,0,12626,10337,4579,2168, the speaker amp on, the media volume 23; frames: kept/mochi-flash-app-piano-key_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-postcards (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 26-flash-drawn: drawn: region 269,366-499,539: colours 375 hash d5f4b703 rows 173 uniform 65 light 409-515 blue 469-514; frames: kept/mochi-flash-app-postcards-forward_.jpg | cavekit-flash.md R7 |
| mochi | flash-video-bbb-512kb (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 23-plugin: plugin-container 1526: alive (state S, cpu ticks 4269 to 4482) | cavekit-flash.md R8 |
| mochi | flash-video-cartoon-badger-2 (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 26709: alive (state R, cpu ticks 2870 to 3110) | cavekit-flash.md R8 |
| mochi | flash-video-cartoon-end-of-the-world (rerun) | **fail** | 12 ok, 1 failed | CHECK FAIL 26-flash-rate: content 0,79-756,510: 6.0 s, flips 41 (6.8/s), changes 15 (2.5/s), reads 42, distinct 15, spacing median 178 p90 192 max 201 ms (wanted 3..40/s); frames: kept/mochi-flash-video-cartoon-end-of-the-world-26-flash-rate_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-cartoon-salad-fingers (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 2475: alive (state R, cpu ticks 697 to 758) | cavekit-flash.md R8 |
| mochi | flash-video-controls (rerun) | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 6872: alive (state S, cpu ticks 2452 to 2463) | cavekit-flash.md R8 |
| mochi | flash-video-flowplayer (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 12406: alive (state S, cpu ticks 778 to 791) | cavekit-flash.md R8 |
| mochi | flash-video-h264-240 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 16029: alive (state S, cpu ticks 1434 to 1445) | cavekit-flash.md R8 |
| mochi | flash-video-h264-360 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 19724: alive (state S, cpu ticks 1377 to 1388) | cavekit-flash.md R8 |
| mochi | flash-video-h264-480 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 23396: alive (state S, cpu ticks 1449 to 1459) | cavekit-flash.md R8 |
| mochi | flash-video-h264-mp4 (rerun) | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 27064: alive (state S, cpu ticks 795 to 803) | cavekit-flash.md R8 |
| mochi | flash-video-mediaelement (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 30320: alive (state S, cpu ticks 919 to 926) | cavekit-flash.md R8 |
| mochi | flash-video-real-camtasia (rerun) | **pass** | 10 ok, 0 failed | CHECK ok 25-plugin: plugin-container 1637: alive (state R, cpu ticks 1051 to 1356) | cavekit-flash.md R8 |
| mochi | flash-video-real-getty (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 5561: alive (state R, cpu ticks 977 to 1108) | cavekit-flash.md R8 |
| mochi | flash-video-real-jwplayer (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 11154: alive (state S, cpu ticks 418 to 434) | cavekit-flash.md R8 |
| mochi | flash-video-slow (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 14852: alive (state S, cpu ticks 731 to 741) | cavekit-flash.md R8 |
| mochi | flash-video-spark-240 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 19218: alive (state S, cpu ticks 578 to 588) | cavekit-flash.md R8 |
| mochi | flash-video-spark-360 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 23016: alive (state S, cpu ticks 745 to 756) | cavekit-flash.md R8 |
| mochi | flash-video-spark-480 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 26955: alive (state S, cpu ticks 826 to 838) | cavekit-flash.md R8 |
| mochi | flash-video-spark-sheep (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 26-plugin: plugin-container 30747: alive (state S, cpu ticks 326 to 337) | cavekit-flash.md R8 |
| mochi | flash-video-spark-small (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 1973: alive (state S, cpu ticks 480 to 490) | cavekit-flash.md R8 |
| mochi | flash-video-vp6-176 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 6012: alive (state S, cpu ticks 2875 to 2886) | cavekit-flash.md R8 |
| mochi | flash-video-vp6-272 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 12150: alive (state S, cpu ticks 2586 to 2597) | cavekit-flash.md R8 |
| mochi | flash-video-vp6a (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 28-plugin: plugin-container 16986: alive (state S, cpu ticks 578 to 588) | cavekit-flash.md R8 |
| mojo | flash-title-achievement-unlocked (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-age-of-war (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-alien-hominid (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-bejeweled-2 (rerun) | **limit** | 6 ok, 3 failed | limit: its menu buttons take no tap on webOS Flash: CLASSIC tapped once and twice, the menu stays, the same in the stock browser (2026-11-13, docs/rounds/t576-games-2026-11-13); frames: kept/mojo-flash-title-bejeweled-2-first.jpg, kept/mojo-flash-title-bejeweled-2-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-bloons-td-5 (rerun) | **known** | 9 ok, 2 failed | the open defect T-576, T-576: CHECK FAIL rate: content 8.2/s; the bar 27.0 (nine tenths of the lower of 30 authored and  / CHECK FAIL spacing: shown frames' p90 132 ms (at most 67, twice the authored period); frames: kept/mojo-flash-title-bloons-td-5-first.jpg, kept/mojo-flash-title-bloons-td-5-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-bloxorz (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-bubble-tanks-2 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-crimson-room (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-desktop-tower-defense (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-duck-life-4 (rerun) | **limit** | 6 ok, 3 failed | limit: after its 'How fast is your computer?' screen the device's Flash 10.3 player computes for longer than a browser lets a plugin hold it: the stock browser's BrowserServer ran at ~90 % of a core for over; frames: kept/mojo-flash-title-duck-life-4-first.jpg, kept/mojo-flash-title-duck-life-4-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-effing-meteors (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/mojo-flash-title-effing-meteors-first.jpg, kept/mojo-flash-title-effing-meteors-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-fancy-pants-1 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-fantastic-contraption (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-fireboy-watergirl (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-flight-of-the-hamsters (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-gemcraft (rerun) | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL rate: content 20.4/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured); frames: kept/mojo-flash-title-gemcraft-first.jpg, kept/mojo-flash-title-gemcraft-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-happy-wheels-demo (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-helicopter (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-hobo-2 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-impossible-quiz (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-indestructo-copter (rerun) | **fail** | 8 ok, 3 failed | CHECK FAIL rate: content 12.0/s; the bar 12.2 (nine tenths of the lower of 25 authored and the stock's 13.6) / CHECK FAIL spacing: shown frames' p90 109 ms (at most 80, twice the authored period, or within a tenth of the stock's 94) / CHECK FAIL baseline: content 12.0/s against the stored middle of ; frames: kept/mojo-flash-title-indestructo-copter-first.jpg, kept/mojo-flash-title-indestructo-copter-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-learn-to-fly-3 (rerun) | **limit** | 9 ok, 2 failed | limit: played, at 3 to 4 pictures a second where it is authored at 60 (SWF 28, written for Flash 21): the device's Flash 10.3 computes it no faster. In its minute on Enyo the player's main thread held 80 % o; frames: kept/mojo-flash-title-learn-to-fly-3-first.jpg, kept/mojo-flash-title-learn-to-fly-3-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-motherload (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-papas-burgeria (rerun) | **fail** | 6 ok, 5 failed | CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input / CHECK FAIL rate: content 2.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8) / CHECK FAIL spacing: shown frames' p90 178 ms (at most 67, twice the authored period, or within ; frames: kept/mojo-flash-title-papas-burgeria-first.jpg, kept/mojo-flash-title-papas-burgeria-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-paper-airplane (rerun) | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL spacing: shown frames' p90 135 ms (at most 65, twice the authored period, or within a tenth of the stock's 116); frames: kept/mojo-flash-title-paper-airplane-first.jpg, kept/mojo-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-plants-vs-zombies (rerun) | **limit** | 7 ok, 4 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 12); frames: kept/mojo-flash-title-plants-vs-zombies-first.jpg, kept/mojo-flash-title-plants-vs-zombies-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-qb-typing (rerun) | **limit** | 5 ok, 2 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 10); frames: kept/mojo-flash-title-qb-typing-first.jpg, kept/mojo-flash-title-qb-typing-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-qwop (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-raft-wars (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-ragdoll-cannon-2 (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-red-ball-4-v3 (rerun) | **fail** | 6 ok, 1 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input; frames: kept/mojo-flash-title-red-ball-4-v3-first.jpg, kept/mojo-flash-title-red-ball-4-v3-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-robot-unicorn-attack (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-run-3 (rerun) | **limit** | 5 ok, 2 failed | limit: never draws (black): SWF 17 (Flash 11.4) on the device's Flash 10.3, the same in the stock browser (2026-11-13); frames: kept/mojo-flash-title-run-3-first.jpg, kept/mojo-flash-title-run-3-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-samorost-intro (rerun) | **limit** | 8 ok, 3 failed | limit: the archive's item is the intro alone, 47 s (1177 frames at 25 fps); at its end it asks for its first scene, lyzar1.swf, which the item does not hold (flash-serve.py logs the miss), and the movie stay; frames: kept/mojo-flash-title-samorost-intro-first.jpg, kept/mojo-flash-title-samorost-intro-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-sas-zombie-assault (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-super-mario-flash (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-wonderputt (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-achievement-unlocked-hw (rerun) | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| mojo | flash-title-alien-hominid-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-bloxorz-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-bubble-tanks-2-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-fancy-pants-1-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-fireboy-watergirl-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-happy-wheels-demo-hw (rerun) | **fail** | 10 ok, 1 failed | CHECK FAIL first-screen: the first screen 12.4 off its reference (under 8); frames: kept/mojo-flash-title-happy-wheels-demo-hw-first.jpg, kept/mojo-flash-title-happy-wheels-demo-hw-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-hobo-2-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-motherload-hw (rerun) | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| mojo | flash-title-qb-typing-hw (rerun) | **limit** | 5 ok, 3 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 10); frames: kept/mojo-flash-title-qb-typing-hw-first.jpg, kept/mojo-flash-title-qb-typing-hw-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-qwop-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-red-ball-4-v3-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/mojo-flash-title-red-ball-4-v3-hw-first.jpg, kept/mojo-flash-title-red-ball-4-v3-hw-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-robot-unicorn-attack-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-run-3-hw (rerun) | **limit** | 5 ok, 3 failed | limit: never draws (black): SWF 17 (Flash 11.4) on the device's Flash 10.3, the same in the stock browser (2026-11-13); frames: kept/mojo-flash-title-run-3-hw-first.jpg, kept/mojo-flash-title-run-3-hw-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-sas-zombie-assault-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-super-mario-flash-hw (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-app-calculator (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 33-region-equal: region 165,172-397,228: colours 131 hash 175995c6 rows 56 uniform 0 light none blue 174-227 = the sample's hash; frames: kept/mojo-flash-app-calculator-keyed-15_.jpg, kept/mojo-flash-app-calculator-sum_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-chart (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 18-text last = [click 4 May series 0]; frames: kept/mojo-flash-app-chart-chart_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-clock (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 16-region-changed: region 0,74-300,372: colours 1342 hash 364c2e9c rows 298 uniform 38 light 206-207 blue 92-355 against the sample's hash 5f223854 | cavekit-flash.md R7 |
| mojo | flash-app-drums (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,329-222,440: colours 72 hash 244f02bb rows 111 uniform 37 light 366-439 blue none; frames: kept/mojo-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-form (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8097/title/website-viewer; frames: kept/mojo-flash-app-form-asked_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-mp3 (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mojo | flash-app-music-10min (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3896,3894,3895,3895,3892, the speaker amp on, the media volume 23 | cavekit-flash.md R9 |
| mojo | flash-app-paint (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 22-region-equal: region 95,278-200,311: colours 5 hash ab012dda rows 33 uniform 21 light 278-310 blue none = the sample's hash; frames: kept/mojo-flash-app-paint-poster_.jpg, kept/mojo-flash-app-paint-painted_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-phonemic (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 26-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mojo | flash-app-piano (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 19-sound: sound at the output sink: peak 12626 rms 1716 frames 45056 hz 512 env 0,0,79,12626,4885,2727, the speaker amp on, the media volume 23; frames: kept/mojo-flash-app-piano-key_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-postcards (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 26-flash-drawn: drawn: region 269,361-499,534: colours 301 hash 4e792a08 rows 173 uniform 67 light 450-510 blue 404-509; frames: kept/mojo-flash-app-postcards-forward_.jpg | cavekit-flash.md R7 |
| mojo | flash-video-bbb-512kb (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 23-plugin: plugin-container 16008: alive (state S, cpu ticks 3490 to 3654) | cavekit-flash.md R8 |
| mojo | flash-video-cartoon-badger-2 (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 21499: alive (state R, cpu ticks 2878 to 3118) | cavekit-flash.md R8 |
| mojo | flash-video-cartoon-end-of-the-world (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 31-plugin: plugin-container 25036: alive (state S, cpu ticks 1060 to 1141) | cavekit-flash.md R8 |
| mojo | flash-video-cartoon-salad-fingers (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 29526: alive (state S, cpu ticks 738 to 802) | cavekit-flash.md R8 |
| mojo | flash-video-controls (rerun) | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 1426: alive (state S, cpu ticks 2517 to 2527) | cavekit-flash.md R8 |
| mojo | flash-video-flowplayer (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 6723: alive (state S, cpu ticks 796 to 809) | cavekit-flash.md R8 |
| mojo | flash-video-h264-240 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 10456: alive (state S, cpu ticks 1520 to 1531) | cavekit-flash.md R8 |
| mojo | flash-video-h264-360 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 14098: alive (state S, cpu ticks 1363 to 1374) | cavekit-flash.md R8 |
| mojo | flash-video-h264-480 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 17685: alive (state S, cpu ticks 1465 to 1476) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 (rerun) | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 21316: alive (state S, cpu ticks 804 to 812) | cavekit-flash.md R8 |
| mojo | flash-video-mediaelement (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 24561: alive (state S, cpu ticks 1042 to 1050) | cavekit-flash.md R8 |
| mojo | flash-video-real-camtasia (rerun) | **pass** | 10 ok, 0 failed | CHECK ok 25-plugin: plugin-container 28241: alive (state R, cpu ticks 1070 to 1381) | cavekit-flash.md R8 |
| mojo | flash-video-real-getty (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 32049: alive (state S, cpu ticks 1061 to 1189) | cavekit-flash.md R8 |
| mojo | flash-video-real-jwplayer (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 5445: alive (state S, cpu ticks 431 to 447) | cavekit-flash.md R8 |
| mojo | flash-video-slow (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 9421: alive (state S, cpu ticks 718 to 728) | cavekit-flash.md R8 |
| mojo | flash-video-spark-240 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 13798: alive (state S, cpu ticks 574 to 585) | cavekit-flash.md R8 |
| mojo | flash-video-spark-360 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 17604: alive (state S, cpu ticks 672 to 683) | cavekit-flash.md R8 |
| mojo | flash-video-spark-480 (rerun) | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 21202: alive (state S, cpu ticks 841 to 853) | cavekit-flash.md R8 |
| mojo | flash-video-spark-sheep (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 26-plugin: plugin-container 25009: alive (state S, cpu ticks 343 to 353) | cavekit-flash.md R8 |
| mojo | flash-video-spark-small (rerun) | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 28552: alive (state S, cpu ticks 471 to 481) | cavekit-flash.md R8 |
| mojo | flash-video-vp6-176 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 348: alive (state S, cpu ticks 2934 to 2944) | cavekit-flash.md R8 |
| mojo | flash-video-vp6-272 (rerun) | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 6521: alive (state S, cpu ticks 2644 to 2654) | cavekit-flash.md R8 |
| mojo | flash-video-vp6a (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 28-plugin: plugin-container 11516: alive (state S, cpu ticks 593 to 603) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (130766/806829930) jihad (start) running, process 21826
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (130772/237191411) jihad-mochi (start) running, process 19103
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (130776/333582373) jihad-mojo (start) running, process 13720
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
DEVICE ok device-scripts: none left in /tmp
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
```

## Every test's lines

### enyo / flash-title-achievement-unlocked — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    NOTE rate: 13.6/s, p90 117 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 793 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-age-of-war — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.0/s; the bar 15.7 (nine tenths of the lower of 40 authored and the stock's 17.4)
    CHECK ok spacing: shown frames' p90 83 ms (at most 50, twice the authored period, or within a tenth of the stock's 78)
    CHECK ok baseline: content 17.0/s against the stored middle of 3 minutes, 16.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 83 ms against the stored middle 79 (over 178 fails: twice it, or the highest stored)
    CHECK ok drawn: 2365 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-alien-hominid — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 19.6/s, p90 87 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bejeweled-2 — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 190 ms (at most 62, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bloons-td-5 — known

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 8.8/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 139 ms (at most 67, twice the authored period)
    CHECK ok baseline: content 8.8/s against the stored middle of 3 minutes, 8.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 139 ms against the stored middle 141 (over 302 fails: twice it, or the highest stored)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bloxorz — pass

    CHECK ok first-screen: the first screen 3.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.0/s, p90 139 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bubble-tanks-2 — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 29.2/s, p90 52 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-crimson-room — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 6.4/s; the bar 5.4 (nine tenths of the lower of 24 authored and the stock's 6.0)
    CHECK ok spacing: shown frames' p90 62 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against the stored middle of 3 minutes, 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 62 ms against the stored middle 65 (over 150 fails: twice it, or the highest stored)
    CHECK ok drawn: 152 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-desktop-tower-defense — known

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 24.8/s; the bar 20.2 (nine tenths of the lower of 32 authored and the stock's 22.4)
    CHECK FAIL spacing: shown frames' p90 70 ms (at most 62, twice the authored period, or within a tenth of the stock's 57)
    CHECK ok baseline: content 24.8/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 70 ms against the stored middle 67 (over twice it and 20 ms, 154, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-duck-life-4 — limit

    CHECK ok first-screen: the first screen 4.2 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 44.1 (nine tenths of the lower of 49 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 1009 ms (at most 41, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 248 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-effing-meteors — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 12.8/s; the bar 11.2 (nine tenths of the lower of 30 authored and the stock's 12.4)
    CHECK ok spacing: shown frames' p90 97 ms (at most 67, twice the authored period, or within a tenth of the stock's 100)
    CHECK ok baseline: content 12.8/s against the stored middle of 3 minutes, 13.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 97 ms against the stored middle 96 (over twice it and 20 ms, 212, fails)
    CHECK ok drawn: 2130 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-fancy-pants-1 — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.8/s, p90 106 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 965 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-fantastic-contraption — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.8/s; the bar 8.5 (nine tenths of the lower of 30 authored and the software path's 9.4)
    CHECK ok spacing: shown frames' p90 62 ms (at most 67, twice the authored period, or within a tenth of the software path's 103)
    CHECK ok baseline: content 20.8/s against the stored middle of 3 minutes, 21.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 62 ms against the stored middle 63 (over twice it and 20 ms, 146, fails)
    CHECK ok drawn: 1452 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-fireboy-watergirl — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.4/s, p90 103 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1109 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-flight-of-the-hamsters — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 16.8/s; the bar 12.1 (nine tenths of the lower of 19 authored and the stock's 13.4)
    CHECK ok spacing: shown frames' p90 81 ms (at most 105, twice the authored period, or within a tenth of the stock's 108)
    CHECK ok baseline: content 16.8/s against the stored middle of 3 minutes, 16.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 81 ms against the stored middle 80 (over twice it and 20 ms, 180, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-gemcraft — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK FAIL rate: content 21.4/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 72 ms (at most 67, twice the authored period)
    CHECK ok baseline: content 21.4/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 72 ms against the stored middle 71 (over twice it and 20 ms, 162, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-happy-wheels-demo — pass

    CHECK ok first-screen: the first screen 7.7 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.0/s, p90 122 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 326 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-helicopter — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 25.4/s; the bar 20.9 (nine tenths of the lower of 30 authored and the stock's 23.2)
    CHECK ok spacing: shown frames' p90 47 ms (at most 67, twice the authored period, or within a tenth of the stock's 53)
    CHECK ok baseline: content 25.4/s against the stored middle of 3 minutes, 25.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 47 ms against the stored middle 48 (over twice it and 20 ms, 116, fails)
    CHECK ok drawn: 234 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-hobo-2 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 8.8/s, p90 169 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 616 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-impossible-quiz — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 3.6/s; the bar 2.7 (nine tenths of the lower of 24 authored and the stock's 3.0)
    CHECK ok spacing: shown frames' p90 185 ms (at most 83, twice the authored period, or within a tenth of the stock's 634)
    CHECK ok baseline: content 3.6/s against the stored middle of 3 minutes, 3.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 185 ms against the stored middle 185 (over twice it and 20 ms, 390, fails)
    CHECK ok drawn: 109 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-indestructo-copter — pass

    CHECK ok first-screen: the first screen 5.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 14.4/s; the bar 12.2 (nine tenths of the lower of 25 authored and the stock's 13.6)
    CHECK ok spacing: shown frames' p90 91 ms (at most 80, twice the authored period, or within a tenth of the stock's 94)
    CHECK ok baseline: content 14.4/s against the stored middle of 3 minutes, 15.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 91 ms against the stored middle 93 (over twice it and 20 ms, 206, fails)
    CHECK ok drawn: 3467 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-learn-to-fly-3 — limit

    CHECK ok first-screen: the first screen 6.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK FAIL rate: content 3.0/s; the bar 54.0 (nine tenths of the lower of 60 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 581 ms (at most 33, twice the authored period)
    CHECK ok baseline: content 3.0/s against the stored middle of 1 minutes, 1.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 581 ms against the stored middle 601 (over twice it and 20 ms, 1222, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-motherload — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 16.6/s, p90 99 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-papas-burgeria — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 2.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8)
    CHECK FAIL spacing: shown frames' p90 179 ms (at most 67, twice the authored period, or within a tenth of the software path's 87)
    CHECK FAIL baseline: content 2.4/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK FAIL baseline-p90: shown frames' p90 179 ms against the stored middle 64 (over twice it and 20 ms, 148, fails)
    CHECK ok drawn: 3212 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-paper-airplane — fail

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK ok rate: content 7.8/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 160 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK FAIL baseline: content 7.8/s against the stored middle of 5 minutes, 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 160 ms against the stored middle 157 (over twice it and 20 ms, 334, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-plants-vs-zombies — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 1.6/s; the bar 21.6 (nine tenths of the lower of 24 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 189 ms (at most 83, twice the authored period)
    CHECK ok baseline: content 1.6/s against the stored middle of 3 minutes, 1.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 189 ms against the stored middle 190 (over twice it and 20 ms, 400, fails)
    CHECK FAIL drawn: 5 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-qb-typing — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s, p90 197 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-qwop — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 19.0/s, p90 85 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-raft-wars — known

    CHECK ok first-screen: the first screen 0.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 15.4/s; the bar 14.8 (nine tenths of the lower of 35 authored and the stock's 16.4)
    CHECK FAIL spacing: shown frames' p90 64 ms (at most 57, twice the authored period, or within a tenth of the stock's 58)
    CHECK ok baseline: content 15.4/s against the stored middle of 3 minutes, 15.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 64 ms against the stored middle 65 (over twice it and 20 ms, 150, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-ragdoll-cannon-2 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 9.6/s; the bar 2.7 (nine tenths of the lower of 30 authored and the software path's 3.0)
    CHECK ok spacing: shown frames' p90 89 ms (at most 67, twice the authored period, or within a tenth of the software path's 95)
    CHECK ok baseline: content 9.6/s against the stored middle of 3 minutes, 9.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 89 ms against the stored middle 89 (over twice it and 20 ms, 198, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-red-ball-4-v3 — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 11.6/s, p90 131 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 3282 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-robot-unicorn-attack — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 11.2/s, p90 126 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-run-3 — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s, p90 223 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-samorost-intro — limit

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 4 of 12 windows under input
    CHECK FAIL rate: content 19.6/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 90 ms (at most 80, twice the authored period)
    CHECK ok baseline: content 19.6/s against the stored middle of 3 minutes, 18.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 90 ms against the stored middle 79 (over twice it and 20 ms, 178, fails)
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-sas-zombie-assault — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 12.2/s, p90 66 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-super-mario-flash — pass

    CHECK ok first-screen: the first screen 2.7 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 13.2/s, p90 126 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1413 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-wonderputt — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 19.0/s; the bar 6.3 (nine tenths of the lower of 30 authored and the software path's 7.0)
    CHECK ok spacing: shown frames' p90 76 ms (at most 67, twice the authored period, or within a tenth of the software path's 289)
    CHECK ok baseline: content 19.0/s against the stored middle of 3 minutes, 19.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 76 ms against the stored middle 75 (over twice it and 20 ms, 170, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-achievement-unlocked-hw — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK ok rate: content 18.0/s; the bar 12.6 (nine tenths of the lower of 30 authored and the software path's 14.0)
    CHECK ok spacing: shown frames' p90 86 ms (at most 67, twice the authored period, or within a tenth of the software path's 104)
    CHECK ok baseline: content 18.0/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 86 ms against the stored middle 88 (over twice it and 20 ms, 196, fails)
    CHECK ok drawn: 847 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-alien-hominid-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.2/s; the bar 17.3 (nine tenths of the lower of 24 authored and the software path's 19.2)
    CHECK ok spacing: shown frames' p90 69 ms (at most 83, twice the authored period, or within a tenth of the software path's 77)
    CHECK ok baseline: content 20.2/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against the stored middle 83 (over twice it and 20 ms, 186, fails)
    CHECK ok drawn: 1147 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bloxorz-hw — pass

    CHECK ok first-screen: the first screen 2.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.6/s; the bar 12.1 (nine tenths of the lower of 36 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 77 ms (at most 56, twice the authored period, or within a tenth of the software path's 134)
    CHECK ok baseline: content 20.6/s against the stored middle of 3 minutes, 22.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 77 ms against the stored middle 76 (over twice it and 20 ms, 172, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bubble-tanks-2-hw — pass

    CHECK ok first-screen: the first screen 0.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 34.2/s; the bar 16.6 (nine tenths of the lower of 55 authored and the software path's 18.4)
    CHECK ok spacing: shown frames' p90 46 ms (at most 36, twice the authored period, or within a tenth of the software path's 79)
    CHECK ok baseline: content 34.2/s against the stored middle of 3 minutes, 34.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 46 ms against the stored middle 44 (over twice it and 20 ms, 108, fails)
    CHECK ok drawn: 3534 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-fancy-pants-1-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.2/s; the bar 13.7 (nine tenths of the lower of 60 authored and the software path's 15.2)
    CHECK ok spacing: shown frames' p90 61 ms (at most 33, twice the authored period, or within a tenth of the software path's 99)
    CHECK ok baseline: content 21.2/s against the stored middle of 3 minutes, 21.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 61 ms against the stored middle 62 (over twice it and 20 ms, 144, fails)
    CHECK ok drawn: 955 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-fireboy-watergirl-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.4/s; the bar 13.3 (nine tenths of the lower of 30 authored and the software path's 14.8)
    CHECK ok spacing: shown frames' p90 64 ms (at most 67, twice the authored period, or within a tenth of the software path's 97)
    CHECK ok baseline: content 20.4/s against the stored middle of 3 minutes, 20.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 64 ms against the stored middle 66 (over twice it and 20 ms, 152, fails)
    CHECK ok drawn: 1116 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-happy-wheels-demo-hw — pass

    CHECK ok first-screen: the first screen 7.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.6/s; the bar 13.0 (nine tenths of the lower of 30 authored and the software path's 14.4)
    CHECK ok spacing: shown frames' p90 71 ms (at most 67, twice the authored period, or within a tenth of the software path's 102)
    CHECK ok baseline: content 17.6/s against the stored middle of 3 minutes, 18.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 71 ms against the stored middle 73 (over twice it and 20 ms, 166, fails)
    CHECK ok drawn: 626 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-hobo-2-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 10.2/s; the bar 7.7 (nine tenths of the lower of 25 authored and the software path's 8.6)
    CHECK ok spacing: shown frames' p90 128 ms (at most 80, twice the authored period, or within a tenth of the software path's 157)
    CHECK ok baseline: content 10.2/s against the stored middle of 3 minutes, 10.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 128 ms against the stored middle 135 (over twice it and 20 ms, 290, fails)
    CHECK ok drawn: 1175 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-motherload-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 25.6/s; the bar 13.0 (nine tenths of the lower of 42 authored and the software path's 14.4)
    CHECK ok spacing: shown frames' p90 56 ms (at most 48, twice the authored period, or within a tenth of the software path's 96)
    CHECK ok baseline: content 25.6/s against the stored middle of 3 minutes, 25.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 56 ms against the stored middle 58 (over twice it and 20 ms, 136, fails)
    CHECK ok drawn: 2457 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-qb-typing-hw — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s; no bar (a keys game, and the software path's minute is not in the baseline)
    CHECK FAIL spacing: shown frames' p90 192 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for the hardware keyboard's minutes
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-qwop-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.8/s; the bar 14.8 (nine tenths of the lower of 30 authored and the software path's 16.4)
    CHECK ok spacing: shown frames' p90 67 ms (at most 67, twice the authored period, or within a tenth of the software path's 92)
    CHECK ok baseline: content 21.8/s against the stored middle of 3 minutes, 21.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 67 ms against the stored middle 70 (over twice it and 20 ms, 160, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-red-ball-4-v3-hw — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.4/s; the bar 12.1 (nine tenths of the lower of 30 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 80 ms (at most 67, twice the authored period, or within a tenth of the software path's 114)
    CHECK ok baseline: content 17.4/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 80 ms against the stored middle 80 (over twice it and 20 ms, 180, fails)
    CHECK ok drawn: 3446 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-robot-unicorn-attack-hw — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 15.0/s; the bar 10.3 (nine tenths of the lower of 34 authored and the software path's 11.4)
    CHECK ok spacing: shown frames' p90 91 ms (at most 59, twice the authored period, or within a tenth of the software path's 131)
    CHECK ok baseline: content 15.0/s against the stored middle of 3 minutes, 13.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 91 ms against the stored middle 105 (over twice it and 20 ms, 230, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-run-3-hw — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s; no bar (a keys game, and the software path's minute is not in the baseline)
    CHECK FAIL spacing: shown frames' p90 198 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for the hardware keyboard's minutes
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-sas-zombie-assault-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.6/s; the bar 11.5 (nine tenths of the lower of 40 authored and the software path's 12.8)
    CHECK ok spacing: shown frames' p90 56 ms (at most 50, twice the authored period, or within a tenth of the software path's 112)
    CHECK ok baseline: content 17.6/s against the stored lowest of 3 minutes, 19.4, their middle 22.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 56 ms against the stored middle 62 (over twice it and 20 ms, 144, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-super-mario-flash-hw — pass

    CHECK ok first-screen: the first screen 3.3 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 15.4/s; the bar 12.8 (nine tenths of the lower of 26 authored and the software path's 14.2)
    CHECK ok spacing: shown frames' p90 120 ms (at most 77, twice the authored period, or within a tenth of the software path's 119)
    CHECK ok baseline: content 15.4/s against the stored middle of 3 minutes, 15.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 120 ms against the stored middle 119 (over twice it and 20 ms, 258, fails)
    CHECK ok drawn: 1402 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-app-calculator — pass

    enyo card on http://192.168.1.245:8097/title/cyberchase-calculator: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 10-rect m
    WAIT ok 11-still m@550,550:165,99,397,155
    WAIT ok 13-still m@550,550:165,99,397,155
    WAIT ok 18-still m@550,550:165,99,397,155
    CHECK ok 20-region-changed: region 165,181-397,237: colours 131 hash 175995c6 rows 56 uniform 0 light none blue 183-236 against the sample's hash 44702382
    WAIT ok 23-still m@550,550:165,99,397,155
    CHECK ok 24-region-equal: region 165,181-397,237: colours 131 hash 44702382 rows 56 uniform 0 light none blue 183-236 = the sample's hash
    WAIT ok 32-still m@550,550:165,99,397,155
    CHECK ok 33-region-equal: region 165,181-397,237: colours 131 hash 175995c6 rows 56 uniform 0 light none blue 183-236 = the sample's hash

### enyo / flash-app-chart — pass

    enyo card on http://192.168.1.245:8097/title/yui-charts: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 12-rect m
    WAIT ok 13-text last = [ready]
    CHECK ok 14-flash-drawn: drawn: region 0,83-500,456: colours 107 hash 88958c2d rows 373 uniform 27 light 83-455 blue 140-427
    WAIT ok 16-text last = [click 2 Mar series 0]
    WAIT ok 18-text last = [click 4 May series 0]

### enyo / flash-app-clock — pass

    enyo card on http://192.168.1.245:8097/title/flash-clock: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    CHECK ok 11-flash-drawn: drawn: region 0,83-300,381: colours 1357 hash 264aed8f rows 298 uniform 41 light 215-216 blue 101-364
    WAIT ok 13-differs m
    WAIT ok 15-differs m
    CHECK ok 16-region-changed: region 0,83-300,381: colours 1340 hash 54d2fe56 rows 298 uniform 41 light 215-216 blue 101-364 against the sample's hash 719cbb45

### enyo / flash-app-drums — pass

    enyo card on http://192.168.1.245:8097/title/drum-machine: connected at +2 s, load done at +9 s, 58 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,338-222,449: colours 1 hash a2e425f4 rows 111 uniform 111 light 338-448 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 7869 rms 1177 frames 397312 hz 982 env 4639,4347,7869,5541,5979,7307,5629,6182,5963,7296,4921,3870,3856,2951,3312,3436,2844,2732,2164,2874,4129,4945,4779,3745,2990,3627,2523,1777,1815,1505,1171,837,622,372,361,185,160,106,92,56,32,26,19,12,11,7, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,338-222,449: colours 70 hash c94d1e19 rows 111 uniform 37 light 375-448 blue none

### enyo / flash-app-form — pass

    enyo card on http://192.168.1.245:8097/title/website-viewer: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 0,83-640,561: colours 4096 hash c4460238 rows 478 uniform 0 light none blue none
    CHECK ok 15-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    CHECK ok 18-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,83-640,561: colours 4096 hash edc73612 rows 478 uniform 0 light none blue none
    CHECK ok 21-url: load done uri=http://192.168.1.245:8097/title/website-viewer

### enyo / flash-app-mp3 — pass

    enyo card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +1 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 197 frames 353280 hz 329 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,289,502,509,265,1131,1757,1746,1761,1203,1257,919,1023,1537,1011,1155,750,820,959,1820,1196,1694,343,151,1127,504, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### enyo / flash-app-music-10min — pass

    enyo card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +2 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the e
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 548 readings over 598 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 9986: alive (state S, cpu ticks 7985 to 8024)
    CHECK ok 20-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3894,3895,3895,3895,3894,3894, the speaker amp on, the media volume 23

### enyo / flash-app-paint — pass

    enyo card on http://192.168.1.245:8097/title/poster-paint-party: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 10-rect m
    WAIT ok 11-still m
    WAIT ok 13-still m
    WAIT ok 20-differs m@480,320:150,40,270,90
    CHECK ok 21-region-changed: region 150,122-270,172: colours 80 hash 2b889bad rows 50 uniform 8 light 122-171 blue 127-158 against the sample's hash 42ffb962
    CHECK ok 22-region-equal: region 95,287-200,320: colours 5 hash ab012dda rows 33 uniform 21 light 287-319 blue none = the sample's hash

### enyo / flash-app-phonemic — pass

    enyo card on http://192.168.1.245:8097/title/phonemic-chart: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 0,83-654,652: colours 3877 hash 6f903e29 rows 569 uniform 0 light 116-634 blue none
    CHECK ok 15-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 18-sound-watched: sound at the output sink over the gesture: peak 7524 rms 213 frames 309248 hz 860 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,7524,6533,1368,57,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 6688 rms 119 frames 309248 hz 2064 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,152,6688,174,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 24-sound-watched: sound at the output sink over the gesture: peak 1666 rms 132 frames 309248 hz 357 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,20,1666,1371,392,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 26-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### enyo / flash-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    WAIT ok 10-still m
    WAIT ok 12-still m
    CHECK ok 13-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 15-sound: sound at the output sink: peak 19426 rms 2005 frames 45056 hz 521 env 0,0,19426,8102,6063,3495, the speaker amp on, the media volume 23
    CHECK ok 17-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 19-sound: sound at the output sink: peak 12626 rms 1746 frames 45056 hz 493 env 0,0,12626,9159,3671,1911, the speaker amp on, the media volume 23

### enyo / flash-app-postcards — pass

    enyo card on http://192.168.1.245:8097/title/postcard-viewer: connected at +2 s, load done at +8 s, 27 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 269,370-499,543: colours 252 hash bbc76eb4 rows 173 uniform 68 light 413-519 blue 473-518
    CHECK ok 14-flash-drawn: reported not drawn, as it should be: region 96,140-672,293: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    WAIT ok 17-differs m
    WAIT ok 18-still m
    CHECK ok 20-flash-drawn: drawn: region 96,140-672,293: colours 29 hash 5f24d743 rows 153 uniform 56 light 216-225 blue 140-215
    WAIT ok 23-differs m
    WAIT ok 24-still m
    CHECK ok 25-flash-drawn: reported not drawn, as it should be: region 96,140-672,293: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    CHECK ok 26-flash-drawn: drawn: region 269,370-499,543: colours 269 hash 2775de5c rows 173 uniform 68 light 413-519 blue 473-518

### enyo / flash-video-bbb-512kb — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 15-rect m
    WAIT ok 16-content m
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 367 rms 79 frames 45056 hz 1115 env 367,313,283,320,282,263, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 0,83-426,321: 6.0 s, flips 120 (20.0/s), changes 91 (15.2/s), reads 125, distinct 92, spacing median 30 p90 119 max 295 ms (wanted 15..40/s)
    CHECK ok 20-quiet: no line zzzz-nothing for 14 s
    CHECK ok 21-flash-rate: content 0,83-426,321: 6.0 s, flips 143 (23.8/s), changes 143 (23.8/s), reads 144, distinct 144, spacing median 41 p90 53 max 85 ms (wanted 15..40/s)
    CHECK ok 22-flash-drawn: drawn: region 0,83-426,321: colours 4096 hash 42dde5e2 rows 238 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 22046: alive (state R, cpu ticks 3371 to 3535)

### enyo / flash-video-cartoon-badger-2 — pass

    enyo card on http://192.168.1.245:8097/title/badger-2: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,83-550,481: 6.0 s, flips 114 (19.0/s), changes 114 (19.0/s), reads 115, distinct 115, spacing median 49 p90 72 max 135 ms (wanted 13..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 32768 rms 13424 frames 45056 hz 75 env 32768,32768,32768,32768,32768,20707, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 10 s
    CHECK ok 19-flash-rate: content 0,83-550,481: 6.0 s, flips 116 (19.3/s), changes 116 (19.3/s), reads 117, distinct 117, spacing median 49 p90 71 max 130 ms (wanted 13..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,83-550,481: colours 2611 hash ab05e1b9 rows 398 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 27797: alive (state S, cpu ticks 3076 to 3300)

### enyo / flash-video-cartoon-end-of-the-world — pass

    enyo card on http://192.168.1.245:8097/title/end-of-the-world: connected at +2 s, load done at +10 s, 57 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 15-rect m
    WAIT ok 16-content m
    WAIT ok 17-still m
    CHECK ok 18-flash-drawn: drawn: region 0,83-756,514: colours 169 hash f596d437 rows 431 uniform 0 light 83-513 blue none
    CHECK ok 19-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 21-quiet: no line zzzz-nothing for 3 s
    CHECK ok 22-flash-rate: content 0,83-756,514: 6.0 s, flips 141 (23.5/s), changes 141 (23.5/s), reads 142, distinct 142, spacing median 43 p90 48 max 132 ms (wanted 17..40/s)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 24-sound: sound at the output sink: peak 16257 rms 3254 frames 45056 hz 237 env 11466,5763,10738,14921,16257,751, the speaker amp on, the media volume 23
    CHECK ok 25-quiet: no line zzzz-nothing for 10 s
    CHECK ok 26-flash-rate: content 0,83-756,514: 6.0 s, flips 44 (7.3/s), changes 20 (3.3/s), reads 47, distinct 20, spacing median 172 p90 192 max 360 ms (wanted 3..40/s)
    CHECK ok 27-flash-drawn: drawn: region 0,83-756,514: colours 492 hash 3558c773 rows 431 uniform 0 light 342-395 blue none
    CHECK ok 28-plugin: plugin-container 31459: alive (state S, cpu ticks 1059 to 1142)

### enyo / flash-video-cartoon-salad-fingers — pass

    enyo card on http://192.168.1.245:8097/title/salad-fingers: connected at +2 s, load done at +8 s, 22 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,83-550,481: colours 107 hash cefc30fc rows 398 uniform 19 light 83-480 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,83-550,481: 6.0 s, flips 82 (13.7/s), changes 82 (13.7/s), reads 83, distinct 64, spacing median 73 p90 78 max 155 ms (wanted 9..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 17548 rms 2402 frames 45056 hz 230 env 2862,5176,17548,11873,13502,4458, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,83-550,481: 6.0 s, flips 83 (13.8/s), changes 80 (13.3/s), reads 84, distinct 52, spacing median 73 p90 77 max 83 ms (wanted 9..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,83-550,481: colours 334 hash aea25f73 rows 398 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 3565: alive (state S, cpu ticks 764 to 832)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 7 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=4.911 dropped=25 fps=23.734177215189874]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 3350 rms 804 frames 45056 hz 210 env 2029,2769,2095,2858,3350,2284, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=11.493]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=11.493]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3592 rms 903 frames 45056 hz 419 env 3340,3509,3592,2885,2949,2450, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=25.965]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=45.061 dropped=52 fps=24.922118380062305]
    CHECK ok 34-number: vseekms = 906 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.168 (wanted 37..46)
    CHECK ok 36-number: vtime = 49.162 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.674 dropped=100 fps=25.11773940345369 1048 ms before]
    CHECK ok 38-number: vendtime = 86.674 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 7983: alive (state S, cpu ticks 2598 to 2609)

### enyo / flash-video-flowplayer — pass

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,83-478,511: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 43, distinct 43, spacing median 67 p90 90 max 182 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,83-478,511: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 75 max 103 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 24-plugin: plugin-container 13299: alive (state S, cpu ticks 836 to 848)

### enyo / flash-video-h264-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=4.806 dropped=15 fps=54.34782608695652]
    CHECK ok 19-flash-rate: content 40,123-440,421: 6.0 s, flips 155 (25.8/s), changes 113 (18.8/s), reads 156, distinct 113, spacing median 26 p90 76 max 168 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 042ed12f rows 298 uniform 0 light none blue 212-231
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3895,3895,3895,3896,3895, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 186d6263 rows 298 uniform 0 light none blue none
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=62 fps=58.13953488372093 652 ms before]
    CHECK ok 26-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 62 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash bd1f2483 rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 16954: alive (state S, cpu ticks 1423 to 1434)

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 8 content frames at +8 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=5.564 dropped=3 fps=70.4225352112676]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 181 (30.2/s), changes 118 (19.7/s), reads 182, distinct 119, spacing median 24 p90 65 max 167 ms (wanted 13.4..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 3446 hash 02ba6b33 rows 298 uniform 0 light none blue 123-420
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3895,3899,3894,3894,3895,3895, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 3799 hash fd39121a rows 298 uniform 0 light none blue 123-420
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=42 fps=35.54502369668246 326 ms before]
    CHECK ok 25-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 42 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,123-440,421: colours 3799 hash fd39121a rows 298 uniform 0 light none blue 123-420
    CHECK ok 29-plugin: plugin-container 20582: alive (state S, cpu ticks 1429 to 1440)

### enyo / flash-video-h264-480 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +7 s, 6 content frames at +7 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=3.971 dropped=5 fps=47.77070063694268]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 127 (21.2/s), changes 102 (17.0/s), reads 129, distinct 102, spacing median 33 p90 107 max 213 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 3418 hash edd108f9 rows 298 uniform 0 light none blue 123-420
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3894,3895,3895,3895,3896,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 3407 hash d1d7722e rows 298 uniform 0 light none blue 123-420
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=58 fps=47.02194357366771 1380 ms before]
    CHECK ok 25-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.487 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 58 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,123-440,421: colours 3384 hash 4cf83a5c rows 298 uniform 0 light none blue 123-420
    CHECK ok 29-plugin: plugin-container 24268: alive (state S, cpu ticks 1470 to 1481)

### enyo / flash-video-h264-mp4 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +2 s, load done at +8 s, 8 content frames at +8 s
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=5.333 dropped=19 fps=75.37688442211055]
    CHECK ok 16-flash-rate: content 40,123-440,421: 3.0 s, flips 111 (37.0/s), changes 62 (20.7/s), reads 113, distinct 61, spacing median 19 p90 55 max 210 ms (wanted 8.7..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 9dc701fb rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.333 dropped=20 fps=57.69230769230769 680 ms before]
    CHECK ok 20-number: vendtime = 9.333 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 20 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 9dc701fb rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 27902: alive (state S, cpu ticks 766 to 774)

### enyo / flash-video-mediaelement — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +3 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,83-640,441: 3.0 s, flips 94 (31.3/s), changes 49 (16.3/s), reads 95, distinct 50, spacing median 23 p90 48 max 196 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash 5e572847 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash 5e572847 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 31236: alive (state S, cpu ticks 1145 to 1153)

### enyo / flash-video-real-camtasia — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:object object
    WAIT ok 16-content sel:object object
    WAIT ok 17-still sel:object object
    WAIT ok 20-differs sel:object object
    CHECK ok 21-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 2524 rms 492 frames 45056 hz 545 env 2524,2433,2513,1021,975,507, the speaker amp on, the media volume 23
    CHECK ok 24-flash-drawn: drawn: region 201,248-756,597: colours 1430 hash bb0ed6c1 rows 349 uniform 0 light 248-590 blue none
    CHECK ok 25-plugin: plugin-container 2730: alive (state R, cpu ticks 1158 to 1446)

### enyo / flash-video-real-getty — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 22936 rms 4969 frames 45056 hz 168 env 22936,21982,10296,15183,14040,2213, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,202-302,469: 5.0 s, flips 90 (18.0/s), changes 84 (16.8/s), reads 91, distinct 85, spacing median 46 p90 94 max 194 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,202-302,469: colours 4096 hash 88320ce5 rows 267 uniform 33 light 202-468 blue 435-435
    CHECK ok 21-flash-rate: content 34,202-302,469: 5.0 s, flips 97 (19.4/s), changes 97 (19.4/s), reads 98, distinct 98, spacing median 48 p90 72 max 103 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 6493: alive (state S, cpu ticks 1149 to 1272)

### enyo / flash-video-real-jwplayer — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    WAIT ok 15-still sel:embed
    WAIT ok 18-differs sel:embed
    CHECK ok 19-flash-rate: content 22,537-338,783: 2.0 s, flips 50 (25.0/s), changes 38 (19.0/s), reads 51, distinct 39, spacing median 40 p90 64 max 114 ms (wanted 5..40/s)
    WAIT ok 20-still sel:embed
    CHECK ok 21-flash-drawn: drawn: region 22,537-338,783: colours 2981 hash f6ded112 rows 246 uniform 0 light 537-782 blue none
    CHECK ok 22-plugin: plugin-container 12290: alive (state S, cpu ticks 433 to 448)

### enyo / flash-video-slow — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +2 s, load done at +8 s, 11
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 28965a1f rows 298 uniform 0 light none blue 285-304
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=3.971]
    CHECK ok 19-plugin: plugin-container 16141: alive (state S, cpu ticks 210 to 226)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.075]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=12 fps=25.518341307814993 504 ms before]
    CHECK ok 24-number: vmaxgap = 16782 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 3.971 (wanted 3..16)
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 16141: alive (state S, cpu ticks 728 to 739)

### enyo / flash-video-spark-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +2 s, load done at +7 s, 7 content frames at +7 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=1.384 dropped=0 fps=0]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 139 (23.2/s), changes 139 (23.2/s), reads 140, distinct 140, spacing median 40 p90 64 max 193 ms (wanted 12.5..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 76aec84c rows 298 uniform 0 light none blue none
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3894,3897,3896,3895,3896, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash cf063908 rows 298 uniform 0 light none blue 210-227
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=46 fps=22.058823529411764 464 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 46 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash c2e9e7b1 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 20185: alive (state S, cpu ticks 585 to 596)

### enyo / flash-video-spark-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=2.116 dropped=11 fps=29.52755905511811]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 132 (22.0/s), changes 131 (21.8/s), reads 134, distinct 132, spacing median 38 p90 74 max 294 ms (wanted 12.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 3940 hash e29475e6 rows 298 uniform 0 light none blue none
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3896,3896,3897,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 3962 hash 3ca5bea2 rows 298 uniform 0 light none blue 371-383
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=59 fps=20.02503128911139 194 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 59 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 59fc9a0b rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 24114: alive (state S, cpu ticks 698 to 709)

### enyo / flash-video-spark-480 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-480.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=2.22 dropped=9 fps=26.490066225165563]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 118 (19.7/s), changes 118 (19.7/s), reads 122, distinct 119, spacing median 41 p90 79 max 259 ms (wanted 11.7..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 3965 hash c9f70744 rows 298 uniform 0 light none blue none
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3894,3897,3896,3896,3897,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 3590 hash 63d1c4c5 rows 298 uniform 0 light none blue 319-328
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=48 fps=23.58490566037736 472 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 48 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 28133: alive (state S, cpu ticks 848 to 858)

### enyo / flash-video-spark-sheep — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/sheep-spark.flv: connected at +2 s, load done at +7 s, 3 content frames at +7 s;
    WAIT ok 15-text video = [video t=1.8 dropped=18 fps=18.912529550827422]
    CHECK ok 17-flash-rate: content 40,123-440,421: 4.0 s, flips 64 (16.0/s), changes 63 (15.8/s), reads 65, distinct 63, spacing median 54 p90 109 max 179 ms (wanted 6.9..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 43c90a39 rows 298 uniform 0 light 123-150 blue none
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 7f2a41df rows 298 uniform 0 light 123-148 blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=8.725 after video t=8.725 dropped=95 fps=17.738359201773836 434 ms before]
    CHECK ok 22-audio-watched: the audio watched: 5 readings over 4 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 8.725 (wanted 6.3..9.3)
    CHECK ok 24-number: venddropped = 95 (wanted 0..154)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70252f20 rows 298 uniform 0 light 123-148 blue none
    CHECK ok 26-plugin: plugin-container 32036: alive (state S, cpu ticks 317 to 327)

### enyo / flash-video-spark-small — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +2 s, load done at +8 s, 11 content frames at +8 s
    WAIT ok 13-text video = [video t=1.486 dropped=0 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 4d3ea43e rows 298 uniform 0 light 123-297 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,123-440,421: 10.0 s, flips 129 (12.9/s), changes 125 (12.5/s), reads 132, distinct 126, spacing median 81 p90 126 max 219 ms (wanted 7.8..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 6c8f2486 rows 298 uniform 0 light 123-197 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.164 dropped=16 fps=12.738853503184714 1502 ms before]
    CHECK ok 20-audio-watched: the audio watched: 26 readings over 26 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.164 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 16 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b83d2678 rows 298 uniform 0 light 245-420 blue none
    CHECK ok 24-plugin: plugin-container 3246: alive (state S, cpu ticks 464 to 475)

### enyo / flash-video-vp6-176 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +2 s, load done at +8 s, 14 content fra
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=2.951 dropped=15 fps=25.276461295418642]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,123-440,421: 10.0 s, flips 238 (23.8/s), changes 238 (23.8/s), reads 239, distinct 239, spacing median 39 p90 55 max 175 ms (wanted 8.7..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash afa2c037 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=23.118]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=64.653 dropped=18 fps=24.615384615384617]
    CHECK ok 22-number: vtime = 64.653 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=151.013 dropped=77 fps=25 890 ms before]
    CHECK ok 24-audio-watched: the audio watched: 99 readings over 107 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 151.013 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 7607: alive (state S, cpu ticks 2802 to 2812)

### enyo / flash-video-vp6-272 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 11 content 
    WAIT ok 10-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 11-text video = [video t=1.018 dropped=4 fps=0]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,123-440,421: 10.0 s, flips 229 (22.9/s), changes 229 (22.9/s), reads 231, distinct 228, spacing median 40 p90 63 max 237 ms (wanted 7.3..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 86612450 rows 298 uniform 0 light none blue 211-298
    WAIT ok 19-text vctl = [vctl seek 40 t=23.118]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=42.37 dropped=35 fps=23.771790808240887]
    CHECK ok 22-number: vtime = 43.389 (wanted 38..58)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=79 fps=24.03846153846154 350 ms before]
    CHECK ok 24-audio-watched: the audio watched: 61 readings over 65 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 26-plugin: plugin-container 14379: alive (state S, cpu ticks 2484 to 2494)

### enyo / flash-video-vp6a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +9 s, 13 content frames at +9 s; 
    WAIT ok 16-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 17-text video = [video t=2.69 dropped=3 fps=18.80141010575793]
    CHECK ok 19-flash-rate: content 40,123-440,421: 5.0 s, flips 72 (14.4/s), changes 70 (14.0/s), reads 75, distinct 70, spacing median 64 p90 118 max 253 ms (wanted 9.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 1777 hash 7fd357e2 rows 298 uniform 0 light none blue none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 1930 hash 4b1fc34d rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=29 fps=12.56281407035176 110 ms before]
    CHECK ok 24-audio-watched: the audio watched: 10 readings over 9 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 26-number: venddropped = 29 (wanted 0..125)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 19595: alive (state S, cpu ticks 560 to 570)

### mochi / flash-title-achievement-unlocked — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    NOTE rate: 14.6/s, p90 113 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 707 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-age-of-war — known

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 16.8/s; the bar 15.7 (nine tenths of the lower of 40 authored and the stock's 17.4)
    CHECK FAIL spacing: shown frames' p90 87 ms (at most 50, twice the authored period, or within a tenth of the stock's 78)
    CHECK ok baseline: content 16.8/s against the stored middle of 3 minutes, 16.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 87 ms against the stored middle 79 (over twice it and 20 ms, 178, fails)
    CHECK ok drawn: 2253 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-alien-hominid — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 20.2/s, p90 72 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 927 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bejeweled-2 — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 188 ms (at most 62, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bloons-td-5 — known

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 8.4/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 140 ms (at most 67, twice the authored period)
    CHECK ok baseline: content 8.4/s against the stored middle of 3 minutes, 8.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 140 ms against the stored middle 141 (over twice it and 20 ms, 302, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bloxorz — pass

    CHECK ok first-screen: the first screen 1.4 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.4/s, p90 139 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bubble-tanks-2 — pass

    CHECK ok first-screen: the first screen 0.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 24.8/s, p90 69 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-crimson-room — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 6.4/s; the bar 5.4 (nine tenths of the lower of 24 authored and the stock's 6.0)
    CHECK ok spacing: shown frames' p90 71 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against the stored middle of 3 minutes, 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 71 ms against the stored middle 65 (over twice it and 20 ms, 150, fails)
    CHECK ok drawn: 163 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-desktop-tower-defense — known

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 24.8/s; the bar 20.2 (nine tenths of the lower of 32 authored and the stock's 22.4)
    CHECK FAIL spacing: shown frames' p90 64 ms (at most 62, twice the authored period, or within a tenth of the stock's 57)
    CHECK ok baseline: content 24.8/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 64 ms against the stored middle 67 (over twice it and 20 ms, 154, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-duck-life-4 — limit

    CHECK ok first-screen: the first screen 4.4 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 44.1 (nine tenths of the lower of 49 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 1015 ms (at most 41, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 246 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-effing-meteors — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 12.4/s; the bar 11.2 (nine tenths of the lower of 30 authored and the stock's 12.4)
    CHECK ok spacing: shown frames' p90 94 ms (at most 67, twice the authored period, or within a tenth of the stock's 100)
    CHECK FAIL baseline: content 12.4/s against the stored middle of 3 minutes, 13.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 94 ms against the stored middle 96 (over twice it and 20 ms, 212, fails)
    CHECK ok drawn: 2108 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-fancy-pants-1 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 16.4/s, p90 94 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1050 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-fantastic-contraption — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.0/s; the bar 8.5 (nine tenths of the lower of 30 authored and the software path's 9.4)
    CHECK ok spacing: shown frames' p90 65 ms (at most 67, twice the authored period, or within a tenth of the software path's 103)
    CHECK ok baseline: content 21.0/s against the stored middle of 3 minutes, 21.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 65 ms against the stored middle 63 (over twice it and 20 ms, 146, fails)
    CHECK ok drawn: 1382 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-fireboy-watergirl — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.6/s, p90 101 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 990 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-flight-of-the-hamsters — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 16.6/s; the bar 12.1 (nine tenths of the lower of 19 authored and the stock's 13.4)
    CHECK ok spacing: shown frames' p90 81 ms (at most 105, twice the authored period, or within a tenth of the stock's 108)
    CHECK ok baseline: content 16.6/s against the stored middle of 3 minutes, 16.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 81 ms against the stored middle 80 (over twice it and 20 ms, 180, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-gemcraft — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK FAIL rate: content 20.2/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 69 ms (at most 67, twice the authored period)
    CHECK ok baseline: content 20.2/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against the stored middle 71 (over twice it and 20 ms, 162, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-happy-wheels-demo — pass

    CHECK ok first-screen: the first screen 4.4 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 14.4/s, p90 119 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 405 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-helicopter — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 25.0/s; the bar 20.9 (nine tenths of the lower of 30 authored and the stock's 23.2)
    CHECK ok spacing: shown frames' p90 49 ms (at most 67, twice the authored period, or within a tenth of the stock's 53)
    CHECK ok baseline: content 25.0/s against the stored middle of 3 minutes, 25.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 49 ms against the stored middle 48 (over twice it and 20 ms, 116, fails)
    CHECK ok drawn: 246 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-hobo-2 — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 8.4/s, p90 167 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 528 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-impossible-quiz — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 3.4/s; the bar 2.7 (nine tenths of the lower of 24 authored and the stock's 3.0)
    CHECK ok spacing: shown frames' p90 185 ms (at most 83, twice the authored period, or within a tenth of the stock's 634)
    CHECK ok baseline: content 3.4/s against the stored middle of 3 minutes, 3.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 185 ms against the stored middle 185 (over twice it and 20 ms, 390, fails)
    CHECK ok drawn: 142 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-indestructo-copter — pass

    CHECK ok first-screen: the first screen 4.7 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 14.0/s; the bar 12.2 (nine tenths of the lower of 25 authored and the stock's 13.6)
    CHECK ok spacing: shown frames' p90 100 ms (at most 80, twice the authored period, or within a tenth of the stock's 94)
    CHECK ok baseline: content 14.0/s against the stored middle of 3 minutes, 15.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 100 ms against the stored middle 93 (over twice it and 20 ms, 206, fails)
    CHECK ok drawn: 3552 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-learn-to-fly-3 — limit

    CHECK ok first-screen: the first screen 4.9 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 3.2/s; the bar 54.0 (nine tenths of the lower of 60 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 499 ms (at most 33, twice the authored period)
    CHECK ok baseline: content 3.2/s against the stored middle of 1 minutes, 1.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 499 ms against the stored middle 601 (over twice it and 20 ms, 1222, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-motherload — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.6/s, p90 106 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 2386 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-papas-burgeria — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 2.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8)
    CHECK FAIL spacing: shown frames' p90 177 ms (at most 67, twice the authored period, or within a tenth of the software path's 87)
    CHECK FAIL baseline: content 2.4/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK FAIL baseline-p90: shown frames' p90 177 ms against the stored middle 64 (over twice it and 20 ms, 148, fails)
    CHECK ok drawn: 3382 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-paper-airplane — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK ok rate: content 10.6/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 176 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK ok baseline: content 10.6/s against the stored middle of 5 minutes, 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 176 ms against the stored middle 157 (over twice it and 20 ms, 334, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-plants-vs-zombies — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 1.6/s; the bar 21.6 (nine tenths of the lower of 24 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 192 ms (at most 83, twice the authored period)
    CHECK ok baseline: content 1.6/s against the stored middle of 3 minutes, 1.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 192 ms against the stored middle 190 (over twice it and 20 ms, 400, fails)
    CHECK FAIL drawn: 5 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-qb-typing — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s, p90 196 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK FAIL drawn: 3 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-qwop — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 18.8/s, p90 78 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-raft-wars — fail

    CHECK ok first-screen: the first screen 0.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 13.2/s; the bar 14.8 (nine tenths of the lower of 35 authored and the stock's 16.4)
    CHECK FAIL spacing: shown frames' p90 70 ms (at most 57, twice the authored period, or within a tenth of the stock's 58)
    CHECK FAIL baseline: content 13.2/s against the stored middle of 3 minutes, 15.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 70 ms against the stored middle 65 (over twice it and 20 ms, 150, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-ragdoll-cannon-2 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 9.0/s; the bar 2.7 (nine tenths of the lower of 30 authored and the software path's 3.0)
    CHECK ok spacing: shown frames' p90 87 ms (at most 67, twice the authored period, or within a tenth of the software path's 95)
    CHECK ok baseline: content 9.0/s against the stored middle of 3 minutes, 9.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 87 ms against the stored middle 89 (over twice it and 20 ms, 198, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-red-ball-4-v3 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 11.4/s, p90 132 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1817 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-robot-unicorn-attack — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 11.4/s, p90 119 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-run-3 — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s, p90 216 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK FAIL drawn: 2 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-samorost-intro — limit

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 5 of 12 windows under input
    CHECK FAIL rate: content 18.6/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 70 ms (at most 80, twice the authored period)
    CHECK ok baseline: content 18.6/s against the stored middle of 3 minutes, 18.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 70 ms against the stored middle 79 (over twice it and 20 ms, 178, fails)
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-sas-zombie-assault — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 16.2/s, p90 69 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 335 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-super-mario-flash — pass

    CHECK ok first-screen: the first screen 3.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 13.2/s, p90 125 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1432 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-wonderputt — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 19.0/s; the bar 6.3 (nine tenths of the lower of 30 authored and the software path's 7.0)
    CHECK ok spacing: shown frames' p90 73 ms (at most 67, twice the authored period, or within a tenth of the software path's 289)
    CHECK ok baseline: content 19.0/s against the stored middle of 3 minutes, 19.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 73 ms against the stored middle 75 (over twice it and 20 ms, 170, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-achievement-unlocked-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.0/s; the bar 12.6 (nine tenths of the lower of 30 authored and the software path's 14.0)
    CHECK ok spacing: shown frames' p90 89 ms (at most 67, twice the authored period, or within a tenth of the software path's 104)
    CHECK ok baseline: content 17.0/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 89 ms against the stored middle 88 (over twice it and 20 ms, 196, fails)
    CHECK ok drawn: 700 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-alien-hominid-hw — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 19.8/s; the bar 17.3 (nine tenths of the lower of 24 authored and the software path's 19.2)
    CHECK FAIL spacing: shown frames' p90 85 ms (at most 83, twice the authored period, or within a tenth of the software path's 77)
    CHECK ok baseline: content 19.8/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 85 ms against the stored middle 83 (over twice it and 20 ms, 186, fails)
    CHECK ok drawn: 973 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bloxorz-hw — pass

    CHECK ok first-screen: the first screen 2.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.2/s; the bar 12.1 (nine tenths of the lower of 36 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 94 ms (at most 56, twice the authored period, or within a tenth of the software path's 134)
    CHECK ok baseline: content 21.2/s against the stored middle of 3 minutes, 22.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 94 ms against the stored middle 76 (over twice it and 20 ms, 172, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bubble-tanks-2-hw — pass

    CHECK ok first-screen: the first screen 0.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 36.2/s; the bar 16.6 (nine tenths of the lower of 55 authored and the software path's 18.4)
    CHECK ok spacing: shown frames' p90 44 ms (at most 36, twice the authored period, or within a tenth of the software path's 79)
    CHECK ok baseline: content 36.2/s against the stored middle of 3 minutes, 34.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 44 ms against the stored middle 44 (over twice it and 20 ms, 108, fails)
    CHECK ok drawn: 3679 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-fancy-pants-1-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.4/s; the bar 13.7 (nine tenths of the lower of 60 authored and the software path's 15.2)
    CHECK ok spacing: shown frames' p90 64 ms (at most 33, twice the authored period, or within a tenth of the software path's 99)
    CHECK ok baseline: content 21.4/s against the stored middle of 3 minutes, 21.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 64 ms against the stored middle 62 (over twice it and 20 ms, 144, fails)
    CHECK ok drawn: 1028 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-fireboy-watergirl-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.2/s; the bar 13.3 (nine tenths of the lower of 30 authored and the software path's 14.8)
    CHECK ok spacing: shown frames' p90 66 ms (at most 67, twice the authored period, or within a tenth of the software path's 97)
    CHECK ok baseline: content 20.2/s against the stored middle of 3 minutes, 20.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 66 ms against the stored middle 66 (over twice it and 20 ms, 152, fails)
    CHECK ok drawn: 965 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-happy-wheels-demo-hw — pass

    CHECK ok first-screen: the first screen 6.9 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 19.2/s; the bar 13.0 (nine tenths of the lower of 30 authored and the software path's 14.4)
    CHECK ok spacing: shown frames' p90 72 ms (at most 67, twice the authored period, or within a tenth of the software path's 102)
    CHECK ok baseline: content 19.2/s against the stored middle of 3 minutes, 18.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 72 ms against the stored middle 73 (over twice it and 20 ms, 166, fails)
    CHECK ok drawn: 779 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-hobo-2-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 10.4/s; the bar 7.7 (nine tenths of the lower of 25 authored and the software path's 8.6)
    CHECK ok spacing: shown frames' p90 129 ms (at most 80, twice the authored period, or within a tenth of the software path's 157)
    CHECK ok baseline: content 10.4/s against the stored middle of 3 minutes, 10.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 129 ms against the stored middle 135 (over twice it and 20 ms, 290, fails)
    CHECK ok drawn: 797 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-motherload-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 26.4/s; the bar 13.0 (nine tenths of the lower of 42 authored and the software path's 14.4)
    CHECK ok spacing: shown frames' p90 57 ms (at most 48, twice the authored period, or within a tenth of the software path's 96)
    CHECK ok baseline: content 26.4/s against the stored middle of 3 minutes, 25.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 57 ms against the stored middle 58 (over twice it and 20 ms, 136, fails)
    CHECK ok drawn: 2599 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-qb-typing-hw — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s; no bar (a keys game, and the software path's minute is not in the baseline)
    CHECK FAIL spacing: shown frames' p90 191 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for the hardware keyboard's minutes
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-qwop-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.2/s; the bar 14.8 (nine tenths of the lower of 30 authored and the software path's 16.4)
    CHECK ok spacing: shown frames' p90 70 ms (at most 67, twice the authored period, or within a tenth of the software path's 92)
    CHECK ok baseline: content 21.2/s against the stored middle of 3 minutes, 21.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 70 ms against the stored middle 70 (over twice it and 20 ms, 160, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-red-ball-4-v3-hw — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.2/s; the bar 12.1 (nine tenths of the lower of 30 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 77 ms (at most 67, twice the authored period, or within a tenth of the software path's 114)
    CHECK ok baseline: content 17.2/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 77 ms against the stored middle 80 (over twice it and 20 ms, 180, fails)
    CHECK ok drawn: 3221 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-robot-unicorn-attack-hw — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 13.0/s; the bar 10.3 (nine tenths of the lower of 34 authored and the software path's 11.4)
    CHECK ok spacing: shown frames' p90 108 ms (at most 59, twice the authored period, or within a tenth of the software path's 131)
    CHECK ok baseline: content 13.0/s against the stored middle of 3 minutes, 13.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 108 ms against the stored middle 105 (over twice it and 20 ms, 230, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-run-3-hw — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s; no bar (a keys game, and the software path's minute is not in the baseline)
    CHECK FAIL spacing: shown frames' p90 201 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for the hardware keyboard's minutes
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-sas-zombie-assault-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 18.0/s; the bar 11.5 (nine tenths of the lower of 40 authored and the software path's 12.8)
    CHECK ok spacing: shown frames' p90 57 ms (at most 50, twice the authored period, or within a tenth of the software path's 112)
    CHECK ok baseline: content 18.0/s against the stored lowest of 3 minutes, 19.4, their middle 22.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 57 ms against the stored middle 62 (over twice it and 20 ms, 144, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-super-mario-flash-hw — pass

    CHECK ok first-screen: the first screen 2.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 15.4/s; the bar 12.8 (nine tenths of the lower of 26 authored and the software path's 14.2)
    CHECK ok spacing: shown frames' p90 120 ms (at most 77, twice the authored period, or within a tenth of the software path's 119)
    CHECK ok baseline: content 15.4/s against the stored middle of 3 minutes, 15.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 120 ms against the stored middle 119 (over twice it and 20 ms, 258, fails)
    CHECK ok drawn: 1340 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-app-calculator — pass

    mochi card on http://192.168.1.245:8097/title/cyberchase-calculator: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 10-rect m
    WAIT ok 11-still m@550,550:165,99,397,155
    WAIT ok 13-still m@550,550:165,99,397,155
    WAIT ok 18-still m@550,550:165,99,397,155
    CHECK ok 20-region-changed: region 165,177-397,233: colours 128 hash 6a298bcf rows 56 uniform 0 light none blue 179-232 against the sample's hash fb4ff083
    WAIT ok 23-still m@550,550:165,99,397,155
    CHECK ok 24-region-equal: region 165,177-397,233: colours 128 hash fb4ff083 rows 56 uniform 0 light none blue 179-232 = the sample's hash
    WAIT ok 32-still m@550,550:165,99,397,155
    CHECK ok 33-region-equal: region 165,177-397,233: colours 128 hash 6a298bcf rows 56 uniform 0 light none blue 179-232 = the sample's hash

### mochi / flash-app-chart — pass

    mochi card on http://192.168.1.245:8097/title/yui-charts: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 12-rect m
    WAIT ok 13-text last = [ready]
    CHECK ok 14-flash-drawn: drawn: region 0,79-500,452: colours 107 hash 88958c2d rows 373 uniform 27 light 79-451 blue 136-423
    WAIT ok 16-text last = [click 2 Mar series 0]
    WAIT ok 18-text last = [click 4 May series 0]

### mochi / flash-app-clock — pass

    mochi card on http://192.168.1.245:8097/title/flash-clock: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    CHECK ok 11-flash-drawn: drawn: region 0,79-300,377: colours 1339 hash 4a492385 rows 298 uniform 28 light 211-212 blue 97-360
    WAIT ok 13-differs m
    WAIT ok 15-differs m
    CHECK ok 16-region-changed: region 0,79-300,377: colours 1348 hash 5a2db956 rows 298 uniform 28 light 211-212 blue 97-360 against the sample's hash fb04daa8

### mochi / flash-app-drums — pass

    mochi card on http://192.168.1.245:8097/title/drum-machine: connected at +1 s, load done at +8 s, 30 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,334-222,445: colours 1 hash a2e425f4 rows 111 uniform 111 light 334-444 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 8526 rms 1094 frames 397312 hz 520 env 3488,2434,1815,1645,1505,1171,799,474,372,185,154,160,92,56,32,28,19,14,12,8,7,8,7,6,7,7,8,42,1687,3290,5708,7020,5697,7249,7608,6851,8526,6652,5605,4701,3923,3595,3589,3961,4441,1326, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,334-222,445: colours 104 hash 8b560440 rows 111 uniform 37 light 371-444 blue none

### mochi / flash-app-form — pass

    mochi card on http://192.168.1.245:8097/title/website-viewer: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 0,79-640,557: colours 4096 hash c4460238 rows 478 uniform 0 light none blue none
    CHECK ok 15-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    CHECK ok 18-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,79-640,557: colours 4096 hash c4460238 rows 478 uniform 0 light none blue none
    CHECK ok 21-url: load done uri=http://192.168.1.245:8097/title/website-viewer

### mochi / flash-app-mp3 — pass

    mochi card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +3 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 191 frames 353280 hz 878 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,289,509,307,265,1131,1757,1746,1761,1203,1257,919,1023,1537,938,1155,820,804,959,1820,1196,1694,152,41, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mochi / flash-app-music-10min — pass

    mochi card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the 
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 550 readings over 598 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 21976: alive (state S, cpu ticks 7926 to 7962)
    CHECK ok 20-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3895,3895,3895,3895,3894,3893, the speaker amp on, the media volume 23

### mochi / flash-app-paint — pass

    mochi card on http://192.168.1.245:8097/title/poster-paint-party: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 10-rect m
    WAIT ok 11-still m
    WAIT ok 13-still m
    WAIT ok 20-differs m@480,320:150,40,270,90
    CHECK ok 21-region-changed: region 150,118-270,168: colours 84 hash 1c4fe5f3 rows 50 uniform 6 light 118-167 blue 123-154 against the sample's hash d0397bfa
    CHECK ok 22-region-equal: region 95,283-200,316: colours 11 hash c0bb1138 rows 33 uniform 21 light 283-315 blue none = the sample's hash

### mochi / flash-app-phonemic — pass

    mochi card on http://192.168.1.245:8097/title/phonemic-chart: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 0,79-654,648: colours 3877 hash 6f903e29 rows 569 uniform 0 light 112-630 blue none
    CHECK ok 15-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 18-sound-watched: sound at the output sink over the gesture: peak 7524 rms 213 frames 309248 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7524,2834,824,11,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 6688 rms 119 frames 309248 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,933,6688,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 24-sound-watched: sound at the output sink over the gesture: peak 1666 rms 132 frames 309248 hz 396 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1157,1666,1315,326,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 26-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mochi / flash-app-piano — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    WAIT ok 10-still m
    WAIT ok 12-still m
    CHECK ok 13-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 15-sound: sound at the output sink: peak 19426 rms 1983 frames 45056 hz 550 env 0,0,19426,12371,7372,3907, the speaker amp on, the media volume 23
    CHECK ok 17-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 19-sound: sound at the output sink: peak 12626 rms 1738 frames 45056 hz 498 env 0,0,12626,10337,4579,2168, the speaker amp on, the media volume 23

### mochi / flash-app-postcards — pass

    mochi card on http://192.168.1.245:8097/title/postcard-viewer: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 269,366-499,539: colours 285 hash d1228e80 rows 173 uniform 65 light 409-515 blue 469-514
    CHECK ok 14-flash-drawn: reported not drawn, as it should be: region 96,136-672,289: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    WAIT ok 17-differs m
    WAIT ok 18-still m
    CHECK ok 20-flash-drawn: drawn: region 96,136-672,289: colours 41 hash e4f86ded rows 153 uniform 42 light 213-222 blue none
    WAIT ok 23-differs m
    WAIT ok 24-still m
    CHECK ok 25-flash-drawn: reported not drawn, as it should be: region 96,136-672,289: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    CHECK ok 26-flash-drawn: drawn: region 269,366-499,539: colours 375 hash d5f4b703 rows 173 uniform 65 light 409-515 blue 469-514

### mochi / flash-video-bbb-512kb — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 15-rect m
    WAIT ok 16-content m
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 825 rms 152 frames 45056 hz 1902 env 310,540,666,574,710,825, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 0,79-426,317: 6.0 s, flips 208 (34.7/s), changes 133 (22.2/s), reads 209, distinct 134, spacing median 25 p90 41 max 114 ms (wanted 15..40/s)
    CHECK ok 20-quiet: no line zzzz-nothing for 14 s
    CHECK ok 21-flash-rate: content 0,79-426,317: 6.0 s, flips 231 (38.5/s), changes 144 (24.0/s), reads 232, distinct 145, spacing median 25 p90 34 max 70 ms (wanted 15..40/s)
    CHECK ok 22-flash-drawn: drawn: region 0,79-426,317: colours 4096 hash cd2264dd rows 238 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 1526: alive (state S, cpu ticks 4269 to 4482)

### mochi / flash-video-cartoon-badger-2 — pass

    mochi card on http://192.168.1.245:8097/title/badger-2: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,79-550,477: 6.0 s, flips 110 (18.3/s), changes 110 (18.3/s), reads 111, distinct 111, spacing median 48 p90 85 max 207 ms (wanted 13..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 32768 rms 12531 frames 45056 hz 89 env 32768,30754,32768,32768,32767,15562, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 10 s
    CHECK ok 19-flash-rate: content 0,79-550,477: 6.0 s, flips 122 (20.3/s), changes 122 (20.3/s), reads 123, distinct 123, spacing median 47 p90 63 max 98 ms (wanted 13..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,79-550,477: colours 4096 hash ea4c0242 rows 398 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 26709: alive (state R, cpu ticks 2870 to 3110)

### mochi / flash-video-cartoon-end-of-the-world — fail

    mochi card on http://192.168.1.245:8097/title/end-of-the-world: connected at +1 s, load done at +8 s, 30 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect m
    WAIT ok 16-content m
    WAIT ok 17-still m
    CHECK ok 18-flash-drawn: drawn: region 0,79-756,510: colours 169 hash f596d437 rows 431 uniform 0 light 79-509 blue none
    CHECK ok 19-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 21-quiet: no line zzzz-nothing for 3 s
    CHECK ok 22-flash-rate: content 0,79-756,510: 6.0 s, flips 139 (23.2/s), changes 139 (23.2/s), reads 140, distinct 140, spacing median 42 p90 49 max 124 ms (wanted 17..40/s)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 24-sound: sound at the output sink: peak 16257 rms 3179 frames 45056 hz 220 env 8919,10738,16257,8620,14000,6572, the speaker amp on, the media volume 23
    CHECK ok 25-quiet: no line zzzz-nothing for 10 s
    CHECK FAIL 26-flash-rate: content 0,79-756,510: 6.0 s, flips 41 (6.8/s), changes 15 (2.5/s), reads 42, distinct 15, spacing median 178 p90 192 max 201 ms (wanted 3..40/s)
    CHECK ok 27-flash-drawn: drawn: region 0,79-756,510: colours 406 hash 5227de98 rows 431 uniform 0 light 338-391 blue none
    CHECK ok 28-plugin: plugin-container 30297: alive (state R, cpu ticks 1043 to 1116)

### mochi / flash-video-cartoon-salad-fingers — pass

    mochi card on http://192.168.1.245:8097/title/salad-fingers: connected at +1 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,79-550,477: colours 107 hash cefc30fc rows 398 uniform 19 light 79-476 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,79-550,477: 6.0 s, flips 81 (13.5/s), changes 81 (13.5/s), reads 82, distinct 64, spacing median 73 p90 80 max 165 ms (wanted 9..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 14427 rms 2577 frames 45056 hz 386 env 12584,14323,14427,12659,2229,1607, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,79-550,477: 6.0 s, flips 79 (13.2/s), changes 77 (12.8/s), reads 81, distinct 60, spacing median 73 p90 79 max 208 ms (wanted 9..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,79-550,477: colours 148 hash 4d9d4351 rows 398 uniform 29 light 79-299 blue none
    CHECK ok 25-plugin: plugin-container 2475: alive (state R, cpu ticks 697 to 758)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 7 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=4.257 dropped=26 fps=22.321428571428573]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 705 frames 45056 hz 178 env 2065,2342,2795,2769,1990,1123, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=10.109]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=10.109]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 4231 rms 1144 frames 45056 hz 147 env 3734,4231,3237,3581,2885,2830, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=22.726]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=43.128 dropped=55 fps=25.236593059936908]
    CHECK ok 34-number: vseekms = 940 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.09 (wanted 37..46)
    CHECK ok 36-number: vtime = 46.001 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=106 fps=24.84472049689441 628 ms before]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 6872: alive (state S, cpu ticks 2452 to 2463)

### mochi / flash-video-flowplayer — pass

    mochi card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,79-478,507: 3.0 s, flips 41 (13.7/s), changes 41 (13.7/s), reads 43, distinct 42, spacing median 68 p90 80 max 438 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,79-478,507: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 68 p90 71 max 82 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,79-478,507: colours 2988 hash d472ceed rows 428 uniform 96 light 79-506 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    CHECK ok 24-plugin: plugin-container 12406: alive (state S, cpu ticks 778 to 791)

### mochi / flash-video-h264-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=1.28 dropped=0 fps=0]
    CHECK ok 19-flash-rate: content 40,119-440,417: 6.0 s, flips 117 (19.5/s), changes 96 (16.0/s), reads 119, distinct 94, spacing median 35 p90 108 max 247 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 90c42dba rows 298 uniform 0 light none blue 141-160
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3894,3896,3896,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 750cd163 rows 298 uniform 0 light none blue 161-180
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=65 fps=52.44755244755245 1120 ms before]
    CHECK ok 26-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 65 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 4fc72efd rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 16029: alive (state S, cpu ticks 1434 to 1445)

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 
    WAIT ok 15-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=3.605 dropped=1 fps=66.66666666666667]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 148 (24.7/s), changes 110 (18.3/s), reads 151, distinct 109, spacing median 25 p90 86 max 260 ms (wanted 13.4..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 3526 hash a340d6f3 rows 298 uniform 0 light none blue 119-416
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3896,3899,3894,3895,3894,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 3683 hash b06dc185 rows 298 uniform 0 light none blue 119-416
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.226 dropped=42 fps=54.74452554744526 1310 ms before]
    CHECK ok 25-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.226 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 42 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,119-440,417: colours 3901 hash f6aa14b7 rows 298 uniform 0 light none blue 119-416
    CHECK ok 29-plugin: plugin-container 19724: alive (state S, cpu ticks 1377 to 1388)

### mochi / flash-video-h264-480 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=2.691 dropped=5 fps=51.36986301369863]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 117 (19.5/s), changes 103 (17.2/s), reads 118, distinct 102, spacing median 38 p90 118 max 195 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 3174 hash 7c3c09d8 rows 298 uniform 0 light none blue 119-416
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3896,3894,3895,3894,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 3399 hash e6b2cafb rows 298 uniform 0 light none blue 119-416
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=53 fps=27.573529411764707 540 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 53 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,119-440,417: colours 3467 hash 88ef1992 rows 298 uniform 0 light none blue 119-416
    CHECK ok 29-plugin: plugin-container 23396: alive (state S, cpu ticks 1449 to 1459)

### mochi / flash-video-h264-mp4 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 6 content frames at +7 
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=1.7 dropped=4 fps=37.688442211055275]
    CHECK ok 16-flash-rate: content 40,119-440,417: 3.0 s, flips 117 (39.0/s), changes 76 (25.3/s), reads 119, distinct 76, spacing median 21 p90 36 max 244 ms (wanted 8.7..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash fe552c33 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.8 dropped=7 fps=64.93506493506493 196 ms before]
    CHECK ok 20-number: vendtime = 9.8 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 7 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 0c68fbcd rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 27064: alive (state S, cpu ticks 795 to 803)

### mochi / flash-video-mediaelement — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,79-640,437: 3.0 s, flips 100 (33.3/s), changes 67 (22.3/s), reads 100, distinct 68, spacing median 27 p90 43 max 176 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 30320: alive (state S, cpu ticks 919 to 926)

### mochi / flash-video-real-camtasia — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:object object
    WAIT ok 16-content sel:object object
    WAIT ok 17-still sel:object object
    WAIT ok 20-differs sel:object object
    CHECK ok 21-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 2524 rms 359 frames 45056 hz 475 env 113,86,1375,2524,1365,2396, the speaker amp on, the media volume 23
    CHECK ok 24-flash-drawn: drawn: region 201,244-756,593: colours 1428 hash 52611613 rows 349 uniform 0 light 244-586 blue none
    CHECK ok 25-plugin: plugin-container 1637: alive (state R, cpu ticks 1051 to 1356)

### mochi / flash-video-real-getty — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 24125 rms 6147 frames 45056 hz 259 env 314,11156,22182,24125,22936,16619, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 32,199-302,467: 5.0 s, flips 77 (15.4/s), changes 73 (14.6/s), reads 80, distinct 74, spacing median 51 p90 99 max 383 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 32,199-302,467: colours 4096 hash f33830a1 rows 268 uniform 33 light 199-466 blue none
    CHECK ok 21-flash-rate: content 32,199-302,467: 5.0 s, flips 95 (19.0/s), changes 95 (19.0/s), reads 96, distinct 96, spacing median 51 p90 72 max 109 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 5561: alive (state R, cpu ticks 977 to 1108)

### mochi / flash-video-real-jwplayer — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    WAIT ok 15-still sel:embed
    WAIT ok 18-differs sel:embed
    CHECK ok 19-flash-rate: content 22,533-338,779: 2.0 s, flips 39 (19.5/s), changes 39 (19.5/s), reads 40, distinct 40, spacing median 46 p90 65 max 118 ms (wanted 5..40/s)
    WAIT ok 20-still sel:embed
    CHECK ok 21-flash-drawn: drawn: region 22,533-338,779: colours 2984 hash 86fcde65 rows 246 uniform 0 light 533-778 blue none
    CHECK ok 22-plugin: plugin-container 11154: alive (state S, cpu ticks 418 to 434)

### mochi / flash-video-slow — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +8 s, 1
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 194-213
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 19-plugin: plugin-container 14852: alive (state S, cpu ticks 210 to 226)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.023]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.67 dropped=11 fps=24.691358024691358 1230 ms before]
    CHECK ok 24-number: vmaxgap = 17006 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.023 (wanted 3..16)
    CHECK ok 26-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 14852: alive (state S, cpu ticks 731 to 741)

### mochi / flash-video-spark-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +2 s, load done at +8 s, 5 content frames at +8
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=2.508 dropped=6 fps=24.834437086092716]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 137 (22.8/s), changes 137 (22.8/s), reads 138, distinct 138, spacing median 39 p90 57 max 190 ms (wanted 12.5..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 1c1383ef rows 298 uniform 0 light none blue 121-140
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3896,3895,3895,3894,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash d562d7db rows 298 uniform 0 light none blue 239-255
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=44 fps=23.88535031847134 1080 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 44 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 19218: alive (state S, cpu ticks 578 to 588)

### mochi / flash-video-spark-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +1 s, load done at +8 s, 9 content frames at +8
    WAIT ok 15-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=3.056 dropped=1 fps=24.8062015503876]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 139 (23.2/s), changes 139 (23.2/s), reads 141, distinct 140, spacing median 39 p90 65 max 356 ms (wanted 12.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash c21be3f4 rows 298 uniform 0 light none blue 187-199
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3894,3895,3895,3894,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 9b960e5d rows 298 uniform 0 light none blue 152-164
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=47 fps=24.922118380062305 1214 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 47 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 59fc9a0b rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 23016: alive (state S, cpu ticks 745 to 756)

### mochi / flash-video-spark-480 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-480.flv: connected at +1 s, load done at +8 s, 9 content frames at +8
    WAIT ok 15-text vmeta = [vmeta codec=2 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=3.605 dropped=1 fps=23.494860499265787]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 142 (23.7/s), changes 142 (23.7/s), reads 143, distinct 142, spacing median 40 p90 63 max 173 ms (wanted 11.7..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 3632 hash eca3ffd9 rows 298 uniform 0 light none blue 400-409
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3894,3894,3895,3894,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 3885 hash 5d5849fc rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.957 dropped=49 fps=24.429967426710096 950 ms before]
    CHECK ok 24-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 19.957 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 49 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 26955: alive (state S, cpu ticks 826 to 838)

### mochi / flash-video-spark-sheep — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/sheep-spark.flv: connected at +1 s, load done at +7 s, 11 content frames at +7 
    WAIT ok 15-text video = [video t=1.6 dropped=13 fps=20.27027027027027]
    CHECK ok 17-flash-rate: content 40,119-440,417: 4.0 s, flips 61 (15.2/s), changes 61 (15.2/s), reads 63, distinct 61, spacing median 52 p90 135 max 261 ms (wanted 6.9..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 387dcf96 rows 298 uniform 0 light 119-136 blue none
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 70252f20 rows 298 uniform 0 light 119-144 blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=8.803 after video t=8.542 dropped=88 fps=17.24137931034483 1402 ms before]
    CHECK ok 22-audio-watched: the audio watched: 7 readings over 6 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 8.542 (wanted 6.3..9.3)
    CHECK ok 24-number: venddropped = 88 (wanted 0..154)
    CHECK ok 25-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 70252f20 rows 298 uniform 0 light 119-144 blue none
    CHECK ok 26-plugin: plugin-container 30747: alive (state S, cpu ticks 326 to 337)

### mochi / flash-video-spark-small — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +8 s, 6 content frames at +8 s
    WAIT ok 13-text video = [video t=2.043 dropped=0 fps=14.0597539543058]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash c74f3853 rows 298 uniform 0 light 119-280 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,119-440,417: 10.0 s, flips 125 (12.5/s), changes 125 (12.5/s), reads 129, distinct 126, spacing median 79 p90 111 max 227 ms (wanted 7.8..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 3c8ed3f5 rows 298 uniform 0 light 199-358 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.628 dropped=17 fps=12.549019607843137 626 ms before]
    CHECK ok 20-audio-watched: the audio watched: 25 readings over 26 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.628 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 17 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b83d2678 rows 298 uniform 0 light 241-416 blue none
    CHECK ok 24-plugin: plugin-container 1973: alive (state S, cpu ticks 480 to 490)

### mochi / flash-video-vp6-176 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +1 s, load done at +8 s, 11 content fr
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=5.093 dropped=22 fps=24.115755627009648]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,119-440,417: 10.0 s, flips 236 (23.6/s), changes 236 (23.6/s), reads 238, distinct 235, spacing median 40 p90 56 max 214 ms (wanted 8.7..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash c1b04eb3 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=27.768]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=65.854 dropped=25 fps=24.72952086553323]
    CHECK ok 22-number: vtime = 66.873 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.831 dropped=59 fps=24.539877300613497 1100 ms before]
    CHECK ok 24-audio-watched: the audio watched: 101 readings over 109 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.831 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 6012: alive (state S, cpu ticks 2875 to 2886)

### mochi / flash-video-vp6-272 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 5 content 
    WAIT ok 10-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 11-text video = [video t=4.623 dropped=24 fps=24.311183144246353]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,119-440,417: 10.0 s, flips 232 (23.2/s), changes 231 (23.1/s), reads 234, distinct 232, spacing median 40 p90 55 max 207 ms (wanted 7.3..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 336 hash c0f7a7a8 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 40 t=28.499]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=44.982 dropped=40 fps=23.923444976076556]
    CHECK ok 22-number: vtime = 46.001 (wanted 38..58)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=102 fps=22.321428571428573 504 ms before]
    CHECK ok 24-audio-watched: the audio watched: 63 readings over 68 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 26-plugin: plugin-container 12150: alive (state S, cpu ticks 2586 to 2597)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 6 content frames at +8 s; 
    WAIT ok 16-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 17-text video = [video t=2.586 dropped=4 fps=19.20768307322929]
    CHECK ok 19-flash-rate: content 40,119-440,417: 5.0 s, flips 80 (16.0/s), changes 79 (15.8/s), reads 81, distinct 80, spacing median 55 p90 116 max 159 ms (wanted 9.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 1763 hash a98fe4aa rows 298 uniform 0 light none blue none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 1610 hash 6d7d02e6 rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=21 fps=15.79466929911155 1224 ms before]
    CHECK ok 24-audio-watched: the audio watched: 9 readings over 8 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 26-number: venddropped = 21 (wanted 0..125)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 16986: alive (state S, cpu ticks 578 to 588)

### mojo / flash-title-achievement-unlocked — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 14.2/s, p90 110 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 850 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-age-of-war — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.0/s; the bar 15.7 (nine tenths of the lower of 40 authored and the stock's 17.4)
    CHECK ok spacing: shown frames' p90 84 ms (at most 50, twice the authored period, or within a tenth of the stock's 78)
    CHECK ok baseline: content 17.0/s against the stored middle of 3 minutes, 16.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 84 ms against the stored middle 79 (over twice it and 20 ms, 178, fails)
    CHECK ok drawn: 2337 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-alien-hominid — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 20.2/s, p90 79 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1814 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bejeweled-2 — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 188 ms (at most 62, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bloons-td-5 — known

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 8.2/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 132 ms (at most 67, twice the authored period)
    CHECK ok baseline: content 8.2/s against the stored middle of 3 minutes, 8.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 132 ms against the stored middle 141 (over twice it and 20 ms, 302, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bloxorz — pass

    CHECK ok first-screen: the first screen 3.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 16.0/s, p90 127 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bubble-tanks-2 — pass

    CHECK ok first-screen: the first screen 0.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 31.2/s, p90 50 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-crimson-room — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 6.4/s; the bar 5.4 (nine tenths of the lower of 24 authored and the stock's 6.0)
    CHECK ok spacing: shown frames' p90 59 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against the stored middle of 3 minutes, 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 59 ms against the stored middle 65 (over twice it and 20 ms, 150, fails)
    CHECK ok drawn: 151 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-desktop-tower-defense — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 23.8/s; the bar 20.2 (nine tenths of the lower of 32 authored and the stock's 22.4)
    CHECK ok spacing: shown frames' p90 58 ms (at most 62, twice the authored period, or within a tenth of the stock's 57)
    CHECK ok baseline: content 23.8/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 58 ms against the stored middle 67 (over twice it and 20 ms, 154, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-duck-life-4 — limit

    CHECK ok first-screen: the first screen 4.6 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 44.1 (nine tenths of the lower of 49 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 967 ms (at most 41, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 249 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-effing-meteors — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 13.0/s; the bar 11.2 (nine tenths of the lower of 30 authored and the stock's 12.4)
    CHECK ok spacing: shown frames' p90 87 ms (at most 67, twice the authored period, or within a tenth of the stock's 100)
    CHECK ok baseline: content 13.0/s against the stored middle of 3 minutes, 13.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 87 ms against the stored middle 96 (over twice it and 20 ms, 212, fails)
    CHECK ok drawn: 2349 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-fancy-pants-1 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 17.0/s, p90 88 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1264 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-fantastic-contraption — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.6/s; the bar 8.5 (nine tenths of the lower of 30 authored and the software path's 9.4)
    CHECK ok spacing: shown frames' p90 56 ms (at most 67, twice the authored period, or within a tenth of the software path's 103)
    CHECK ok baseline: content 21.6/s against the stored middle of 3 minutes, 21.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 56 ms against the stored middle 63 (over twice it and 20 ms, 146, fails)
    CHECK ok drawn: 1437 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-fireboy-watergirl — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.8/s, p90 100 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1482 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-flight-of-the-hamsters — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 16.8/s; the bar 12.1 (nine tenths of the lower of 19 authored and the stock's 13.4)
    CHECK ok spacing: shown frames' p90 76 ms (at most 105, twice the authored period, or within a tenth of the stock's 108)
    CHECK ok baseline: content 16.8/s against the stored middle of 3 minutes, 16.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 76 ms against the stored middle 80 (over twice it and 20 ms, 180, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-gemcraft — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK FAIL rate: content 20.4/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 65 ms (at most 67, twice the authored period)
    CHECK ok baseline: content 20.4/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 65 ms against the stored middle 71 (over twice it and 20 ms, 162, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-happy-wheels-demo — pass

    CHECK ok first-screen: the first screen 7.5 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 15.6/s, p90 108 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 447 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-helicopter — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 24.8/s; the bar 20.9 (nine tenths of the lower of 30 authored and the stock's 23.2)
    CHECK ok spacing: shown frames' p90 50 ms (at most 67, twice the authored period, or within a tenth of the stock's 53)
    CHECK ok baseline: content 24.8/s against the stored middle of 3 minutes, 25.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 50 ms against the stored middle 48 (over twice it and 20 ms, 116, fails)
    CHECK ok drawn: 241 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-hobo-2 — pass

    CHECK ok first-screen: the first screen 0.4 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 8.4/s, p90 159 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 775 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-impossible-quiz — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 3.2/s; the bar 2.7 (nine tenths of the lower of 24 authored and the stock's 3.0)
    CHECK ok spacing: shown frames' p90 185 ms (at most 83, twice the authored period, or within a tenth of the stock's 634)
    CHECK ok baseline: content 3.2/s against the stored middle of 3 minutes, 3.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 185 ms against the stored middle 185 (over twice it and 20 ms, 390, fails)
    CHECK ok drawn: 110 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-indestructo-copter — fail

    CHECK ok first-screen: the first screen 5.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 12.0/s; the bar 12.2 (nine tenths of the lower of 25 authored and the stock's 13.6)
    CHECK FAIL spacing: shown frames' p90 109 ms (at most 80, twice the authored period, or within a tenth of the stock's 94)
    CHECK FAIL baseline: content 12.0/s against the stored middle of 3 minutes, 15.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 109 ms against the stored middle 93 (over twice it and 20 ms, 206, fails)
    CHECK ok drawn: 3543 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-learn-to-fly-3 — limit

    CHECK ok first-screen: the first screen 4.4 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 3.0/s; the bar 54.0 (nine tenths of the lower of 60 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 478 ms (at most 33, twice the authored period)
    CHECK ok baseline: content 3.0/s against the stored middle of 1 minutes, 1.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 478 ms against the stored middle 601 (over twice it and 20 ms, 1222, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-motherload — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 16.6/s, p90 94 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 3037 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-papas-burgeria — fail

    CHECK ok first-screen: the first screen 1.1 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 2.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8)
    CHECK FAIL spacing: shown frames' p90 178 ms (at most 67, twice the authored period, or within a tenth of the software path's 87)
    CHECK FAIL baseline: content 2.4/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK FAIL baseline-p90: shown frames' p90 178 ms against the stored middle 64 (over twice it and 20 ms, 148, fails)
    CHECK ok drawn: 4021 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-paper-airplane — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK ok rate: content 10.8/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 135 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK ok baseline: content 10.8/s against the stored middle of 5 minutes, 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 135 ms against the stored middle 157 (over twice it and 20 ms, 334, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-plants-vs-zombies — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 1.6/s; the bar 21.6 (nine tenths of the lower of 24 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 190 ms (at most 83, twice the authored period)
    CHECK ok baseline: content 1.6/s against the stored middle of 3 minutes, 1.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 190 ms against the stored middle 190 (over twice it and 20 ms, 400, fails)
    CHECK FAIL drawn: 7 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-qb-typing — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s, p90 201 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK FAIL drawn: 2 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-qwop — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 18.8/s, p90 76 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-raft-wars — pass

    CHECK ok first-screen: the first screen 0.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 16.4/s; the bar 14.8 (nine tenths of the lower of 35 authored and the stock's 16.4)
    CHECK ok spacing: shown frames' p90 63 ms (at most 57, twice the authored period, or within a tenth of the stock's 58)
    CHECK ok baseline: content 16.4/s against the stored middle of 3 minutes, 15.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 63 ms against the stored middle 65 (over twice it and 20 ms, 150, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-ragdoll-cannon-2 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 9.0/s; the bar 2.7 (nine tenths of the lower of 30 authored and the software path's 3.0)
    CHECK ok spacing: shown frames' p90 89 ms (at most 67, twice the authored period, or within a tenth of the software path's 95)
    CHECK ok baseline: content 9.0/s against the stored middle of 3 minutes, 9.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 89 ms against the stored middle 89 (over twice it and 20 ms, 198, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-red-ball-4-v3 — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    NOTE rate: 12.0/s, p90 123 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1040 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-robot-unicorn-attack — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 11.4/s, p90 112 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-run-3 — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s, p90 220 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK FAIL drawn: 2 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-samorost-intro — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 3 of 12 windows under input
    CHECK FAIL rate: content 19.2/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 65 ms (at most 80, twice the authored period)
    CHECK ok baseline: content 19.2/s against the stored middle of 3 minutes, 18.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 65 ms against the stored middle 79 (over twice it and 20 ms, 178, fails)
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-sas-zombie-assault — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 18.4/s, p90 64 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 359 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-super-mario-flash — pass

    CHECK ok first-screen: the first screen 1.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 13.2/s, p90 125 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1506 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-wonderputt — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 18.8/s; the bar 6.3 (nine tenths of the lower of 30 authored and the software path's 7.0)
    CHECK ok spacing: shown frames' p90 69 ms (at most 67, twice the authored period, or within a tenth of the software path's 289)
    CHECK ok baseline: content 18.8/s against the stored middle of 3 minutes, 19.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against the stored middle 75 (over twice it and 20 ms, 170, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-achievement-unlocked-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 16.0/s; the bar 12.6 (nine tenths of the lower of 30 authored and the software path's 14.0)
    CHECK ok spacing: shown frames' p90 91 ms (at most 67, twice the authored period, or within a tenth of the software path's 104)
    CHECK ok baseline: content 16.0/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 91 ms against the stored middle 88 (over twice it and 20 ms, 196, fails)
    CHECK ok drawn: 821 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-alien-hominid-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 19.8/s; the bar 17.3 (nine tenths of the lower of 24 authored and the software path's 19.2)
    CHECK ok spacing: shown frames' p90 84 ms (at most 83, twice the authored period, or within a tenth of the software path's 77)
    CHECK ok baseline: content 19.8/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 84 ms against the stored middle 83 (over twice it and 20 ms, 186, fails)
    CHECK ok drawn: 1071 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bloxorz-hw — pass

    CHECK ok first-screen: the first screen 4.6 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 23.0/s; the bar 12.1 (nine tenths of the lower of 36 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 63 ms (at most 56, twice the authored period, or within a tenth of the software path's 134)
    CHECK ok baseline: content 23.0/s against the stored middle of 3 minutes, 22.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 63 ms against the stored middle 76 (over twice it and 20 ms, 172, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bubble-tanks-2-hw — pass

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 34.4/s; the bar 16.6 (nine tenths of the lower of 55 authored and the software path's 18.4)
    CHECK ok spacing: shown frames' p90 44 ms (at most 36, twice the authored period, or within a tenth of the software path's 79)
    CHECK ok baseline: content 34.4/s against the stored middle of 3 minutes, 34.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 44 ms against the stored middle 44 (over twice it and 20 ms, 108, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-fancy-pants-1-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.4/s; the bar 13.7 (nine tenths of the lower of 60 authored and the software path's 15.2)
    CHECK ok spacing: shown frames' p90 63 ms (at most 33, twice the authored period, or within a tenth of the software path's 99)
    CHECK ok baseline: content 21.4/s against the stored middle of 3 minutes, 21.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 63 ms against the stored middle 62 (over twice it and 20 ms, 144, fails)
    CHECK ok drawn: 959 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-fireboy-watergirl-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.4/s; the bar 13.3 (nine tenths of the lower of 30 authored and the software path's 14.8)
    CHECK ok spacing: shown frames' p90 65 ms (at most 67, twice the authored period, or within a tenth of the software path's 97)
    CHECK ok baseline: content 20.4/s against the stored middle of 3 minutes, 20.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 65 ms against the stored middle 66 (over twice it and 20 ms, 152, fails)
    CHECK ok drawn: 1027 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-happy-wheels-demo-hw — fail

    CHECK FAIL first-screen: the first screen 12.4 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.0/s; the bar 13.0 (nine tenths of the lower of 30 authored and the software path's 14.4)
    CHECK ok spacing: shown frames' p90 71 ms (at most 67, twice the authored period, or within a tenth of the software path's 102)
    CHECK ok baseline: content 21.0/s against the stored middle of 3 minutes, 18.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 71 ms against the stored middle 73 (over twice it and 20 ms, 166, fails)
    CHECK ok drawn: 725 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-hobo-2-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 10.0/s; the bar 7.7 (nine tenths of the lower of 25 authored and the software path's 8.6)
    CHECK ok spacing: shown frames' p90 136 ms (at most 80, twice the authored period, or within a tenth of the software path's 157)
    CHECK ok baseline: content 10.0/s against the stored middle of 3 minutes, 10.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 136 ms against the stored middle 135 (over twice it and 20 ms, 290, fails)
    CHECK ok drawn: 437 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-motherload-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 24.6/s; the bar 13.0 (nine tenths of the lower of 42 authored and the software path's 14.4)
    CHECK ok spacing: shown frames' p90 62 ms (at most 48, twice the authored period, or within a tenth of the software path's 96)
    CHECK ok baseline: content 24.6/s against the stored middle of 3 minutes, 25.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 62 ms against the stored middle 58 (over twice it and 20 ms, 136, fails)
    CHECK ok drawn: 2377 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-qb-typing-hw — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s; no bar (a keys game, and the software path's minute is not in the baseline)
    CHECK FAIL spacing: shown frames' p90 190 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for the hardware keyboard's minutes
    CHECK FAIL drawn: 2 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-qwop-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.8/s; the bar 14.8 (nine tenths of the lower of 30 authored and the software path's 16.4)
    CHECK ok spacing: shown frames' p90 69 ms (at most 67, twice the authored period, or within a tenth of the software path's 92)
    CHECK ok baseline: content 21.8/s against the stored middle of 3 minutes, 21.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against the stored middle 70 (over twice it and 20 ms, 160, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-red-ball-4-v3-hw — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.2/s; the bar 12.1 (nine tenths of the lower of 30 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 79 ms (at most 67, twice the authored period, or within a tenth of the software path's 114)
    CHECK ok baseline: content 17.2/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 79 ms against the stored middle 80 (over twice it and 20 ms, 180, fails)
    CHECK ok drawn: 3386 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-robot-unicorn-attack-hw — pass

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 13.4/s; the bar 10.3 (nine tenths of the lower of 34 authored and the software path's 11.4)
    CHECK ok spacing: shown frames' p90 101 ms (at most 59, twice the authored period, or within a tenth of the software path's 131)
    CHECK ok baseline: content 13.4/s against the stored middle of 3 minutes, 13.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 101 ms against the stored middle 105 (over twice it and 20 ms, 230, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-run-3-hw — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    NOTE rate: 0.0/s; no bar (a keys game, and the software path's minute is not in the baseline)
    CHECK FAIL spacing: shown frames' p90 197 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for the hardware keyboard's minutes
    CHECK FAIL drawn: 1 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-sas-zombie-assault-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 20.4/s; the bar 11.5 (nine tenths of the lower of 40 authored and the software path's 12.8)
    CHECK ok spacing: shown frames' p90 57 ms (at most 50, twice the authored period, or within a tenth of the software path's 112)
    CHECK ok baseline: content 20.4/s against the stored lowest of 3 minutes, 19.4, their middle 22.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 57 ms against the stored middle 62 (over twice it and 20 ms, 144, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-super-mario-flash-hw — pass

    CHECK ok first-screen: the first screen 1.6 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 15.2/s; the bar 12.8 (nine tenths of the lower of 26 authored and the software path's 14.2)
    CHECK ok spacing: shown frames' p90 120 ms (at most 77, twice the authored period, or within a tenth of the software path's 119)
    CHECK ok baseline: content 15.2/s against the stored middle of 3 minutes, 15.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 120 ms against the stored middle 119 (over twice it and 20 ms, 258, fails)
    CHECK ok drawn: 1406 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-app-calculator — pass

    mojo card on http://192.168.1.245:8097/title/cyberchase-calculator: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 10-rect m
    WAIT ok 11-still m@550,550:165,99,397,155
    WAIT ok 13-still m@550,550:165,99,397,155
    WAIT ok 18-still m@550,550:165,99,397,155
    CHECK ok 20-region-changed: region 165,172-397,228: colours 131 hash 175995c6 rows 56 uniform 0 light none blue 174-227 against the sample's hash 44702382
    WAIT ok 23-still m@550,550:165,99,397,155
    CHECK ok 24-region-equal: region 165,172-397,228: colours 131 hash 44702382 rows 56 uniform 0 light none blue 174-227 = the sample's hash
    WAIT ok 32-still m@550,550:165,99,397,155
    CHECK ok 33-region-equal: region 165,172-397,228: colours 131 hash 175995c6 rows 56 uniform 0 light none blue 174-227 = the sample's hash

### mojo / flash-app-chart — pass

    mojo card on http://192.168.1.245:8097/title/yui-charts: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 12-rect m
    WAIT ok 13-text last = [ready]
    CHECK ok 14-flash-drawn: drawn: region 0,74-500,447: colours 107 hash 88958c2d rows 373 uniform 27 light 74-446 blue 131-418
    WAIT ok 16-text last = [click 2 Mar series 0]
    WAIT ok 18-text last = [click 4 May series 0]

### mojo / flash-app-clock — pass

    mojo card on http://192.168.1.245:8097/title/flash-clock: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 10-rect m
    CHECK ok 11-flash-drawn: drawn: region 0,74-300,372: colours 1338 hash 9e6506d1 rows 298 uniform 38 light 206-207 blue 92-355
    WAIT ok 13-differs m
    WAIT ok 15-differs m
    CHECK ok 16-region-changed: region 0,74-300,372: colours 1342 hash 364c2e9c rows 298 uniform 38 light 206-207 blue 92-355 against the sample's hash 5f223854

### mojo / flash-app-drums — pass

    mojo card on http://192.168.1.245:8097/title/drum-machine: connected at +1 s, load done at +7 s, 42 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,329-222,440: colours 1 hash a2e425f4 rows 111 uniform 111 light 329-439 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 7869 rms 1279 frames 397312 hz 949 env 7352,7124,3324,4639,4700,7869,5940,6071,7307,6182,5598,5963,7296,4921,3870,3856,1995,3312,3436,2841,2657,2410,3042,4129,4945,3864,3745,2990,3627,2523,1815,1694,1505,1171,837,570,372,181,185,160,92,69,53,28,20,17, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,329-222,440: colours 72 hash 244f02bb rows 111 uniform 37 light 366-439 blue none

### mojo / flash-app-form — pass

    mojo card on http://192.168.1.245:8097/title/website-viewer: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 0,74-640,552: colours 4096 hash e07ca3aa rows 478 uniform 0 light none blue none
    CHECK ok 15-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK ok 18-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-640,552: colours 4096 hash edc73612 rows 478 uniform 0 light none blue none
    CHECK ok 21-url: load done uri=http://192.168.1.245:8097/title/website-viewer

### mojo / flash-app-mp3 — pass

    mojo card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +1 s, load done at +7 s, 20 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 197 frames 353280 hz 329 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,289,502,509,265,1131,1757,1746,1761,1203,1257,919,1023,1537,1011,1155,750,820,959,1820,1196,1694,343,151,1127,504, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mojo / flash-app-music-10min — pass

    mojo card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the ex
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 550 readings over 598 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 4087: alive (state S, cpu ticks 8060 to 8099)
    CHECK ok 20-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3896,3894,3895,3895,3892, the speaker amp on, the media volume 23

### mojo / flash-app-paint — pass

    mojo card on http://192.168.1.245:8097/title/poster-paint-party: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 10-rect m
    WAIT ok 11-still m
    WAIT ok 13-still m
    WAIT ok 20-differs m@480,320:150,40,270,90
    CHECK ok 21-region-changed: region 150,113-270,163: colours 80 hash 2b889bad rows 50 uniform 8 light 113-162 blue 118-149 against the sample's hash 42ffb962
    CHECK ok 22-region-equal: region 95,278-200,311: colours 5 hash ab012dda rows 33 uniform 21 light 278-310 blue none = the sample's hash

### mojo / flash-app-phonemic — pass

    mojo card on http://192.168.1.245:8097/title/phonemic-chart: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 0,74-654,643: colours 3877 hash 6f903e29 rows 569 uniform 0 light 107-625 blue none
    CHECK ok 15-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 18-sound-watched: sound at the output sink over the gesture: peak 7524 rms 213 frames 309248 hz 860 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,17,7524,2834,824,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 6688 rms 119 frames 309248 hz 2064 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,640,6688,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 24-sound-watched: sound at the output sink over the gesture: peak 1666 rms 132 frames 309248 hz 267 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1666,1651,623,9,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, the speaker amp on, the media volume 23
    CHECK ok 26-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mojo / flash-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    WAIT ok 12-still m
    CHECK ok 13-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 15-sound: sound at the output sink: peak 19426 rms 1984 frames 45056 hz 547 env 0,0,19426,12371,7372,3902, the speaker amp on, the media volume 23
    CHECK ok 17-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 19-sound: sound at the output sink: peak 12626 rms 1716 frames 45056 hz 512 env 0,0,79,12626,4885,2727, the speaker amp on, the media volume 23

### mojo / flash-app-postcards — pass

    mojo card on http://192.168.1.245:8097/title/postcard-viewer: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 269,361-499,534: colours 256 hash 867ef417 rows 173 uniform 67 light 450-510 blue 404-509
    CHECK ok 14-flash-drawn: reported not drawn, as it should be: region 96,131-672,284: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    WAIT ok 17-differs m
    WAIT ok 18-still m
    CHECK ok 20-flash-drawn: drawn: region 96,131-672,284: colours 39 hash c7c1eefe rows 153 uniform 47 light 208-216 blue none
    WAIT ok 23-differs m
    WAIT ok 24-still m
    CHECK ok 25-flash-drawn: reported not drawn, as it should be: region 96,131-672,284: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    CHECK ok 26-flash-drawn: drawn: region 269,361-499,534: colours 301 hash 4e792a08 rows 173 uniform 67 light 450-510 blue 404-509

### mojo / flash-video-bbb-512kb — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 15-rect m
    WAIT ok 16-content m
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 520 rms 87 frames 45056 hz 1337 env 282,326,301,310,520,467, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 0,74-426,312: 6.0 s, flips 202 (33.7/s), changes 130 (21.7/s), reads 203, distinct 131, spacing median 25 p90 43 max 202 ms (wanted 15..40/s)
    CHECK ok 20-quiet: no line zzzz-nothing for 14 s
    CHECK ok 21-flash-rate: content 0,74-426,312: 6.0 s, flips 145 (24.2/s), changes 145 (24.2/s), reads 146, distinct 146, spacing median 42 p90 52 max 64 ms (wanted 15..40/s)
    CHECK ok 22-flash-drawn: drawn: region 0,74-426,312: colours 4096 hash 6d4b061f rows 238 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 16008: alive (state S, cpu ticks 3490 to 3654)

### mojo / flash-video-cartoon-badger-2 — pass

    mojo card on http://192.168.1.245:8097/title/badger-2: connected at +1 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,74-550,472: 6.0 s, flips 119 (19.8/s), changes 119 (19.8/s), reads 120, distinct 120, spacing median 47 p90 79 max 122 ms (wanted 13..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 32768 rms 12865 frames 45056 hz 67 env 32768,32767,32075,32768,32768,32768, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 10 s
    CHECK ok 19-flash-rate: content 0,74-550,472: 6.0 s, flips 118 (19.7/s), changes 118 (19.7/s), reads 119, distinct 119, spacing median 46 p90 78 max 112 ms (wanted 13..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,74-550,472: colours 4096 hash 397b9e64 rows 398 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 21499: alive (state R, cpu ticks 2878 to 3118)

### mojo / flash-video-cartoon-end-of-the-world — pass

    mojo card on http://192.168.1.245:8097/title/end-of-the-world: connected at +1 s, load done at +8 s, 22 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 18-rect m
    WAIT ok 19-content m
    WAIT ok 20-still m
    CHECK ok 21-flash-drawn: drawn: region 0,74-756,505: colours 169 hash f596d437 rows 431 uniform 0 light 74-504 blue none
    CHECK ok 22-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-quiet: no line zzzz-nothing for 3 s
    CHECK ok 25-flash-rate: content 0,74-756,505: 6.0 s, flips 130 (21.7/s), changes 130 (21.7/s), reads 132, distinct 131, spacing median 42 p90 52 max 287 ms (wanted 17..40/s)
    CHECK ok 26-audio: the movie's audio: open running audible
    CHECK ok 27-sound: sound at the output sink: peak 23408 rms 3723 frames 45056 hz 222 env 16257,8620,14000,7511,23408,4162, the speaker amp on, the media volume 23
    CHECK ok 28-quiet: no line zzzz-nothing for 10 s
    CHECK ok 29-flash-rate: content 0,74-756,505: 6.0 s, flips 62 (10.3/s), changes 40 (6.7/s), reads 65, distinct 23, spacing median 57 p90 191 max 241 ms (wanted 1..40/s)
    CHECK ok 30-flash-drawn: drawn: region 0,74-756,505: colours 229 hash 36d4ecd8 rows 431 uniform 87 light none blue 74-403
    CHECK ok 31-plugin: plugin-container 25036: alive (state S, cpu ticks 1060 to 1141)

### mojo / flash-video-cartoon-salad-fingers — pass

    mojo card on http://192.168.1.245:8097/title/salad-fingers: connected at +1 s, load done at +7 s, 18 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,74-550,472: colours 107 hash cefc30fc rows 398 uniform 19 light 74-471 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,74-550,472: 6.0 s, flips 82 (13.7/s), changes 82 (13.7/s), reads 83, distinct 64, spacing median 73 p90 80 max 156 ms (wanted 9..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 17548 rms 2428 frames 45056 hz 365 env 2229,17548,8659,13502,5501,2285, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,74-550,472: 6.0 s, flips 81 (13.5/s), changes 79 (13.2/s), reads 82, distinct 53, spacing median 73 p90 79 max 145 ms (wanted 9..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,74-550,472: colours 330 hash ae5e1f3d rows 398 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 29526: alive (state S, cpu ticks 738 to 802)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 9 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=4.806 dropped=24 fps=25.31645569620253]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 3872 rms 924 frames 45056 hz 305 env 2122,2858,3350,3872,3499,2980, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=11.493]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=11.493]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 6476 rms 1600 frames 45056 hz 92 env 6027,6341,5438,6476,4404,3251, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=23.823]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=45.27 dropped=61 fps=23.65930599369085]
    CHECK ok 34-number: vseekms = 114 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.25 (wanted 37..46)
    CHECK ok 36-number: vtime = 48.222 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.791 dropped=104 fps=19.559902200489 28 ms before]
    CHECK ok 38-number: vendtime = 86.791 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 1426: alive (state S, cpu ticks 2517 to 2527)

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 46 (15.3/s), changes 46 (15.3/s), reads 47, distinct 47, spacing median 67 p90 74 max 93 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,74-478,502: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 66 p90 79 max 116 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,74-478,502: colours 2576 hash 752608f8 rows 428 uniform 100 light 74-501 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 24-plugin: plugin-container 6723: alive (state S, cpu ticks 796 to 809)

### mojo / flash-video-h264-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +7 s, 10 content frames at +7 
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=3.344 dropped=3 fps=53.763440860215056]
    CHECK ok 19-flash-rate: content 40,114-440,412: 6.0 s, flips 146 (24.3/s), changes 109 (18.2/s), reads 147, distinct 110, spacing median 28 p90 83 max 183 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 8e4bdd38 rows 298 uniform 0 light none blue 336-355
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3894,3895,3895,3895,3895,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash c404abdb rows 298 uniform 0 light none blue none
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.592 dropped=53 fps=54.151624548736464 1214 ms before]
    CHECK ok 26-audio-watched: the audio watched: 12 readings over 12 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 19.592 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 53 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash bd1f2483 rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 10456: alive (state S, cpu ticks 1520 to 1531)

### mojo / flash-video-h264-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=4.441 dropped=5 fps=53.191489361702125]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 162 (27.0/s), changes 118 (19.7/s), reads 164, distinct 115, spacing median 26 p90 75 max 240 ms (wanted 13.4..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 3600 hash ecc45b38 rows 298 uniform 0 light none blue 114-411
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3895,3896,3896,3899,3894,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 3441 hash 267efe8b rows 298 uniform 0 light none blue 114-411
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=46 fps=59.7609561752988 1048 ms before]
    CHECK ok 25-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.853 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 46 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,114-440,412: colours 3829 hash 18d9735c rows 298 uniform 0 light none blue 114-411
    CHECK ok 29-plugin: plugin-container 14098: alive (state S, cpu ticks 1363 to 1374)

### mojo / flash-video-h264-480 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=3.422 dropped=3 fps=47.16981132075472]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 139 (23.2/s), changes 109 (18.2/s), reads 143, distinct 108, spacing median 30 p90 90 max 218 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 3098 hash f0e78b83 rows 298 uniform 0 light none blue 114-411
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3894,3896,3899,3894,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 3477 hash fe3111f3 rows 298 uniform 0 light none blue 114-411
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.67 dropped=58 fps=45.59270516717325 960 ms before]
    CHECK ok 25-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 58 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,114-440,412: colours 3445 hash 1c83b14b rows 298 uniform 0 light none blue 114-411
    CHECK ok 29-plugin: plugin-container 17685: alive (state S, cpu ticks 1465 to 1476)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 5 content frames at +7 s
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=3.267 dropped=13 fps=68.18181818181819]
    CHECK ok 16-flash-rate: content 40,114-440,412: 3.0 s, flips 125 (41.7/s), changes 69 (23.0/s), reads 126, distinct 69, spacing median 20 p90 35 max 111 ms (wanted 8.7..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.267 dropped=13 fps=57.69230769230769 832 ms before]
    CHECK ok 20-number: vendtime = 9.267 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 13 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 21316: alive (state S, cpu ticks 804 to 812)

### mojo / flash-video-mediaelement — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,74-640,432: 3.0 s, flips 107 (35.7/s), changes 61 (20.3/s), reads 108, distinct 62, spacing median 23 p90 46 max 103 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 24561: alive (state S, cpu ticks 1042 to 1050)

### mojo / flash-video-real-camtasia — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:object object
    WAIT ok 16-content sel:object object
    WAIT ok 17-still sel:object object
    WAIT ok 20-differs sel:object object
    CHECK ok 21-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 2524 rms 371 frames 45056 hz 454 env 113,86,1375,2524,2396,1606, the speaker amp on, the media volume 23
    CHECK ok 24-flash-drawn: drawn: region 201,239-756,588: colours 1429 hash 80163cb8 rows 349 uniform 0 light 239-581 blue none
    CHECK ok 25-plugin: plugin-container 28241: alive (state R, cpu ticks 1070 to 1381)

### mojo / flash-video-real-getty — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +5 s, 3 content frames at +5 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 24125 rms 6658 frames 45056 hz 258 env 11156,22182,24125,22936,21982,4307, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,193-302,460: 5.0 s, flips 88 (17.6/s), changes 82 (16.4/s), reads 89, distinct 83, spacing median 50 p90 77 max 152 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,193-302,460: colours 4096 hash 1cfc9692 rows 267 uniform 33 light 193-459 blue 426-426
    CHECK ok 21-flash-rate: content 34,193-302,460: 5.0 s, flips 95 (19.0/s), changes 91 (18.2/s), reads 97, distinct 92, spacing median 47 p90 71 max 215 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 32049: alive (state S, cpu ticks 1061 to 1189)

### mojo / flash-video-real-jwplayer — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +5 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    WAIT ok 15-still sel:embed
    WAIT ok 18-differs sel:embed
    CHECK ok 19-flash-rate: content 22,524-335,769: 2.0 s, flips 38 (19.0/s), changes 38 (19.0/s), reads 39, distinct 39, spacing median 47 p90 78 max 114 ms (wanted 5..40/s)
    WAIT ok 20-still sel:embed
    CHECK ok 21-flash-drawn: drawn: region 22,524-335,769: colours 2941 hash de76e154 rows 245 uniform 0 light 524-768 blue none
    CHECK ok 22-plugin: plugin-container 5445: alive (state S, cpu ticks 431 to 447)

### mojo / flash-video-slow — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +7 s, 8 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 189-208
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=3.892]
    CHECK ok 19-plugin: plugin-container 9421: alive (state S, cpu ticks 204 to 221)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=3.892]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=7 fps=24.539877300613497 930 ms before]
    CHECK ok 24-number: vmaxgap = 16660 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 3.892 (wanted 3..16)
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 9421: alive (state S, cpu ticks 718 to 728)

### mojo / flash-video-spark-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=2.691 dropped=0 fps=24.922118380062305]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 133 (22.2/s), changes 133 (22.2/s), reads 136, distinct 134, spacing median 41 p90 57 max 215 ms (wanted 12.5..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash ebfef946 rows 298 uniform 0 light none blue 144-163
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3895 rms 2750 frames 45056 hz 440 env 3895,3895,3895,3894,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 250ff991 rows 298 uniform 0 light none blue 196-215
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=43 fps=24.72952086553323 386 ms before]
    CHECK ok 24-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 43 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 13798: alive (state S, cpu ticks 574 to 585)

### mojo / flash-video-spark-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +7 s, 3 content frames at +7 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 16-text video = [video t=3.605 dropped=24 fps=24.096385542168676]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 128 (21.3/s), changes 128 (21.3/s), reads 131, distinct 128, spacing median 39 p90 64 max 308 ms (wanted 12.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 8d81088a rows 298 uniform 0 light none blue 272-284
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3899,3894,3895,3894,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 3952 hash 47f9809d rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=73 fps=25.356576862123614 566 ms before]
    CHECK ok 24-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 73 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 17604: alive (state S, cpu ticks 672 to 683)

### mojo / flash-video-spark-480 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-480.flv: connected at +2 s, load done at +7 s, 6 content frames at +7 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=2.873 dropped=1 fps=24.8062015503876]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 141 (23.5/s), changes 141 (23.5/s), reads 142, distinct 142, spacing median 40 p90 57 max 177 ms (wanted 11.7..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 3786 hash d3007a28 rows 298 uniform 0 light none blue 327-336
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3896,3897,3894,3894,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 3799 hash ec77e1ed rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=53 fps=23.696682464454977 146 ms before]
    CHECK ok 24-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-number: venddropped = 53 (wanted 0..288)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 21202: alive (state S, cpu ticks 841 to 853)

### mojo / flash-video-spark-sheep — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/sheep-spark.flv: connected at +1 s, load done at +7 s, 11 content frames at +7 s
    WAIT ok 15-text video = [video t=2.586 dropped=17 fps=19.893899204244033]
    CHECK ok 17-flash-rate: content 40,114-440,412: 4.0 s, flips 66 (16.5/s), changes 62 (15.5/s), reads 67, distinct 63, spacing median 50 p90 123 max 186 ms (wanted 6.9..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70252f20 rows 298 uniform 0 light 114-139 blue none
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 7f2a41df rows 298 uniform 0 light 114-139 blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=8.725 after video t=8.15 dropped=88 fps=17.448200654307524 1128 ms before]
    CHECK ok 22-audio-watched: the audio watched: 8 readings over 7 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 8.15 (wanted 6.3..9.3)
    CHECK ok 24-number: venddropped = 88 (wanted 0..154)
    CHECK ok 25-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70252f20 rows 298 uniform 0 light 114-139 blue none
    CHECK ok 26-plugin: plugin-container 25009: alive (state S, cpu ticks 343 to 353)

### mojo / flash-video-spark-small — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +7 s, 14 content frames at +7 s
    WAIT ok 13-text video = [video t=2.6 dropped=2 fps=13.168724279835391]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b01a26d6 rows 298 uniform 0 light 114-130 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,114-440,412: 10.0 s, flips 120 (12.0/s), changes 120 (12.0/s), reads 125, distinct 121, spacing median 81 p90 119 max 284 ms (wanted 7.8..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 8d63cc61 rows 298 uniform 0 light 131-230 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.628 dropped=16 fps=12.307692307692308 380 ms before]
    CHECK ok 20-audio-watched: the audio watched: 24 readings over 24 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.628 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 16 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b83d2678 rows 298 uniform 0 light 236-411 blue none
    CHECK ok 24-plugin: plugin-container 28552: alive (state S, cpu ticks 471 to 481)

### mojo / flash-video-vp6-176 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +1 s, load done at +7 s, 8 content fram
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=5.459 dropped=14 fps=23.880597014925375]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,114-440,412: 10.0 s, flips 232 (23.2/s), changes 232 (23.2/s), reads 233, distinct 233, spacing median 39 p90 59 max 141 ms (wanted 8.7..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash d8d6cc3b rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=28.969]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=68.075 dropped=17 fps=23.88535031847134]
    CHECK ok 22-number: vtime = 69.093 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.831 dropped=67 fps=24.427480916030536 1064 ms before]
    CHECK ok 24-audio-watched: the audio watched: 103 readings over 112 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.831 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 348: alive (state S, cpu ticks 2934 to 2944)

### mojo / flash-video-vp6-272 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 8 content f
    WAIT ok 10-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 11-text video = [video t=5.564 dropped=20 fps=23.952095808383234]
    WAIT ok 13-content m
    CHECK ok 14-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,114-440,412: 10.0 s, flips 222 (22.2/s), changes 221 (22.1/s), reads 226, distinct 222, spacing median 39 p90 65 max 302 ms (wanted 7.3..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b8e215cb rows 298 uniform 0 light none blue 345-371
    WAIT ok 19-text vctl = [vctl seek 40 t=29.44]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=45.531 dropped=28 fps=24.193548387096776]
    CHECK ok 22-number: vtime = 47.49 (wanted 38..58)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.413 dropped=84 fps=25.078369905956112 1510 ms before]
    CHECK ok 24-audio-watched: the audio watched: 63 readings over 68 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 86.413 (wanted 84.3..87.3)
    CHECK ok 26-plugin: plugin-container 6521: alive (state S, cpu ticks 2644 to 2654)

### mojo / flash-video-vp6a — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 12 content frames at +8 s; 
    WAIT ok 16-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 17-text video = [video t=4.545 dropped=0 fps=14.925373134328359]
    CHECK ok 19-flash-rate: content 40,114-440,412: 5.0 s, flips 71 (14.2/s), changes 67 (13.4/s), reads 75, distinct 67, spacing median 54 p90 143 max 259 ms (wanted 9.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 1625 hash 231b5cb0 rows 298 uniform 0 light none blue none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.818 dropped=14 fps=15.36983669548511 954 ms before]
    CHECK ok 24-audio-watched: the audio watched: 10 readings over 9 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 13.818 (wanted 11.5..14.5)
    CHECK ok 26-number: venddropped = 14 (wanted 0..125)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 11516: alive (state S, cpu ticks 593 to 603)

