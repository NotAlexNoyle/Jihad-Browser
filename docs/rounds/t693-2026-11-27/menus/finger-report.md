# Finger suite report — 2026-11-29T15:54:06

Shells: enyo, mochi, mojo. Scripts: 6. 1983 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/enyo-image-menu-address-menu_-screen.jpg, kept/enyo-image-menu-address-word_-screen.jpg, kept/enyo-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| enyo | image-menu-copy | **fail** | 3 ok, 4 failed | CHECK FAIL 28-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 29-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 30-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound / CHECK FAIL 3; frames: kept/enyo-image-menu-copy-menu_-screen.jpg, kept/enyo-image-menu-copy-word_-screen.jpg, kept/enyo-image-menu-copy-rich-menu_-screen.jpg, kept/enyo-image-menu-copy-28-wait-line_.jpg, kept/enyo-image-menu-copy-29-wait-text_.jpg, kept/enyo-image-menu-copy-30-wait-text_.jpg, kept/enyo-image-menu-copy-pasted_-screen.jpg, kept/enyo-image-menu-copy-37-wait-text_.jpg | cavekit-image-menu.md R2 |
| enyo | image-menu-fail | **pass** | 17 ok, 0 failed | image mounts: 3 of 3 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos kept: 45 names at the top of the media storage; frames: kept/enyo-image-menu-fail-gone-word_-screen.jpg, kept/enyo-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/enyo-image-menu-linked-linked-menu_-screen.jpg, kept/enyo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-page-hold | **fail** | 13 ok, 3 failed | CHECK FAIL 22-region-equal: region 0,100-756,600: colours 3469 hash d961a133 rows 500 uniform 350 light 100-599 blue none, the sample's hash d531e705 / CHECK FAIL 32-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound / CHECK FAIL 33-clipboard: the system clipboar; frames: kept/enyo-image-menu-page-hold-handled_-screen.jpg, kept/enyo-image-menu-page-hold-22-region-equal_.jpg, kept/enyo-image-menu-page-hold-heard-menu_-screen.jpg, kept/enyo-image-menu-page-hold-32-wait-line_.jpg, kept/enyo-image-menu-page-hold-33-clipboard_.jpg, kept/enyo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-photos | **pass** | 7 ok, 0 failed | photos kept: 42 names at the top of the media storage; frames: kept/enyo-image-menu-photos-menu_-screen.jpg, kept/enyo-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mochi-image-menu-address-menu_-screen.jpg, kept/mochi-image-menu-address-word_-screen.jpg, kept/mochi-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| mochi | image-menu-copy | **fail** | 6 ok, 1 failed | CHECK FAIL 37-wait-text: richstate never read rich imgs=1 text=11 plain=0 within the bound; frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg, kept/mochi-image-menu-copy-37-wait-text_.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-fail | **pass** | 17 ok, 0 failed | image mounts: 3 of 3 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos kept: 44 names at the top of the media storage; frames: kept/mochi-image-menu-fail-gone-word_-screen.jpg, kept/mochi-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mochi-image-menu-linked-linked-menu_-screen.jpg, kept/mochi-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-page-hold | **fail** | 14 ok, 2 failed | CHECK FAIL 32-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound / CHECK FAIL 33-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]; frames: kept/mochi-image-menu-page-hold-handled_-screen.jpg, kept/mochi-image-menu-page-hold-heard-menu_-screen.jpg, kept/mochi-image-menu-page-hold-32-wait-line_.jpg, kept/mochi-image-menu-page-hold-33-clipboard_.jpg, kept/mochi-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-photos | **pass** | 7 ok, 0 failed | photos kept: 42 names at the top of the media storage; frames: kept/mochi-image-menu-photos-menu_-screen.jpg, kept/mochi-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mojo-image-menu-address-menu_-screen.jpg, kept/mojo-image-menu-address-word_-screen.jpg, kept/mojo-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| mojo | image-menu-copy | **fail** | 3 ok, 4 failed | CHECK FAIL 28-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 29-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 30-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound / CHECK FAIL 3; frames: kept/mojo-image-menu-copy-menu_-screen.jpg, kept/mojo-image-menu-copy-word_-screen.jpg, kept/mojo-image-menu-copy-rich-menu_-screen.jpg, kept/mojo-image-menu-copy-28-wait-line_.jpg, kept/mojo-image-menu-copy-29-wait-text_.jpg, kept/mojo-image-menu-copy-30-wait-text_.jpg, kept/mojo-image-menu-copy-pasted_-screen.jpg, kept/mojo-image-menu-copy-37-wait-text_.jpg | cavekit-image-menu.md R2 |
| mojo | image-menu-fail | **pass** | 17 ok, 0 failed | image mounts: 3 of 3 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos kept: 44 names at the top of the media storage; frames: kept/mojo-image-menu-fail-gone-word_-screen.jpg, kept/mojo-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mojo-image-menu-linked-linked-menu_-screen.jpg, kept/mojo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-page-hold | **fail** | 13 ok, 3 failed | CHECK FAIL 22-region-equal: region 0,100-756,600: colours 3484 hash 21e7257b rows 500 uniform 350 light 100-599 blue none, the sample's hash 4c40be6d / CHECK FAIL 32-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound / CHECK FAIL 33-clipboard: the system clipboar; frames: kept/mojo-image-menu-page-hold-handled_-screen.jpg, kept/mojo-image-menu-page-hold-22-region-equal_.jpg, kept/mojo-image-menu-page-hold-heard-menu_-screen.jpg, kept/mojo-image-menu-page-hold-32-wait-line_.jpg, kept/mojo-image-menu-page-hold-33-clipboard_.jpg, kept/mojo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-photos | **fail** | 5 ok, 2 failed | photos kept: 42 names at the top of the media storage; frames: kept/mojo-image-menu-photos-menu_-screen.jpg, kept/mojo-image-menu-photos-word_-screen.jpg, kept/mojo-image-menu-photos-21-photos_.jpg, kept/mojo-image-menu-photos-27-photos_.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (17382/939852043) jihad (start) running, process 31386
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (17393/446560336) jihad-mochi (start) running, process 23936
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (17398/663383003) jihad-mojo (start) running, process 18415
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

