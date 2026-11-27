---
created: "2026-11-23"
last_edited: "2026-11-23"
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
- [ ] A hold on an image raises that interface's own menu with **Copy Image**, **Copy Image Address**, **Copy To
  Photos** and **Set Wallpaper**, under those names in the three interfaces (Share Image stays where it is today)
- [ ] The menu is each interface's own control in its Persona's colours (Enyo's popup menu, Mochi's sheet, Mojo's
  submenu: cavekit-chrome-look.md), not one menu drawn alike in all three
- [ ] An image that is a link offers the link's entries and the image's four
- [ ] The image is the one under the finger and the one shown: the chosen source of a `srcset` or `<picture>`, an
  image inside a frame (of the page's origin or another), an SVG `<image>`, an `<input type=image>`
- [ ] A page that handles the hold itself gets no second menu (cavekit-ui-shell.md R7's rule), and a hold on anything
  that is not an image offers none of the four
- [ ] Each entry ends with a word to the person: what was done ("Image copied", "Saved to Photos", "Wallpaper set"),
  or why not; never silence, and never a menu that stays up or a card that stops answering
**Dependencies:** cavekit-ui-shell.md R7, cavekit-mochi-ui.md, cavekit-mojo-ui.md, cavekit-chrome-look.md

### R2: Copy Image
**Description:** The picture itself is copied, and can be pasted into a page.
**Acceptance Criteria:**
- [ ] After Copy Image, Paste in a rich text editor of a page (a `contenteditable`) in any card of that interface
  puts the picture into it, and a page's own `paste` handler receives the picture as a file of the image's type
- [ ] The system clipboard holds the image's address as text at the same time: Paste in a plain text field, in the
  address bar and in another webOS app gives the address
- [ ] The picture copied is the one the page shows, taken from what the engine already loaded: it needs no network,
  and it works for an image the server gives only with the page's cookies or referrer, for a `data:` image and for a
  `blob:` image
- [ ] Text copied afterwards, in Jihad or in another app, replaces it: Paste never brings back a picture older than
  the clipboard's text
- [ ] An animated image is copied as the frame shown; an image too large to hold a second time in memory is refused
  with a word, and the daemon stays up
**Dependencies:** R1, cavekit-input-bridging.md (Paste)

### R3: Copy Image Address
**Description:** The image's address is copied as text.
**Acceptance Criteria:**
- [ ] After Copy Image Address the system clipboard holds the image's absolute address: Paste gives it in the address
  bar, in a page's field, and in another webOS app
- [ ] It is the address of the source shown (`srcset`, `<picture>`), resolved against the page (a relative `src`
  comes out whole)
- [ ] A `data:` address longer than the clipboard's bound is not copied and the person is told to use Copy Image
  instead; the bound is written in the kit when built *(the bound, 2026-11-27: 4096 characters; Enyo's
  `IMAGE_ADDRESS_MAX`)*
**Dependencies:** R1

### R4: Copy To Photos
**Description:** The image's file is saved where the Photos app finds it.
**Acceptance Criteria:**
- [ ] After Copy To Photos the image's file is on the device's media storage, in the bytes and the type the server
  sent (not drawn again), and the system's media index lists it, so the Photos app shows it
- [ ] The file's name comes from the image (its address, or the name the server gave), with the extension of its
  type; a name that would leave the folder, hide the file or overwrite another is made safe, and a second copy of
  the same image is a second file
- [ ] It is saved from what the engine already loaded: with the page's cookies and referrer, without a second
  request where the copy is still held, and for `data:` and `blob:` images
- [ ] When it cannot be saved (the storage full, the device in USB drive mode, the image gone) the person is told
  why and no partial file is left
- [ ] The word to the person names where it went, in the system's own terms (the Photos app's album)
**Dependencies:** R1

### R5: Set Wallpaper
**Description:** The image becomes the system's wallpaper.
**Acceptance Criteria:**
- [ ] After Set Wallpaper the picture is the wallpaper behind the cards: the card view's screen shows it, and the
  system's preferences name it
- [ ] It is set through the system's own wallpaper import, so it is fitted as the system fits any wallpaper, is kept
  in the system's own place, stays after a restart of the system's UI and after the browser is closed, and the
  wallpaper before it is still in the system's picker
- [ ] It is taken from what the engine already loaded (cookies, `data:`, `blob:`), and whatever file the browser
  wrote on the way is removed when the system has its copy
- [ ] When it cannot be set the wallpaper stays as it was and the person is told
**Dependencies:** R1, R4 (the same way to the image's bytes)

### R6: The same on webOS 3.0.5, webOS CE 3.1.0 and LuneOS
**Description:** Nothing the image's menu does depends on what only one of the three systems has.
**Acceptance Criteria:**
- [ ] Every system call and every path R2 to R5 use is one that webOS 3.0.5, webOS CE 3.1.0 and LuneOS each have,
  with the same parameters and answers; a table in the docs names each call and path and where each system's source
  implements it
- [ ] Where the three differ (a folder's place, a call's name), the browser asks the system or tries the calls in a
  written order; nothing is assumed from the bench's own system, and an entry whose call a system does not answer
  says so instead of hanging
- [ ] webOS CE 3.1.0: R1 to R5 pass on the bench's TouchPad
- [ ] webOS 3.0.5: R1 to R5 pass on a stock TouchPad *(open until one is on the bench: the owner, 2026-11-23, "Wait
  for real devices"; the work pauses and asks then)*
- [ ] LuneOS: R1 to R5 pass on a LuneOS device, in the browser as it runs there *(open until a LuneOS device is on
  the bench and the browser runs on LuneOS, which is cavekit-global-jihad.md's stage; the same answer of the owner's)*
**Dependencies:** R2, R3, R4, R5, cavekit-global-jihad.md (LuneOS)

### R7: Inside the contract, out of a page's reach, proven by instruments
**Description:** The menu's work adds nothing to the frozen IPC, gives a page no new power, and every criterion is a
script's.
**Acceptance Criteria:**
- [ ] The BrowserAdapter↔BrowserServer IPC contract is byte-identical (`check-yap-contract.sh`): the image's bytes,
  name and type reach the card and the system by the commands the contract already has and the channels the daemon
  already uses
- [ ] Only a finger's hold and a tap on the interface's own menu start any of the four: a page's script can raise no
  menu, gets no event for an entry, and cannot make the browser write a file, change the wallpaper or fill the
  clipboard
- [ ] A file is written only into the folders R4 and R5 name, never where a page's address or a server's file name
  points
- [ ] Test pages exist for: a plain image, a linked image, a `srcset`, a `data:` and a `blob:` image, an image given
  only with a cookie, an animated image, a very large image, an image in a frame of another origin, a hostile file
  name, and a rich editor that shows what its `paste` handler received
- [ ] A finger script per criterion of R1 to R5 passes in Enyo, Mochi and Mojo on webOS CE 3.1.0, with a kept frame
  of each interface's menu and of the card view with the new wallpaper; the round leaves the device's wallpaper and
  its Photos as it found them
**Dependencies:** R1 to R6, cavekit-ipc-contract.md, cavekit-finger-testing.md

## Cross-references
- cavekit-ui-shell.md R7 (the long-press menu; its image criterion says the menu comes up, this kit what it does)
- cavekit-mochi-ui.md R2, cavekit-mojo-ui.md R6 (each interface's hold menu), cavekit-chrome-look.md (the look)
- cavekit-input-bridging.md (Paste and the clipboard's text), cavekit-site-data.md R2 (Copy username's clipboard path)
- cavekit-ipc-contract.md (the frozen contract), cavekit-finger-testing.md (instruments only)
- cavekit-global-jihad.md (LuneOS and the phones: where R6's open criteria are closed)

## Changelog
- 2026-11-23: written at the owner's word, with two answers asked the same day (the three copy entries in each
  interface's own menu; webOS 3.0.5 and LuneOS wait for real devices). Nothing built yet.
