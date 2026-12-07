---
created: "2026-11-23"
last_edited: "2026-12-07"
complexity: medium
---

# Cavekit: The Image's Menu (Copy Image, Copy Image Address, Copy To Photos, Set Wallpaper)

## Scope
The owner, 2026-11-23: **"new kit: hold on an image to copy, or set desktop background, in a way that works with webos
and webos CE and luneos"**.

A hold on an image raises a menu already (cavekit-ui-shell.md R7), and what it offers is three different things in
three interfaces, none of them proven to do anything (read in the source, 2026-11-23):
- Enyo has the stock browser's Copy To Photos, Share Image and Set Wallpaper. All three ask the daemon for the image
  under the finger (`saveImageAtPoint`), and the daemon's answer to that command is an empty stub: nothing is saved.
- Mochi has Save Image, Share Image and Set as Wallpaper. It asks the system's download manager to fetch the image's
  address again: without the page's cookies, for `http(s)` addresses only, into the downloads folder.
- Mojo has Copy Image URL and nothing else.
- The suite's `long-press-image` proves that the menu comes up, and stops there.

**The owner's two answers, 2026-11-23:**
1. The menu has **"an option for both copy image and copy image address and copy to photos in the drop down menu
   (with per variant themeing)"**: Copy Image, Copy Image Address and Copy To Photos, beside Set Wallpaper, in each
   interface's own menu and look.
2. webOS 3.0.5 and LuneOS: **"Wait for real devices."** The bench is one TouchPad on webOS CE 3.1.0. What needs a
   stock 3.0.5 device or a LuneOS device stays open until one is on the bench, and the work pauses and asks then (R6).

webOS's system clipboard carries text only. "Copy Image" therefore means the picture on the browser's own clipboard
(pasted into a page in a Jihad card) with the image's address left as text for every other app.

**Out of scope:** Share Image (it stays where it is, as it is); a CSS background image, a `<canvas>` and a video's
frame (an `<img>`, an `<input type=image>`, an SVG `<image>` and the picture of a `<picture>` are images here);
cropping or placing the wallpaper before it is set (the system's own import fits it, as the stock browser's entry
did); the lock screen's picture; images on the browser's own pages.

Reference: `app/source/BrowserContextMenu.js`, `app/source/Browser.js` (the stock entries and their calls),
`app-mochi/source/JihadBrowser.js` (`holdSaveImage`, `holdSetWallpaper`, `fetchImage`), `app-mojo/app/assistants/main-assistant.js`
(`hold-copy-image`), `render/browserserver/JihadBrowserServer.cpp` (`asyncCmdSaveImageAtPoint`,
`asyncCmdGetImageInfoAtPoint`: the stubs), the system service's wallpaper import and preferences
(`com.palm.systemservice`: `wallpaper/importWallpaper`, `setPreferences`), webOS 3.0.5's open-source release and
LuneOS's `luna-sysservice` for the same calls, cavekit-ui-shell.md R7, cavekit-input-bridging.md (Paste).

## Requirements

### R1: One menu for an image, in each interface's own look
**Description:** A hold on an image offers the same entries in Enyo, Mochi and Mojo, in that interface's own menu.
**Acceptance Criteria:**
- [x] A hold on an image raises that interface's own menu with **Copy Image**, **Copy Image Address**, **Copy To
  Photos** and **Set Wallpaper**, under those names in the three interfaces (Share Image stays where it is today) *(2026-11-30: `image-menu-copy`, `-address`, `-photos`, `-wallpaper`, round 11; the menus pictured)*
- [x] The menu is each interface's own control in that interface's own look (Enyo's popup menu, Mochi's sheet, Mojo's
  submenu), not one menu drawn alike in all three; a worn Persona colours the bar and not this menu *(the owner,
  2026-11-30, asked whether the menu takes a Persona's colours: "Per interface", as the login sheet, 2026-11-29)* *(2026-11-30: `image-menu-persona`, round 12: with a Persona worn the menu is each interface's own control, pictured in the three)* *(2026-12-06: the email and phone menus' review (docs/rounds/t707-2026-12-06/review-menus.md, F2) found a worn Persona's popup rules still reaching the hold menus in the three shells; since, every hold menu is kept out of them (`jihad-hold-menu`), and `image-menu-persona` passes again in Enyo, Mochi and Mojo with the change (docs/rounds/t695-2026-12-05 hw13))*
