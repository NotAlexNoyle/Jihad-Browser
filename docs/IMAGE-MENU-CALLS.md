# The image menu's system calls and paths (cavekit-image-menu.md R6)

What Copy Image, Copy Image Address, Copy To Photos and Set Wallpaper ask of the system, and where each of the three
systems the kit names implements it. Written 2026-11-30 (T-689) from the sources named below; each cell says whether
its source was **read** or the behaviour is **inferred** from a descendant or from the bench device. The bench is one
HP TouchPad on webOS CE 3.1.0: what needs a stock 3.0.5 device or a LuneOS device is open until one is on the bench
(the owner, 2026-11-23; T-694).

## The table

| Call or path | What the browser sends, what comes back | webOS 3.0.5 | webOS CE 3.1.0 | LuneOS |
|---|---|---|---|---|
| `palm://com.palm.systemservice/wallpaper/importWallpaper` | `{target: <path>}` → `{returnValue, wallpaper: {wallpaperName, wallpaperFile, wallpaperThumbFile}}` | **read**: the SDK's `system-services.html` (the 3.0 documentation in the PDK) and the stock browser's `Browser.js`; the service itself is closed. **inferred** from Open webOS's `luna-sysservice` `Src/WallpaperPrefsHandler.cpp` (`cbImportWallpaper`), its descendant | no source found; **observed** on the bench (image-menu-wallpaper, three shells) | **read**: webOS-ports `luna-sysservice` `Src/WallpaperPrefsHandler.cpp` (`cbImportWallpaper`, `importWallpaper_lowMem`); the name `com.palm.systemservice` is answered through luna-service2's hub (`src/ls-hubd/hub.cpp`: a `com.palm.<name>` call is tried as `com.webos.service.<name>`) |
| The system's wallpaper folder | `/media/internal/.wallpapers`, thumbnails in `.wallpapers/thumbs`; the copy is named by the target file's name | **read**: the SDK's example answer | **observed** on the bench | **read**: `luna-sysservice` `Src/PrefsDb.cpp` |
| The target's form | a bare path in the daemon's scratch folder (`/media/internal/.jihad-scratch`, hidden) | **read**: the SDK says a URL of the `file://` scheme, and its own example sends a bare path; a hidden folder: not found | **observed**: a bare path in the hidden folder is imported | **read**: a path starting with `/` is taken as a file; no check for a hidden folder |
| The picture's type | JPEG or PNG as the server sent it; any other picture with pixels (GIF, WebP, BMP, an icon) as a PNG of the frame shown; an SVG as it is, which the system refuses | **read**: "must be PNG or JPG" | **observed**: JPEG and PNG imported, an SVG refused (image-menu-fail) | **read**: whatever Qt's image reader reads and can write back for the thumbnail |
| `palm://com.palm.systemservice/setPreferences` | `{wallpaper: <the import's answer>}` → `{returnValue}` | **read**: the SDK and the stock browser; **inferred** from Open webOS's `Src/PrefsFactory.cpp` (`cbSetPreferences`) | **read** (the consumer): `luna-sysmgr` `Src/base/settings/Preferences.cpp` reads `wallpaper.wallpaperFile`; **observed** on the bench | **read**: `luna-sysservice` `Src/PrefsFactory.cpp`; LuneOS's card shell reads the same key (`qml/LunaSysAPI/Preferences.qml`) |
| The media storage | `/media/internal`: Copy To Photos writes the image's file at its top | **read**: the SDK's examples; the stock browser's entry wrote there | **read**: `luna-sysmgr` `Src/base/settings/Settings.cpp`; **observed** | **read**: webOS-ports `mediaindexer` `src/MediaScannerServiceApp.cc` (its root), `umtprd.conf` |
| The media index | db8 kinds `com.palm.media.image.file:1` (`path`, `albumPath`) and `com.palm.media.image.album:1` (`name`, `path`); a new file is listed by itself | **read**: the SDK's `media-indexer.html`; the indexer is closed | **observed**: listed about 2 s after the file is whole (the system's `filenotifyd` and its indexing half) | **read**: `org.webosports.service.mediaindexer` writes the same kinds; a new file is taken on inotify's close-after-write |
| The album of a file at the top of the media storage | the word to the person names it | not found | **observed**: "Miscellaneous" (the album kind's `name` for the path `/media/internal`) | **read**: the folder's own name, "internal" (`src/FolderAlbum.cc`) |
| The system clipboard, as text | the card copies the address by its framework's own copy (a hidden text area and `execCommand("cut")` in Enyo 1 and Mojo) | **read**: the frameworks' sources (`enyo.dom.setClipboard`, Mojo's `setClipboard`); the store **inferred** to be CE's | **read**: `libWebKitLuna.so` holds `/var/tmp/webkit-clipboard` (`SharedClipboardFile`), one file every card's WebKit reads at a paste | **inferred**: the clipboard of the card engine there (Chromium 158 behind WAM); no shared file found |
| The device as a USB drive | the media volume is not mounted at `/media/internal`: a save says "the storage is not available" | **inferred** from Open webOS's `storaged` (`src/diskmode.c`: the volume is unmounted before mass storage mode) | **read**: `luna-sysmgr` `Src/base/SystemService.cpp` (the storage daemon's mass-storage signals); the unmount **observed** | **read**: the host reaches `/media/internal` over MTP (`umtprd`) while it stays mounted; the unmounted state is **inferred** absent |

Sources: `openwebos/luna-sysservice` @c59b806, `webOS-ports/luna-sysservice` @9f78457, `webOS-ports/mediaindexer`
@2a8b87f, `webOS-ports/org.webosports.app.photos` @4dfa34b, `webOS-ports/luna-service2` @e83cfeb,
`webOS-ports/meta-webos-ports` @01a50c1, `webOS-ports/storaged` @b4bc0ec, `webOS-ports/nyx-modules` @f987315, the
PDK's SDK documentation (`build/webos-oe/pdk/opt/PalmSDK/0.1/share/documentation/sdk/reference/`), the stock browser
(`../isis-browser/source/Browser.js`) and the stock Photos app's `WallpaperManager.js`. webOS 3.0.5's own system
service and media indexer are closed: nothing in that column was read from their source.

## Where the three differ, and what the browser does about it

1. **The import names its copy by the file's name and removes an older wallpaper of that name first** (Open webOS and
   LuneOS, read; the system also draws nothing new when the wallpaper's file name is the one it has). Two pictures both
   called `image.png` (a `data:` and a `blob:` one) would have replaced one another. The daemon's scratch file therefore
   carries a tag of its own in its name (`<name>-<six hex digits>.<ext>`): every wallpaper set is a new file of the
   system's, and the wallpaper before it stays in the system's folder.
2. **Only JPEG and PNG are read by every system's import.** The daemon hands any other picture with pixels of its own
   to the system as a PNG of the frame shown; an SVG goes as it is and is refused with a word.
3. **No scale is sent.** With a scale and no focus the 3.0.5 service scales and then crops (the SDK); Open webOS and
   LuneOS ignore the two. Without them every system fits the whole picture to the screen, which is what the system's
   own Photos app asks. (The stock browser sent `scale: 1.0`; Jihad's three shells sent two different things until
   2026-11-30.) To be read on a stock 3.0.5 device: T-694.
4. **The album's name is the indexer's.** "Miscellaneous" on webOS 3.x (observed on CE; the 3.0.5 indexer is the same
   closed program by every sign, unproven), "internal" on LuneOS. The three shells name "Miscellaneous" today; the
   card cannot ask (db8's media kinds refuse a third-party app's read). For LuneOS the word is to follow its indexer:
   open, T-694.
5. **LuneOS refuses a third-party app the two wallpaper calls**: `wallpaper/*` and `setPreferences` are in the group
   `systemsettings.management` there (trust "oem"), which an installed app is always denied. The entry then says
   "The wallpaper could not be set" (a refused call is a failed one in each shell). The browser as it will run on
   LuneOS (cavekit-global-jihad.md) is a system component and can hold the group: open, T-694.
6. **The media volume's state is read from the kernel's mounts** (`/proc/mounts` names `/media/internal`), not from
   device numbers: on a LuneOS built on Halium the folder is a bind mount.
7. **The system clipboard's text goes by the card's own copy** in each shell, the one path every system's card engine
   has. (The daemon's own write of `/var/tmp/webkit-clipboard`, for a copy made on one of the browser's own pages, is
   webOS 3.x's.)

## The order tried where a call's name differs

`palm://com.palm.systemservice/...` only: webOS 3.0.5 and CE answer it by that name and LuneOS's hub answers it for
`com.webos.service.systemservice`. No second name is tried; if a system ever answers neither, the entry says the
wallpaper could not be set and nothing hangs (each shell's call has its failure branch, and the save before it a
deadline of 20 s).

## The same hold menus for email and phone links (2026-12-07)

The menus of a `mailto:`, `tel:` or `sms:` link (cavekit-email-phone-links.md R1 to R3, built 2026-12-06) stand in
the same control as the image's entries and add no system call of their own:
- **Copy Email Address** and **Copy Phone Number** put the daemon's `linkCopy` on the system clipboard by the card's own
  copy, the clipboard row of the table above.
- **Send Email**, **Call** and **Send Message** take the way a tapped link takes: the application manager's `open` with
  the cleaned link as its `target` (Mochi's and Mojo's handoff; Enyo's `openResource`, after the manager's
  `getResourceInfo`), the system choosing the app from its own handler list (`/usr/palm/command-resource-handlers.json`
  on webOS 3.x). A refused launch says "No app on this device opens this link."

On webOS CE 3.1.0 the menus and the copies are proven (docs/rounds/t714-2026-12-06 m1), and the tap's handoff (m5,
m7); the menus' own Send Email, Call and Send Message are being run (m17). The other systems' handler lists are their
own and are not part of R6's table.
