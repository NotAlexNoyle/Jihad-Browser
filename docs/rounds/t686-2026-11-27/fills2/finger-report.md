# Finger suite report — 2026-11-28T08:38:19

Shells: enyo, mochi, mojo. Scripts: 6. 1535 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/enyo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-wallpaper | **pass** | 3 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-menu_-screen.jpg, kept/enyo-image-menu-wallpaper-cardview_-screen.jpg, kept/enyo-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| enyo | site-forms-offer-close | **pass** | 31 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| enyo | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R2 |
| enyo | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| enyo | site-logins-several | **pass** | 23 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-several-offered_.jpg | cavekit-login-autofill.md R2 |
| mochi | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mochi-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-wallpaper | **pass** | 3 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-menu_-screen.jpg, kept/mochi-image-menu-wallpaper-cardview_-screen.jpg, kept/mochi-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | site-forms-offer-close | **pass** | 31 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| mochi | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R2 |
| mochi | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| mochi | site-logins-several | **pass** | 23 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-several-offered_.jpg | cavekit-login-autofill.md R2 |
| mojo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mojo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-wallpaper | **pass** | 3 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-menu_-screen.jpg, kept/mojo-image-menu-wallpaper-cardview_-screen.jpg, kept/mojo-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | site-forms-offer-close | **pass** | 31 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| mojo | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R2 |
| mojo | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| mojo | site-logins-several | **pass** | 23 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-several-offered_.jpg | cavekit-login-autofill.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (04863/737582320) jihad (start) running, process 10681
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (04868/533655800) jihad-mochi (start) running, process 4032
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (04874/902396244) jihad-mojo (start) running, process 30155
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / image-menu-daemon — pass

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### enyo / image-menu-wallpaper — pass

    enyo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth.jpg

### enyo / site-forms-offer-close — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +1 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-rect q
    WAIT ok 17-text sent = [sent xa]
    WAIT ok 20-text sent = [sent xb]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect solo
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field (over it: more room there)
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (enter)
    CHECK ok 30-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=6
    WAIT ok 31-launch: load done
    WAIT ok 32-rect q
    CHECK ok 35-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a press elsewhere)
    CHECK ok 42-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (blur)
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 51-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (resize)
    WAIT ok 56-launch: load done
    WAIT ok 57-rect q
    CHECK ok 59-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 66-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 67-text state = [city=(empty) q=webos card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 68-text: sent = [-]
    CHECK ok 69-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5
    WAIT ok 72-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 75-text state = [city=(empty) q=we card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 76-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5

### enyo / site-logins-late — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent lateuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready late]
    WAIT ok 22-text state = [form added]
    WAIT ok 23-text fill = [user=lateuser pass=set]
    WAIT ok 24-launch: load done
    WAIT ok 25-text logins = [Logins192.168.1.245:8077lateuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-pwonly — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent pwuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready pwonly]
    WAIT ok 22-text fill = [user=(none) pass=(empty)]
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field, 1 of them saved logins
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 30-text fill = [user=(none) pass=set]
    WAIT ok 31-launch: load done
    WAIT ok 32-text logins = [Logins192.168.1.245:8077pwuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 35-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-several — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=alphauser pass=alpha1pass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / image-menu-daemon — pass

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +2 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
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

### mochi / image-menu-wallpaper — pass

    mochi card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth.jpg

### mochi / site-forms-offer-close — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 14-rect q
    WAIT ok 17-text sent = [sent xa]
    WAIT ok 20-text sent = [sent xb]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect solo
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field (over it: more room there)
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (enter)
    CHECK ok 30-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=6
    WAIT ok 31-launch: load done
    WAIT ok 32-rect q
    CHECK ok 35-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a press elsewhere)
    CHECK ok 42-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (blur)
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 51-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (resize)
    WAIT ok 56-launch: load done
    WAIT ok 57-rect q
    CHECK ok 59-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 66-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 67-text state = [city=(empty) q=webos card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 68-text: sent = [-]
    CHECK ok 69-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5
    WAIT ok 72-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 75-text state = [city=(empty) q=we card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 76-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5

### mochi / site-logins-late — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent lateuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready late]
    WAIT ok 22-text state = [form added]
    WAIT ok 23-text fill = [user=lateuser pass=set]
    WAIT ok 24-launch: load done
    WAIT ok 25-text logins = [Logins192.168.1.245:8077lateuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-pwonly — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent pwuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready pwonly]
    WAIT ok 22-text fill = [user=(none) pass=(empty)]
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field, 1 of them saved logins
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 30-text fill = [user=(none) pass=set]
    WAIT ok 31-launch: load done
    WAIT ok 32-text logins = [Logins192.168.1.245:8077pwuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 35-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-several — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=alphauser pass=alpha1pass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / image-menu-daemon — pass

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### mojo / image-menu-wallpaper — pass

    mojo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth.jpg

### mojo / site-forms-offer-close — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-rect q
    WAIT ok 17-text sent = [sent xa]
    WAIT ok 20-text sent = [sent xb]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect solo
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field (over it: more room there)
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (enter)
    CHECK ok 30-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=6
    WAIT ok 31-launch: load done
    WAIT ok 32-rect q
    CHECK ok 35-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a press elsewhere)
    CHECK ok 42-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (blur)
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 51-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (resize)
    WAIT ok 56-launch: load done
    WAIT ok 57-rect q
    CHECK ok 59-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 66-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 67-text state = [city=(empty) q=webos card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 68-text: sent = [-]
    CHECK ok 69-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5
    WAIT ok 72-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 75-text state = [city=(empty) q=we card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 76-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5

### mojo / site-logins-late — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent lateuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready late]
    WAIT ok 22-text state = [form added]
    WAIT ok 23-text fill = [user=lateuser pass=set]
    WAIT ok 24-launch: load done
    WAIT ok 25-text logins = [Logins192.168.1.245:8077lateuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-pwonly — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent pwuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready pwonly]
    WAIT ok 22-text fill = [user=(none) pass=(empty)]
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field, 1 of them saved logins
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 30-text fill = [user=(none) pass=set]
    WAIT ok 31-launch: load done
    WAIT ok 32-text logins = [Logins192.168.1.245:8077pwuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 35-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-several — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=alphauser pass=alpha1pass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