- [x] An image that is a link offers the link's entries and the image's four *(2026-11-30: `image-menu-linked`)* *(2026-12-06: an image inside an email or a phone link offers that link's two entries (cavekit-email-phone-links.md R1) and the image's four: `email-menu-image`, `phone-menu-image` pass in the three shells (docs/rounds/t714-2026-12-06 m1); `image-menu-linked` passes again with the change (t695 hw13); an `sms:` link around an image, `links-menu-image`, being run (t714 m17))*
- [x] The image is the one under the finger and the one shown: the chosen source of a `srcset` or `<picture>`, an
  image inside a frame (of the page's origin or another), an SVG `<image>`, an `<input type=image>` *(2026-11-30: `image-menu-touch-kinds` by touch (a frame of the page's origin and of another, an SVG image, an image button, a srcset alone), `image-menu-address` (`<picture>`, `srcset`), `image-menu-kinds`)*
- [x] A page that handles the hold itself gets no second menu (cavekit-ui-shell.md R7's rule), and a hold on anything
  that is not an image offers none of the four *(2026-11-30: `image-menu-page-hold`, `image-menu-linked`)*
- [x] Each entry ends with a word to the person: what was done ("Image copied", "Saved to Photos", "Wallpaper set"),
  or why not; never silence, and never a menu that stays up or a card that stops answering *(2026-11-30: each word read from the card's log by the scripts' `wait word`, in the three interfaces; no keyboard over it)*
**Dependencies:** cavekit-ui-shell.md R7, cavekit-mochi-ui.md, cavekit-mojo-ui.md, cavekit-chrome-look.md

### R2: Copy Image
**Description:** The picture itself is copied, and can be pasted into a page.
**Acceptance Criteria:**
- [x] After Copy Image, Paste in a rich text editor of a page (a `contenteditable`) in any card of that interface
  puts the picture into it, and a page's own `paste` handler receives the picture as a file of the image's type *(2026-11-30: `image-menu-copy`, `image-menu-data-long`. Built: the file is a PNG of the frame shown whatever the image's own type, as a desktop browser copies an image; the clipboard is the daemon's, one for all the cards of an interface)*
- [x] The system clipboard holds the image's address as text at the same time: Paste in a plain text field, in the
  address bar and in another webOS app gives the address *(2026-11-30: `image-menu-copy`: the system's clipboard read, and a plain field's Paste. An address past 4096 characters: whole while one message holds it; a `data:` one cut there and ended in a hash of the whole)*
- [x] The picture copied is the one the page shows, taken from what the engine already loaded: it needs no network,
  and it works for an image the server gives only with the page's cookies or referrer, for a `data:` image and for a
  `blob:` image *(2026-11-30: `image-menu-kinds` (cookie-gated, `blob:`), `image-menu-data-long` (`data:`))*
- [x] Text copied afterwards, in Jihad or in another app, replaces it: Paste never brings back a picture older than
  the clipboard's text *(2026-11-30: `image-menu-copy`)*
- [x] An animated image is copied as the frame shown; an image too large to hold a second time in memory is refused
  with a word, and the daemon stays up *(2026-11-30: `image-menu-copy-frame`, `image-menu-kinds`; the bound: 16 MB decoded)*
**Dependencies:** R1, cavekit-input-bridging.md (Paste)

### R3: Copy Image Address
**Description:** The image's address is copied as text.
**Acceptance Criteria:**
- [x] After Copy Image Address the system clipboard holds the image's absolute address: Paste gives it in the address
  bar, in a page's field, and in another webOS app *(2026-11-30: `image-menu-address`: the system's clipboard read, which the address bar, a field and another app paste from)*
- [x] It is the address of the source shown (`srcset`, `<picture>`), resolved against the page (a relative `src`
  comes out whole) *(2026-11-30: `image-menu-address`, `image-menu-touch-kinds`)*