### enyo / image-menu-address — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=5: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### enyo / image-menu-copy — fail

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    CHECK FAIL 28-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 29-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 30-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound
    CHECK FAIL 37-wait-text: richstate never read rich imgs=1 text=11 plain=0 within the bound

### enyo / image-menu-fail — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +3 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 15-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 18-no-file: no file /media/internal/jihad-fl-mounts/full/*
    WAIT ok 20-line: [jihad-bs] saveImage q=-1: not begun (the storage is full)
    WAIT ok 22-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 24-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 25-launch: load done
    WAIT ok 26-text note = [gone: the blob's address revoked]
    WAIT ok 30-line: [jihad-bs] saveImage q=1: not begun (the image is no longer available)
    CHECK ok 32-no-file: no file /media/internal/image*.png
    WAIT ok 33-launch: load done
    WAIT ok 34-text state = [loaded]
    WAIT ok 38-line: [jihad-bs] saveImage q=3: saved (215 bytes) in the folder asked, shown, a name of 16 characters, for the wallpaper
    WAIT ok 39-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 41-wallpaper-kept: the wallpaper is still 19.jpg
    CHECK ok 42-no-file: no file /media/internal/.jihad-scratch/*
    WAIT ok 44-line: [jihad-bs] inject imageinfo 120 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1

### enyo / image-menu-linked — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### enyo / image-menu-page-hold — fail

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +2 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 20-text note = [handled contextmenu=1]
    CHECK FAIL 22-region-equal: region 0,100-756,600: colours 3469 hash d961a133 rows 500 uniform 350 light 100-599 blue none, the sample's hash d531e705
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the image
    WAIT ok 28-text note = [heard contextmenu=1]
    CHECK FAIL 32-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound
    CHECK FAIL 33-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 34-launch: load done
    WAIT ok 35-text state = [loaded]
    WAIT ok 38-text note = [synth running]
    CHECK ok 39-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 40-region-equal: region 0,100-756,600: colours 3469 hash d961a133 rows 500 uniform 350 light 100-599 blue none = the sample's hash
    CHECK ok 42-clipboard: the system clipboard holds [before-the-script]

### enyo / image-menu-photos — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +7 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### mochi / image-menu-address — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=5: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### mochi / image-menu-copy — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 28-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 29-text paste = [paste files=1 type=image/png]
    WAIT ok 30-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK FAIL 37-wait-text: richstate never read rich imgs=1 text=11 plain=0 within the bound

### mochi / image-menu-fail — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 15-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 18-no-file: no file /media/internal/jihad-fl-mounts/full/*
    WAIT ok 20-line: [jihad-bs] saveImage q=-1: not begun (the storage is full)
    WAIT ok 22-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 24-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 25-launch: load done
    WAIT ok 26-text note = [gone: the blob's address revoked]
    WAIT ok 30-line: [jihad-bs] saveImage q=1: not begun (the image is no longer available)
    CHECK ok 32-no-file: no file /media/internal/image*.png
    WAIT ok 33-launch: load done
    WAIT ok 34-text state = [loaded]
    WAIT ok 38-line: [jihad-bs] saveImage q=3: saved (215 bytes) in the folder asked, shown, a name of 16 characters, for the wallpaper
    WAIT ok 39-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 41-wallpaper-kept: the wallpaper is still 19.jpg
    CHECK ok 42-no-file: no file /media/internal/.jihad-scratch/*
    WAIT ok 44-line: [jihad-bs] inject imageinfo 120 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1

### mochi / image-menu-linked — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mochi / image-menu-page-hold — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 20-text note = [handled contextmenu=1]
    CHECK ok 22-region-equal: region 0,100-756,600: colours 3476 hash d8263b45 rows 500 uniform 350 light 100-599 blue none = the sample's hash
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the image
    WAIT ok 28-text note = [heard contextmenu=1]
    CHECK FAIL 32-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound
    CHECK FAIL 33-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 34-launch: load done
    WAIT ok 35-text state = [loaded]
    WAIT ok 38-text note = [synth running]
    CHECK ok 39-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 40-region-equal: region 0,100-756,600: colours 3476 hash d8263b45 rows 500 uniform 350 light 100-599 blue none = the sample's hash
    CHECK ok 42-clipboard: the system clipboard holds [before-the-script]

### mochi / image-menu-photos — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### mojo / image-menu-address — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +1 s, load done at +7 s, 14 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=7: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=11: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### mojo / image-menu-copy — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=3: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    CHECK FAIL 28-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 29-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 30-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound
    CHECK FAIL 37-wait-text: richstate never read rich imgs=1 text=11 plain=0 within the bound

### mojo / image-menu-fail — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +6 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 15-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 18-no-file: no file /media/internal/jihad-fl-mounts/full/*
    WAIT ok 20-line: [jihad-bs] saveImage q=-1: not begun (the storage is full)
    WAIT ok 22-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 24-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 25-launch: load done
    WAIT ok 26-text note = [gone: the blob's address revoked]
    WAIT ok 30-line: [jihad-bs] saveImage q=3: not begun (the image is no longer available)
    CHECK ok 32-no-file: no file /media/internal/image*.png
    WAIT ok 33-launch: load done
    WAIT ok 34-text state = [loaded]
    WAIT ok 38-line: [jihad-bs] saveImage q=7: saved (215 bytes) in the folder asked, shown, a name of 16 characters, for the wallpaper
    WAIT ok 39-line: [jihad-bs] saveImage q=8: the wallpaper's scratch file removed
    CHECK ok 41-wallpaper-kept: the wallpaper is still 19.jpg
    CHECK ok 42-no-file: no file /media/internal/.jihad-scratch/*
    WAIT ok 44-line: [jihad-bs] inject imageinfo 120 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1

### mojo / image-menu-linked — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=3: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mojo / image-menu-page-hold — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +6 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 20-text note = [handled contextmenu=1]
    CHECK FAIL 22-region-equal: region 0,100-756,600: colours 3484 hash 21e7257b rows 500 uniform 350 light 100-599 blue none, the sample's hash 4c40be6d
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the image
    WAIT ok 28-text note = [heard contextmenu=1]
    CHECK FAIL 32-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound
    CHECK FAIL 33-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 34-launch: load done
    WAIT ok 35-text state = [loaded]
    WAIT ok 38-text note = [synth running]
    CHECK ok 39-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 40-region-equal: region 0,100-756,600: colours 3484 hash 21e7257b rows 500 uniform 350 light 100-599 blue none = the sample's hash
    CHECK ok 42-clipboard: the system clipboard holds [before-the-script]

### mojo / image-menu-photos — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 21-photos: the media index does not list /media/internal/jihad-wallpaper-earth.jpg after 90 s: {"returnValue":true,"results":[]}
    WAIT ok 25-line: [jihad-bs] saveImage q=7: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 27-photos: the media index does not list /media/internal/jihad-wallpaper-earth-2.jpg after 90 s: {"returnValue":true,"results":[]}

