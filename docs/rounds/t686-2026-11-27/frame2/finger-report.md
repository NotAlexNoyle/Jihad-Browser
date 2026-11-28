# Finger suite report — 2026-11-28T13:21:17

Shells: enyo, mochi, mojo. Scripts: 1. 338 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-frame | **fail** | 2 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-site-data.md R1 |
| mochi | site-logins-frame | **fail** | 0 ok, 0 failed | the daemon did not start: bad or error response from other side: 'device not responding' | cavekit-site-data.md R1 |
| mojo | site-logins-frame | **fail** | 7 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-site-data.md R1 |

## The device at the end

```
bad or error response from other side: 'device not responding'
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / site-logins-frame — fail

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +3 s, load done at +12 s, 5 content frames at +12 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s

### mochi / site-logins-frame — fail

    bad or error response from other side: 'device not responding'
    the daemon did not start: bad or error response from other side: 'device not responding'

### mojo / site-logins-frame — fail

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +5 s, load done at +27 s, 3 content frames at +28 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent jihad-top]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered save
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-line: [jihad-bs] login offer: the card is told "none"