- [x] A `data:` address longer than the clipboard's bound is not copied and the person is told to use Copy Image
  instead; the bound is written in the kit when built *(the bound, 2026-11-27: 4096 characters; Enyo's
  `IMAGE_ADDRESS_MAX`)* *(2026-11-30: built for an address of any scheme past the bound; `image-menu-address`, `image-menu-data-long`. The hold's own address is whole up to 4096 bytes and one of that length is never copied, opened or shared as if whole)*
**Dependencies:** R1

### R4: Copy To Photos
**Description:** The image's file is saved where the Photos app finds it.
**Acceptance Criteria:**
- [x] After Copy To Photos the image's file is on the device's media storage, in the bytes and the type the server
  sent (not drawn again), and the system's media index lists it, so the Photos app shows it *(2026-11-30: `image-menu-photos`: the file's md5 and the media index's album)*
- [x] The file's name comes from the image (its address, or the name the server gave), with the extension of its
  type; a name that would leave the folder, hide the file or overwrite another is made safe, and a second copy of
  the same image is a second file *(2026-11-30: `image-menu-photos`, `image-menu-kinds` (two hostile names); the name is the address's, the server's own name is not used)*
- [x] It is saved from what the engine already loaded: with the page's cookies and referrer, without a second
  request where the copy is still held, and for `data:` and `blob:` images *(2026-11-30: `image-menu-kinds`, `image-menu-daemon`; no second request: the image server's log read once, `kinds.sh` 2026-11-28)*
- [x] When it cannot be saved (the storage full, the device in USB drive mode, the image gone) the person is told
  why and no partial file is left *(2026-11-30: `image-menu-fail`: full, a file cut short, read-only, the image gone, each with nothing left and the card's whole sentence read. A read-only mount stands in for USB drive mode, which takes the link the suite runs on)*
- [x] The word to the person names where it went, in the system's own terms (the Photos app's album) *(2026-11-30: "Saved to Photos, in the album Miscellaneous"; when the system's file watcher hangs (T-716) the word stays: the owner, 2026-11-30)*
**Dependencies:** R1

### R5: Set Wallpaper
**Description:** The image becomes the system's wallpaper.
**Acceptance Criteria:**
- [x] After Set Wallpaper the picture is the wallpaper behind the cards: the card view's screen shows it, and the
  system's preferences name it *(2026-11-30: `image-menu-wallpaper`)*
- [x] It is set through the system's own wallpaper import, so it is fitted as the system fits any wallpaper, is kept
  in the system's own place, stays after a restart of the system's UI and after the browser is closed, and the
  wallpaper before it is still in the system's picker *(2026-11-30: `image-menu-wallpaper-stays`, `image-menu-wallpaper-gif`)*
- [x] It is taken from what the engine already loaded (cookies, `data:`, `blob:`), and whatever file the browser
  wrote on the way is removed when the system has its copy *(2026-11-30: `image-menu-wallpaper`, `-gif`: the scratch file gone)*
- [x] When it cannot be set the wallpaper stays as it was and the person is told *(2026-11-30: `image-menu-fail`)*
**Dependencies:** R1, R4 (the same way to the image's bytes)

### R6: The same on webOS 3.0.5, webOS CE 3.1.0 and LuneOS
**Description:** Nothing the image's menu does depends on what only one of the three systems has.
**Acceptance Criteria:**
- [ ] Every system call and every path R2 to R5 use is one that webOS 3.0.5, webOS CE 3.1.0 and LuneOS each have,
  with the same parameters and answers; a table in the docs names each call and path and where each system's source
  implements it *(open with T-694: the table is `docs/IMAGE-MENU-CALLS.md`; its 3.0.5 column is read from the system's files and not run, and LuneOS differs in two calls)*
- [ ] Where the three differ (a folder's place, a call's name), the browser asks the system or tries the calls in a
  written order; nothing is assumed from the bench's own system, and an entry whose call a system does not answer
  says so instead of hanging *(open with T-694: each call has its deadline and its word in the three cards; no system that differs has been on the bench)*
- [x] webOS CE 3.1.0: R1 to R5 pass on the bench's TouchPad *(2026-11-30: rounds 11 and 12, 67 runs, none failing: `docs/rounds/t693-2026-11-27/README.md`)*
- [ ] webOS 3.0.5: R1 to R5 pass on a stock TouchPad *(open until one is on the bench: the owner, 2026-11-23, "Wait
  for real devices"; the work pauses and asks then)*
- [ ] LuneOS: R1 to R5 pass on a LuneOS device, in the browser as it runs there *(open until a LuneOS device is on
  the bench and the browser runs on LuneOS, which is cavekit-global-jihad.md's stage; the same answer of the owner's)*
**Dependencies:** R2, R3, R4, R5, cavekit-global-jihad.md (LuneOS)

### R7: Inside the contract, out of a page's reach, proven by instruments
**Description:** The menu's work adds nothing to the frozen IPC, gives a page no new power, and every criterion is a
script's.
**Acceptance Criteria:**
- [x] The BrowserAdapter↔BrowserServer IPC contract is byte-identical (`check-yap-contract.sh`): the image's bytes,
  name and type reach the card and the system by the commands the contract already has and the channels the daemon
  already uses *(2026-11-30: `check-yap-contract.sh`: 73 commands, both sides agree)*
- [x] Only a finger's hold and a tap on the interface's own menu start any of the four: a page's script can raise no
  menu, gets no event for an entry, and cannot make the browser write a file, change the wallpaper or fill the
  clipboard *(2026-11-30: `image-menu-page-hold` (synth))*
- [x] A file is written only into the folders R4 and R5 name, never where a page's address or a server's file name
  points *(2026-11-30: `image-menu-daemon`, `image-menu-kinds`)*
- [x] Test pages exist for: a plain image, a linked image, a `srcset`, a `data:` and a `blob:` image, an image given
  only with a cookie, an animated image, a very large image, an image in a frame of another origin, a hostile file
  name, and a rich editor that shows what its `paste` handler received *(2026-11-30: `jihad-image-one.html`, `jihad-image-menu.html`, `jihad-image-server.py`)*
- [x] A finger script per criterion of R1 to R5 passes in Enyo, Mochi and Mojo on webOS CE 3.1.0, with a kept frame
  of each interface's menu and of the card view with the new wallpaper; the round leaves the device's wallpaper and
  its Photos as it found them *(2026-11-30: fifteen scripts, round 11's 64 runs and round 12's 3; every round lists the wallpaper folder and the media storage's pictures before and after. On 2026-11-29 two fixtures deleted files not theirs: `docs/rounds/t693-2026-11-27/README.md`)*
**Dependencies:** R1 to R6, cavekit-ipc-contract.md, cavekit-finger-testing.md

## Cross-references
- cavekit-ui-shell.md R7 (the long-press menu; its image criterion says the menu comes up, this kit what it does)
- cavekit-mochi-ui.md R2, cavekit-mojo-ui.md R6 (each interface's hold menu), cavekit-chrome-look.md (the look)
- cavekit-input-bridging.md (Paste and the clipboard's text), cavekit-site-data.md R2 (Copy username's clipboard path)
- cavekit-ipc-contract.md (the frozen contract), cavekit-finger-testing.md (instruments only)
- cavekit-global-jihad.md (LuneOS and the phones: where R6's open criteria are closed)
- cavekit-email-phone-links.md R1 (an email or phone link's entries, and an image inside such a link)

## Changelog
- 2026-11-23: written at the owner's word, with two answers asked the same day (the three copy entries in each
  interface's own menu; webOS 3.0.5 and LuneOS wait for real devices). Nothing built yet.
- 2026-11-30: built and proven on webOS CE 3.1.0 in the three interfaces (T-687..T-693): 29 of 33 criteria ticked,
  each with its script; R6's four that need a stock 3.0.5 and a LuneOS device stay open (T-694). Written into the
  criteria as built: Copy Image's file is a PNG of the frame shown; the address bound (4096) holds for every scheme;
  the hold's own address is never used cut; Copy To Photos' word stays when the system's indexer hangs (the owner).
  The record: docs/rounds/t693-2026-11-27/README.md.
- 2026-12-07: R1's notes brought to the email and phone link menus (T-708..T-710): the hold menus are kept out of a
  worn Persona's popup colours in the three shells (their review's F2 found the Persona still reaching them), an image
  inside an email or phone link offers that link's two entries and the image's four; the image scripts pass again
  with the change (t695 hw13: copy, linked, page-hold, Persona). No box changed state.
