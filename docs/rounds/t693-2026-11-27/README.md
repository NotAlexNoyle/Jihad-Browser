# The image menu by touch (T-687 to T-693, cavekit-image-menu.md), 2026-11-27 to 2026-11-30

The bench: one HP TouchPad, webOS CE 3.1.0, the three interfaces (Enyo, Mochi, Mojo). Every run here was made by the
emulated finger (`tools/device/finger/finger-run.py`); the logs and kept frames are beside this file.

## The scripts

| script | what it proves (kit) |
|---|---|
| `image-menu-daemon` | the daemon's answers through the inject channel: the image under a point, its bytes, a paste into a rich editor (R2, R7) |
| `image-menu-kinds` | the kinds of image: linked, `srcset`, `<picture>`, `data:`, `blob:`, cookie-gated, animated, 6000x4000, in a frame of another origin, two hostile file names; Copy Image on each (R1, R4, R7) |
| `image-menu-copy` | Copy Image: the picture into a rich editor's Paste (its `paste` event's file, the `<img>`), the address into a plain field, a later text copy taking its place (R2) |
| `image-menu-copy-frame` | an animated image is copied as the frame shown: `/img/slow.gif`, the second frame's blue in the pasted picture's middle pixel (R2) |
| `image-menu-address` | Copy Image Address: the absolute address of the source shown; a `data:` address past 4096 characters refused with its word (R3) |
| `image-menu-photos` | Copy To Photos: the photograph's file at the top of the media storage in the server's bytes (md5), listed by the media index in the album Miscellaneous; a second copy is a second file (R4) |
| `image-menu-fail` | what cannot be saved says why and leaves nothing: a full storage, a file cut short, a read-only storage, a revoked `blob:`, an SVG as wallpaper (R4, R5) |
| `image-menu-linked` | an image that is a link: the link's entries and the image's four; a paragraph has none of the image's (R1) |
| `image-menu-page-hold` | a page that takes the hold itself gets no second menu; a page that only listens gets the card's menu after its event; a script can raise neither the menu nor an entry (R1, R7) |
| `image-menu-wallpaper` | Set Wallpaper: the system's import and preference, the card view's frame with the picture, the wallpaper before it put back (R5) |
| `image-menu-wallpaper-stays` | the wallpaper outlives the browser and a restart of the system's UI; the daemon's scratch file is gone (R5) |
| `image-menu-wallpaper-gif` | a GIF as wallpaper: handed to the system as a PNG of the frame shown (R5, R6) |
| `image-menu-touch-kinds` | a hold on an image in a frame (the page's origin, another), an SVG image, an image button, a srcset alone: the image's menu, and its address copied (R1) |
| `image-menu-data-long` | a `data:` image of 24000 characters: its address refused with its word, Copy Image copies it and Paste puts it in (R2, R3) |
| `image-menu-persona` | with a Persona worn the menu is each interface's own control, pictured; its entry works (R1) |

Fixtures: `wallpaper` (puts the wallpaper back; removes only the files the scripts made, by name), `photos` (removes
only `jihad-wallpaper-earth.jpg` and its `-N` copies; starts the system's file watcher again when it is stuck, see
T-716 below), `image-mounts` (small tmpfs mounts: full, nearly full, read-only).

## The rounds

| round | when (New York) | result | what it found |
|---|---|---|---|
| `kinds.sh` | 11-28 2:39 AM | 3 of 3 | the kinds through the daemon |
| `touch.sh` | 11-28 4:47 AM | measuring | each interface's menu opened by a hold and pictured: the entries' places for fingerlib (`image-*`, `image-l-*`) |
| `menus.sh` (1) | 11-29 3:49 PM | 11 of 18 | Paste's place with the keyboard rising; the page-hold sample held the photograph (T-715); Mojo's photo not indexed (T-716) |
| `menus2.sh` (2) | 11-30 2:35 AM | 27 of 33 | a wrong expectation of the script (a later text paste takes the selected picture's place); Mochi's Paste; Mochi's menu after a page that only listens |
| `menus3.sh` (3) | 11-30 3:39 AM | 30 of 36 | after the review's fixes. Copy To Photos' index check in the three interfaces (T-716); Mochi's Paste (two scripts); Mochi's menu after a page that only listens, once |
| `menus4.sh` (4) | 11-30 4:58 AM | photos 3 of 3, page-hold 3 of 3 | the photos fixture's restart of the stuck watcher; Mochi's Paste still wrong with the hit test's point changed |
| `menus5.sh` (5) | 11-30 7:22 AM | a diagnostic | Mochi's sheet opens 36-90 ms after the hold is passed on; Paste's click goes through the adapter as a point of the VIEW, read after the page had scrolled |
| `menus6.sh` (6) | 11-30 7:31 AM | 31 of 33 (Enyo 11 of 11, Mojo 11 of 11) | the field a hold was on kept by the daemon, no click: Mochi's Copy Image and its frame pass; `mochi-paste`'s own script tapped Paste where it meant Cancel; Mochi's Find menu not raised once (the card heard no notice) |
| `menus7.sh` (7) | 11-30 8:26 AM | 50 of 52 | the last daemon (the review's fixes of the held field), eighteen scripts in the three interfaces. Mochi 18 of 18, Enyo 17 of 17; Mojo 15 of 17: one page never asked of the test server (the network), one hold that reached nothing (round 10) |
| `menus8.sh` (8) | 11-30 10:01 AM | 2 of 2 | Mochi's daemon started again under its open card: the sheet still comes (the card's subscription outlives its service's restart) |
| `menus9.sh` (9) | 11-30 10:05 AM | 28 of 28 (the pair 6 of 6 twice over, the restart 2 of 2, the list 20 of 20) | Mochi's card keeping its service callbacks: the pair that failed, six times; the restart, twice; Mochi's list |
| `menus10.sh` (10) | 11-30 10:56 AM | 6 of 6 | Mojo's hold that reached nothing in round 7 again, six times: not seen again (one in nine runs of the script on this daemon; the script now shows the daemon's hold lines after that hold, so the next miss says where it stopped) |
| `menus11.sh` (11) | 11-30 12:43 PM | 64 of 64 (and the two new scripts before it: touch-kinds 3 of 3; data-long 0 of 3 on a pattern of the script's own, right in the list) | after the verifier's findings and the review's (below): fourteen image scripts and eight of paste, fields, typing and the other hold menus, the three interfaces; the wallpapers and the media storage as found. Its first start (12:20 PM, `menus11-first/`) was stopped: the hit test's answer carried a field the adapter's schema does not name, and the adapter gave the card an empty answer |
| `menus12.sh` (12) | 11-30 2:30 PM | 3 of 3 | `image-menu-persona`: with a Persona worn the menu is each interface's own control and its entry works |

(The logs' stamps are the host's, New York time; the device's own log is UTC, five hours ahead.)

## What was wrong, and what was done

- **Two fixtures deleted files that were not theirs (2026-11-29).** `wallpaper.sh` and `photos.sh` removed "every file a
  kept list does not name" and tested the list with `grep -x`, which the device's BusyBox 1.17.3 does not have: the
  test failed for every file. Lost: the system's wallpaper copies `01.jpg`, `02.jpg`, `19.jpg`, `22.jpg`, `flowers.png`
  and their thumbnails, and two pictures at the top of the media storage, `hud1.png` and `hud2.png`. The four
  wallpapers were imported again from `/media/internal/wallpapers` (the same bytes) and `19.jpg` set; the two `hud`
  pictures are gone. Both fixtures now remove only the names the scripts make, and every round lists the wallpaper
  folder and the pictures at the top of the media storage before and after (`before:` and `after:` in each log).
- **The adversarial review (Codex, read by the inspector; 2026-11-30)** and its fixes: a file cut short by a full
  storage is not a saved one; Copy Image takes the frame shown; the withheld hold is matched by its point and not
  while the page holds the touch; late answers end their scratch files; one answer a question.
- **A hold on a link or image whose page listens for `contextmenu`:** the hit test withholds the link and image from its
  answer (the addresses stay), the card passes the hold on, the page gets its event, and the notice that follows says
  `hit:true` when the page left it alone: the card then opens its menu from what it remembered. The notice carries no
  address (it goes out on the public bus).
- **The system's file watcher (T-716).** `filenotifyd` hands each change under `/media/internal` to a helper of its own
  (`com.palm.filenotifyd.js`) under an activity ("filenotifyd-metadata assemble"). Three times in some seventy
  activities that night the helper adopted the activity and ended without finishing it; the watcher then answered every
  later change with "We already are running an activity" and nothing new was listed until its job was started again
  (`initctl stop filenotifyd; initctl start filenotifyd`: listed in 2 s). The file that raised the stuck activity was a
  PNG once and a kept raw frame twice: no one kind. It is the system's own defect (the camera's and a screenshot's
  files go the same way); the browser's file was whole each time. The photos fixture reads the state (the activity
  there, adopted by nobody, the same one three seconds on) and starts the job again before a script, and says so.
- **Mochi's Paste from the sheet (T-691).** The sheet takes the plugin's focus, the field loses its own, the keyboard
  goes down and the page scrolls. The card clicked where the finger had been held, to give the field its focus back:
  the adapter takes that as a point of the view and adds its scroll, so with the editor low on the page the click
  landed on the field under it (`clickAt (232,781) <INPUT>`) or on nothing. The daemon now keeps the field a hold was
  on (the element, not a point) and gives it its focus back when text arrives with no field focused; the card's click
  is gone. Dropped at the next click anywhere, when its document is no longer shown, after a minute.
- **Mochi's menu after a page that only listens, once in five runs (round 3):** the daemon pushed its notice and the card
  raised nothing. Not seen again in four runs; the card now logs an answer it does not take and why (`[hold]`, no
  content), so the next one says which.

## The review of the held field (2026-11-30, the inspector; Codex out of credit until 10:40 AM)

One review of the daemon's held field and the photos fixture, eleven findings, each answered:

| finding | what was done |
|---|---|
| H-001 the focus given from inside a YAP callback | the card's inserts wait in a queue and the pump gives the focus, then inserts |
| H-002 a hold on a descendant of a contenteditable kept the descendant | the editing root is kept |
| H-003 a field in a frame lost its focus to the top document's caret | the caret is activated only when the field's document is the top one; the keyboard's state is set |
| H-004 a field made read-only after the hold was written into | read-only, disabled and "takes edits" are asked again at the focus |
| H-005 the held field outlived the gesture | dropped at the next click, a touch the page consumed, a hold on anything else, a load, a minute |
| H-006, H-008, H-009 the photos fixture's restart of the watcher | the stuck activity is named by its id and asked three times over 8 s; the job's status is told after |
| H-007 `mochi-paste` did not prove the path | it waits for the daemon's line "the field the hold was on, focused again" and reads the field's value |
| H-010 the focus given to a document not active | the content is activated first |
| H-011 the held field was used up by one insert | it stays for the minute: a paste comes in pieces |

## Mochi's card went deaf to the daemon's notices (rounds 3, 6, 7; fixed, round 9)

Once in some five runs Mochi's card raised nothing after a hold the page had first: the daemon's log held its
"notify: page-hold ... (pushed)" and the card's log nothing, not even the line of an answer not taken. Asking for the
subscription again when it fails did not help (round 7: no failure was ever told). The cause is in the system's
service bridge: `PalmServiceBridge` does not keep its `onservicecallback` alive, and the collector takes a callback
nothing else refers to (Enyo 1's own `PalmService.js` says so and keeps one; Mojo's `Mojo.Service.Request` keeps its
requests). Mochi's card held the bridge and not the function. It now keeps every callback it gives a bridge
(`JihadServices.js` `keepCallback`, the subscriptions' for the card's life), and the three callers outside it
(`JihadWebView.js`'s handoffs and opens, `JihadBrowser.js`'s media keys). The daemon started again under an open card
is not the cause: the card's subscription outlives it (round 8, twice).

## The verifier's pass over the kit's 33 criteria (2026-11-30, 10:15 AM) and what it found

Fifteen met as they stood; four defects, each read again in the code or the kept frames and fixed for round 11:

| finding | cause | fix |
|---|---|---|
| a hold on an image in a frame, on an SVG `<image>`, on an image button, or on an `<img>` with a `srcset` and no `src` raised no image menu in any interface (R1) | the hit test that decides the menu began at the top document's element and knew an `<img>` by its `src` attribute; the daemon's image commands already entered frames and asked the loading content | `HitTestAt` looks from the same element as the image commands and asks the loading content for the source shown; an image button is no field to a hold. Script `image-menu-touch-kinds` |
| Enyo's word after Copy Image and Copy Image Address was under the keyboard (R1) | the card's clipboard write selects a hidden text area: a focused field to the system, which raised the keyboard over the toast and left it up (Mochi's rose as well, its toast above it) | the keyboard is held away for the moment of the cut (`clipboard.js`, `JihadServices.js`). The scripts expect the keyboard down after a copy |
| Copy Image on a `data:` image of more than some 16000 characters said "The image could not be copied" of a picture that was (R2) | the answer carried the whole address; a string that does not fit a message of the card's channel goes out empty | the card's text for a copied picture is its address up to the bound (4096 characters); the paste is matched against the same text. Script `image-menu-data-long` |
| Copy Image Address on such an image copied the first 512 characters and said "Image address copied" (R3) | the daemon's answer arrived with an empty address and the card fell back on the hold's own, which the hit test cuts at 512 | the daemon answers an address past the bound cut one character past it: the card knows by its length that it is too long. The same script |

And one of the suite's: no script asserted any word (each was a kept frame nobody read). Each card now logs an image
entry's word ("[word] TEXT"; those words name no address and no file) and the suite's new `wait word TEXT` reads this
interface's card's lines of the system log: in `image-menu-copy`, `-address`, `-photos`, `-wallpaper`, `-fail`,
`-touch-kinds`, `-data-long`.

Left as they are, with the reason: the 3.0.5 and LuneOS criteria (R6, T-694: the owner waits for the devices); a real
USB drive mode for "the storage is not available" (a read-only mount stands in: the drive mode takes the link the
suite runs on); the two `hud` pictures lost on 11-29 (told to the owner then).

## The review of the fixes (2026-11-30 10:41 AM, Codex through the inspector; one review)

| finding | what was done |
|---|---|
| F-001 the cards logged a toast as a "word" by its text: a download's or an add-on's name with "image" in it would have reached the log | a toast is logged only when its caller says it is an image entry's (the third argument, which the image handlers alone pass) |
| F-002 the daemon's `hitTest` line printed its whole answer, the link's and image's addresses in it, at every hold (since 2026-08) | the line holds the answer's flags, its element's tag and its size |
| F-003 an address of another scheme over 4096 characters was copied cut | every card refuses any address over the bound; Copy Image's text is the whole address while a message holds it |
| F-004 the hold's own address, cut at 512, was opened, shared and copied as if whole | the hit test gives addresses whole up to 4096 bytes; a card takes one of that length for incomplete (no copy, no open in a new card, no link in a shared message) |
| F-005 two long `data:` images beginning alike had one clipboard text across interfaces | the cut text ends in a hash of the whole address |
| F-006 Mochi's download subscriptions were never released | released at their last reply |
| F-007 a refused subscription was asked again every 10 s for ever, a line each time | once a minute after five minutes; said three times, then every thirtieth |
| F-008 the sound shim's trace lost a short sound's only window | flushed before a drop and a close; frames taken, not asked; the close's own result |
| F-009 two `wait word` lines gave half a sentence; no frame of another origin by touch | the whole sentences; `image-menu-touch-kinds` holds a frame of port 8079 as well |
