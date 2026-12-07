# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# fingerlib.sh — the check library and the geometry of the finger rounds (cavekit-finger-testing.md R1, R3; T-563).
# DEVICE SIDE, busybox sh. A test's host wrapper puts this file ahead of the test's own body and runs the whole as one
# script in one novacom session (build/webos-oe/dev-sh.sh), against the hand daemon daemon-start.sh started for the
# shell (the inject channel on, the GPU path with the express lane and its log, as shipped). Nothing here judges by
# eye or by brightness: every verdict reads an oracle (the daemon log, the inject channel's answers, the window
# server's syslog) or the shown frame's structure (fbstream -Q: distinct colours, a region's hash, one-colour rows).
#
#   fl_init VARIANT                 enyo | mochi | mojo: the ids, the log, the shell's chrome table and page top
#   fl_calibrate SEL [TOL]          the page-top calibration tap on a known element: FL_TOP measured from the daemon's
#                                   clickAt; off the table's constant by more than TOL (10) px: the round STOPS (exit 3)
#   fl_screen SEL                   "X Y": the element's centre on the screen (its rect, the engine's scroll, the zoom,
#                                   the card's scroll, the calibrated top, Mojo's header rule) — re-read every time;
#                                   fl_pull_header brings Mojo's address bar back (a drag down at the page's top)
#   fl_type TEXT | fl_kb_hold NAME [MS]   the system keyboard by finger (fl_kb_key CHAR is the map); the field read after
#   fl_tap SEL | fl_tap_at X Y      a finger tap on an element (scrolled into the view first) or a screen point, then
#                                   the clickAt read back (FL_HIT); fl_chrome_tap NAME taps the shell's table entry
#   fl_pick SEL INDEX [ROWS]        a <select>'s INDEXth option through the card's own picker (the picker rule: the
#                                   select mid-screen, the list waited for by a still frame region, the row tapped —
#                                   under the select on Enyo and Mochi, in Mojo's centred popup by the row count)
#   fl_wait_still REGION [BOUND]    a frame region unchanged over 150 ms (the card's own animations' oracle)
#   fl_wait_changed REGION [BOUND]  a frame region changed from now (a video playing, a canvas drawing)
#   fl_wait_text SEL TEXT [BOUND]   an element's text holding TEXT (the page's readout as a mark)
#   fl_drag X0 Y0 X1 Y1 [MS]        a drag, then the card's scroll settled (two equal reads); fl_drag_slow (2 px a scan),
#                                   fl_drag_jitter (+-2 px a scan), fl_drag_paused X0 Y0 X1 Y1 [PAUSE] [MS] (held mid-way)
#   fl_stream_start [S] [opts] / fl_stream_stop   the frame sampler over the gestures between (the report reads it)
#   fl_icons NAME / fl_press X Y NAME   Mojo's bottom bar kept for the host's reader, as shown or with a button held
#                                   (T-724); a stream with -X RECT keeps the rectangle at every sample (crops-K.crops)
#   fl_daemon_restart URL           the daemon stopped as upstart does and started again on URL (a persistence check)
#   fl_card_to Y                    the card's own view to Y (cardscroll), settled
#   fl_load URL [BOUND]             a page through the inject channel, its load done and a content frame painted
#   fl_wait PATTERN [BOUND] [sys]   a line since the mark (fl_mark) in the daemon log (or the syslog), BOUND s at most
#   fl_wait_word TEXT [BOUND]       this card's "[word] TEXT" in the syslog since the mark; fl_wait_quiet_word TEXT [SECS]:
#                                   no card of the browser's says it since the mark, SECS more (0), or its line (1)
#   fl_wait_pref T NAME OLD [BOUND] a pref read until it differs from OLD; fl_wait_rect SEL [BOUND]: an element present
#   fl_check_scroll NAME EY KY TOL  the engine's and the card's scroll y within TOL; fl_check_card_scroll NAME KY TOL
#   fl_check_zoom NAME Z TOL        the zoom (the last frame's mZoom); fl_check_zoom_min NAME Z; fl_check_card_scroll_min NAME MIN
#   fl_check_zoom_max NAME Z        the zoom at most Z
#   fl_check_visible NAME SEL       the element on the screen within the finger's reach (above the keyboard while it is up)
#   fl_check_hit NAME SEL           the last tap's clickAt landed inside the element's rect
#   fl_check_top NAME SEL [TOL]     the page top the model has now against a tap's clickAt (after a gesture)
#   fl_check_element_at NAME SEL X Y   the element's screen rect holds the point
#   fl_check_text NAME SEL TEXT     the element's text is TEXT; fl_check_text_has: holds TEXT
#   fl_check_url NAME PART          the last load done uri holds PART
#   fl_flash_point SEL SW SH MODE SX SY   a movie's stage point on the screen (showAll, noBorder, exactFit, noScale); fl_flash_tap
#                                   taps it; fl_check_flash_at NAME SX SY [TOL] reads the instrumented movie's report (3 px)
#   fl_check_flash_drawn NAME REGION yes|no   8+ colours in a movie's rectangle; fl_flash_rate REGION S the content rate apart
#   fl_sound_record MS, fl_sound_record_end   the sink's samples to a file over the gestures between (read on the host)
#   fl_check_verify_outside NAME SEL   the verify mode's frames since the mark: structurally wrong rows only in SEL's rows
#                                   from the composite; fl_flash_control REGION S, then fl_check_flash_reacted NAME REGION S yes|no
#   fl_check_screen NAME REGION REF [TOL]  a screen's signature against a stored reference; fl_screen_sig REGION
#   fl_plugin_pid, fl_check_plugin NAME [S] alive | wedged | gone; fl_check_audio NAME open|closed|running  the movie's audio stream
#   fl_check_dialog NAME present|answered [BOUND]   the daemon's dialog line since the mark
#   fl_check_keyboard NAME up|down [BOUND]           the window server's IME line for this app since the mark
#   fl_kb                           the keyboard now (1 up, 0 down): the last IME line; fl_bring keeps taps above it
#   fl_check_content NAME REGION SEL [TEXT]   the region shows content (8+ distinct colours) AND the element's
#                                   screen rect meets the region (and its text holds TEXT when given) — never darkness
#   fl_sample NAME REGION           remember the region's hash; fl_check_region_equal / fl_check_region_changed NAME REGION
#                                   A REGION is "X0,Y0,X1,Y1" (portrait screen px) or an element (sel:css / id): its
#                                   screen rect as it is now, cut at column 756 (the card's scroll indicator stands in
#                                   757..767 and fades after a scroll) less one row at its top and bottom (the edge's
#                                   shade differs by a few units where it meets the card's chrome: Mojo's header,
#                                   measured 2026-11-04) — a fixed part is checked where it now is
#   fl_summary                      "CHECKS n FAILS m"; exit 1 when a check failed
# A check prints "CHECK ok NAME: evidence" or "CHECK FAIL NAME: evidence" and, failing, keeps the shown frame under
# $FL_KEEP (NAME.last.raw: the host wrapper pulls it); a passed check keeps nothing.

# busybox sh: one namespace for every function's variables — each function here declares its own `local`; a test's
# body does the same for its loop counters (2026-11-04: a nested wait reset a caller's counter, backspaces forever)
FL_FAILS=0; FL_CHECKS=0; FL_HIT=""; FL_TX=""; FL_TY=""
# Mojo's header rule: the card's address bar (45 px) scrolls away with the page's first move (a drag, a flick, a
# cardscroll that moves the view) and stays away — a cardscroll back to 0 leaves it hidden (the card keeps the bar
# above its 0) — until a page loads or a drag down at the page's top pulls it back (fl_pull_header). FL_HDR says
# whether it is hidden now; the geometry subtracts FL_HEADER while it is. Measured on the long page, 2026-11-04.
FL_HDR=0

# the kernel's GPU complaints so far (kgsl postmortems, a ring that never idles), for `expect gpu-calm` (T-672)
fl_kgsl_count() { dmesg | grep -c 'kgsl_postmortem_dump\|spun too long waiting'; }
# Two shells in one script (cavekit-flash.md R10, the fixture other-shell): `shell other` turns every verb to the
# other shell's daemon (its log, its inject channel, its card's measures), `shell own` back. The other of each shell
# is the next in the list, the same rule as suite/fixtures/other-shell.sh.
fl_other_of() { case $1 in enyo) echo mochi;; mochi) echo mojo;; *) echo enyo;; esac; }
fl_shell() { # other|own
  local v
  case $1 in own) v=$FL_V0;; other) v=$(fl_other_of $FL_V0);; *) echo "  shell: other or own"; return 1;; esac
  # what was measured of the shell being left (its calibrated page top, its bar scrolled away) is kept for its return:
  # fl_bind sets the table's constants (the review of 2026-11-24, F-012)
  eval "FL_KEPT_$FL_V=\"$FL_TOP ${FL_HDR:-0}\""
  FL_LOG=""; fl_bind $v; FL_HDR=0; FL_PB=""
  eval "set -- \${FL_KEPT_$v:-}"; [ -n "${1:-}" ] && { FL_TOP=$1; FL_HDR=$2; }
  # a daemon that runs, not a log an earlier round left
  [ -f "$FL_LOG" ] && [ -n "$(fl_daemon_pid)" ] || { echo "  shell: no running daemon of $v with a log ($FL_LOG): the fixture other-shell starts that daemon"; return 1; }
  fl_mark; echo "  the verbs now speak to $v"
}
fl_init() {
  fl_kgsl_count > /tmp/fl-kgsl0
  fl_oom_last > /tmp/fl-oom0
  FL_V0=$1
  fl_bind $1
  [ -x /tmp/finger ] || { echo "FATAL: no /tmp/finger (tools/device/finger/README.md)"; exit 2; }
  [ -x /tmp/fbstream ] || { echo "FATAL: no /tmp/fbstream (tools/device/finger/README.md)"; exit 2; }
  [ -f "$FL_LOG" ] || { echo "FATAL: no daemon log $FL_LOG (daemon-start.sh $FL_V first)"; exit 2; }
  # a script ended while the device was turned (the runner's ceiling between `turn left` and `turn up`) leaves the
  # device turned and this script upright in its geometry: its calibration tap would miss and stop the round (H-010)
  # ... and waits for the card's upright window, as the turned scripts do (the review 2026-11-27, J-018)
  if [ -f /tmp/fl-turned ] && [ -x /tmp/hwinput ]; then fl_turn up; fl_wait 'emitGeometry.* win=768x' 12 >/dev/null || sleep 2; fi
  fl_mark
}
fl_bind() {
  FL_V=$1
  case $FL_V in
    enyo)  FL_ID=net.riverstonerelay.jihad-browser;       FL_JOB=jihad;       FL_TOP0=82; FL_HEADER=0;;
    mochi) FL_ID=net.riverstonerelay.jihad-browser-mochi; FL_JOB=jihad-mochi; FL_TOP0=78; FL_HEADER=0;;
    mojo)  FL_ID=net.riverstonerelay.jihad-browser-mojo;  FL_JOB=jihad-mojo;  FL_TOP0=73; FL_HEADER=45;;
    *) echo "fl_init: unknown variant '$1'"; exit 2;;
  esac
  # FL_PLANT_TOP: a planted error in the table's page-top constant (the calibration's own test, R3)
  FL_TOP0=$((FL_TOP0 + ${FL_PLANT_TOP:-0})); FL_TOP=$FL_TOP0
  FL_APP=/media/cryptofs/apps/usr/palm/applications/$FL_ID; FL_STATE=/var/palm/jihad/$FL_V
  FL_LOG=${FL_LOG:-$FL_STATE/daemon-gpu.log}; FL_INJ=$FL_STATE/inject.cmd; FL_SYS=/var/log/messages
  FL_KEEP=${FL_KEEP:-/media/internal/.jihad-finger}; mkdir -p $FL_KEEP
  # the picker rule. Enyo and Mochi: the card's list opens under its <select>, the first row's centre FL_PICK0 px
  # under the select's centre, FL_PICKROW px a row (measured 2026-10-25). Mojo: a popup centred on the card area
  # wherever the select is — x FL_PICK_CX, the rows FL_PICKROW tall around y FL_PICK_CY (measured 2026-11-04 on
  # lists of 3 and 4 rows: 243..523 wide, rows' centres 480/531/582 and 454/505/556/607) — so fl_pick needs the
  # row count there; the daemon never counts that popup open (popups=0), the shown frame is its oracle
  # (the popup sits lower with the keyboard down and higher with it up: fl_pick measures its rows in the frame)
  case $FL_V in mojo) FL_PICK_CX=383; FL_PICK_CY=531; FL_PICKROW=51; FL_PICK0=0;; *) FL_PICK0=60; FL_PICKROW=44; FL_PICK_CX=0; FL_PICK_CY=0;; esac
}

# the shell's chrome controls (portrait screen px; measured on the 2026-11-04 screenshots of each shell on a page,
# checked by fl_chrome_check): the toolbar of Enyo and Mochi, Mojo's address bar (it scrolls away with the page: the
# card is put at its top first) and its bottom command bar
# the last row of Enyo's dialog: the column just inside its left edge is light only there, the page behind it dimmed
fl_dialog_last() {
  local r last n
  n=20; last=""     # the pipe stands before the card has drawn the dialog: two equal reads of a dialog's shape, 200 ms apart
  while [ $n -gt 0 ]; do
    r=$(/tmp/fbstream /tmp/fl-dlg -Q 238,82,242,1024 2>/dev/null | sed -n 's/.*light \([0-9]*\)-\([0-9]*\).*/\1 \2/p')
    if [ -n "$r" ] && [ "${r% *}" -ge 200 ] && [ "${r#* }" -le 880 ] && [ "$r" = "$last" ]; then echo "${r#* }"; return 0; fi
    last=$r; usleep 200000; n=$((n-1))
  done
  echo 591
}
# Mojo's sheet at rest: its top row, the only light thing over the dimmed page, read the same twice 200 ms apart
fl_dialog_mojo() {
  local r last n
  n=20; last=""
  while [ $n -gt 0 ]; do
    r=$(/tmp/fbstream /tmp/fl-dlg -Q 20,300,24,1024 2>/dev/null | sed -n 's/.*light \([0-9]*\)-.*/\1/p')
    [ -n "$r" ] && [ "$r" -ge 400 ] && [ "$r" = "$last" ] && { echo "$r"; return 0; }
    last=$r; usleep 200000; n=$((n-1))
  done
  echo 446
}
# the row of Mochi's dialog buttons: the middle of its blue OK, two equal reads 200 ms apart
fl_dialog_mochi() {
  local r last n a b
  n=20; last=""
  while [ $n -gt 0 ]; do
    r=$(/tmp/fbstream /tmp/fl-dlg -Q 610,90,614,800 2>/dev/null | sed -n 's/.*blue \([0-9]*\)-\([0-9]*\).*/\1 \2/p')
    if [ -n "$r" ] && [ "$r" = "$last" ]; then a=${r% *}; b=${r#* }; [ $((b - a)) -ge 25 ] && [ $((b - a)) -le 70 ] && { echo $(((a + b) / 2)); return 0; }; fi
    last=$r; usleep 200000; n=$((n-1))
  done
  echo 193
}
fl_chrome() {
  case $FL_V:$1 in
    enyo:back) echo 30 52;;  enyo:forward) echo 78 52;;  enyo:home) echo 130 52;;  enyo:address) echo 385 52;;
    enyo:reload) echo 582 52;; enyo:share) echo 640 52;; enyo:newcard) echo 690 52;; enyo:history) echo 740 52;;
    mochi:back) echo 28 52;; mochi:forward) echo 74 52;; mochi:home) echo 120 52;; mochi:address) echo 385 52;;
    mochi:reload) echo 596 52;; mochi:share) echo 646 52;; mochi:newcard) echo 692 52;; mochi:history) echo 738 52;;
    mojo:address) echo 385 51;; mojo:reload) echo 740 51;; mojo:back) echo 222 983;; mojo:forward) echo 276 983;;
    mojo:home) echo 330 983;; mojo:newcard) echo 384 983;; mojo:history) echo 438 983;; mojo:share) echo 492 983;;
    mojo:search) echo 546 983;;
    # Downloads from the history button: Enyo's toaster has it as the third tab icon, Mochi's and Mojo's button opens a
    # three-row menu (Bookmarks, History, Downloads) at the top right / above the bottom bar (measured 2026-11-08)
    enyo:downloads-tab) echo 708 55;; mochi:downloads-tab) echo 650 206;; mojo:downloads-tab) echo 552 979;;
    # Paste in the menu a hold on a field raises (measured 2026-11-16 on jihad-frame-field.html's kept frames): Enyo's
    # popup stands beside the held point, Mochi's sheet hangs under the toolbar, Mojo's submenu is centred in what the
    # keyboard leaves (Paste at 383,360 with the keyboard up, measured 2026-11-29 on jihad-image-one.html's editor and
    # agreeing with flash-clipboard-out's 331,360; without the keyboard it stood right of and above the held point)
    enyo:field-paste) echo $((FL_TX + 36)) $((FL_TY - 16));; mochi:field-paste) echo 143 193;; mochi:field-cancel) echo 601 297;; mojo:field-paste) if [ "$(fl_vkb)" = 1 ]; then echo 383 360; else echo $((FL_TX + 108)) $((FL_TY - 98)); fi;;
    # The entries of the menu a hold on an image raises (measured 2026-11-28 on T-693's touch probe's frames, a hold at
    # 120,250 on #plain of jihad-image-menu.html and on #linked of the kinds page). Enyo's popup stands beside the held
    # point, rows 44 px apart; Mochi's sheet hangs under the toolbar (a one-line title and address above its rows), rows
    # 48 px apart; Mojo's submenu is centred (no placeNear), rows 51 px apart. image-*: an image alone (Enyo and Mochi:
    # Copy Image, Copy Image Address, Copy To Photos, Share Image, Set Wallpaper; Mojo: Open Image in New Card first, no
    # Share Image). image-l-*: an image inside a link, the link's three entries first.
    enyo:image-copy) echo $((FL_TX + 92)) $((FL_TY - 9));; enyo:image-address) echo $((FL_TX + 92)) $((FL_TY + 35));;
    enyo:image-photos) echo $((FL_TX + 92)) $((FL_TY + 79));; enyo:image-wallpaper) echo $((FL_TX + 92)) $((FL_TY + 160));;
    mochi:image-copy) echo 384 220;; mochi:image-address) echo 384 268;; mochi:image-photos) echo 384 316;; mochi:image-wallpaper) echo 384 411;;
    mojo:image-copy) echo 383 480;; mojo:image-address) echo 383 531;; mojo:image-photos) echo 383 582;; mojo:image-wallpaper) echo 383 633;;
    enyo:image-l-copy) echo $((FL_TX + 92)) $((FL_TY + 123));; enyo:image-l-address) echo $((FL_TX + 92)) $((FL_TY + 167));;
    enyo:image-l-photos) echo $((FL_TX + 92)) $((FL_TY + 211));; enyo:image-l-wallpaper) echo $((FL_TX + 92)) $((FL_TY + 299));;
    mochi:image-l-copy) echo 384 364;; mochi:image-l-address) echo 384 412;; mochi:image-l-photos) echo 384 460;; mochi:image-l-wallpaper) echo 384 556;;
    mojo:image-l-copy) echo 383 556;; mojo:image-l-address) echo 383 607;; mojo:image-l-photos) echo 383 658;; mojo:image-l-wallpaper) echo 383 709;;
    # the card's dialog (a page's confirm/alert/prompt; measured 2026-11-05 on jihad-dialogs.html): Enyo a centred
    # popup, Mochi a box under the toolbar, Mojo a sheet at the bottom
    # Enyo's popup is centred and as tall as its text: its buttons counted from its last light row (fl_dialog_last)
    enyo:dialog-ok) echo 384 $(($(fl_dialog_last) - 71));; enyo:dialog-cancel|enyo:dialog-close) echo 384 $(($(fl_dialog_last) - 29));;
    # Mochi's box hangs under the toolbar and is as tall as its text: its button row found by the blue OK (fl_dialog_mochi)
    mochi:dialog-ok) echo 612 $(fl_dialog_mochi);; mochi:dialog-cancel) echo 523 $(fl_dialog_mochi);;
    # Mojo's sheet rises from the bottom: a tap while it slides lands on the wrong button (Cancel answered ACCEPT, 2026-11-05)
    mojo:dialog-ok) fl_dialog_mojo >/dev/null; echo 384 935;; mojo:dialog-cancel) fl_dialog_mojo >/dev/null; echo 384 990;;
    # the system's app menu (the app's name at the top left; measured 2026-11-05 on Mochi and Mojo, the same menu
    # in every shell), rows 48 px apart: on an http(s) page Find on Page, Reader View, Desktop Site, Settings, Print
    # (T-642/T-645 added the two on 2026-11-11, moving Settings and Print down two rows)
    *:appmenu) echo 50 14;; *:appmenu-find) echo 70 57;; *:appmenu-reader) echo 70 105;; *:appmenu-desktop) echo 70 153;;
    *:appmenu-settings) echo 51 201;; *:appmenu-print) echo 36 249;;
    # the find bar (cavekit-find-on-page.md; measured 2026-11-19 on luna screenshots, jihad-find.html): Enyo's at the
    # card's foot, standing on the keyboard while it is up (the window resizes while the bar shows); Mochi's a row under
    # the toolbar; Mojo's in its header
    enyo:find-prev) if [ "$(fl_vkb)" = 1 ]; then echo 600 700; else echo 600 990; fi;;
    enyo:find-next) if [ "$(fl_vkb)" = 1 ]; then echo 662 700; else echo 662 990; fi;;
    enyo:find-done) if [ "$(fl_vkb)" = 1 ]; then echo 726 700; else echo 726 990; fi;;
    mochi:find-prev) echo 608 98;; mochi:find-next) echo 666 98;; mochi:find-done) echo 732 98;;
    mojo:find-prev) echo 490 110;; mojo:find-next) echo 574 110;; mojo:find-done) echo 662 110;;
    # the hold menu's Find on Page on a page with no history (Select All, Reload, Add Bookmark, Find on Page; Mojo has no
    # Add Bookmark): Enyo's popup beside the held point, Mochi's sheet under the toolbar, Mojo's popup at the screen's
    # middle (measured 2026-11-19, a hold at 382,200)
    enyo:hold-find) echo $((FL_TX + 70)) $((FL_TY + 116));; mochi:hold-find) echo 384 364;; mojo:hold-find) echo 384 582;;
    # T-602's screen lock while a video plays: the button at the view's top right and the notice beside it (placed by
    # each shell's CSS, 2026-11-09; checked on the screen-lock script's shots)
    enyo:lock-button|mochi:lock-button) echo 732 116;; mojo:lock-button) echo 732 124;;
    enyo:lock-notice|mochi:lock-notice) echo 630 116;; mojo:lock-notice) echo 630 123;;
    # the address field's Cut / Copy / Paste popup (a second tap on the focused field; Mojo's field has none: one tap
    # selects, typing replaces)
    enyo:cutcopy-cut) echo 275 111;; enyo:cutcopy-copy) echo 342 111;; enyo:cutcopy-paste) echo 409 111;;
    mochi:cutcopy-cut) echo 229 108;; mochi:cutcopy-copy) echo 296 108;; mochi:cutcopy-paste) echo 363 108;;
    # the system keyboard's special keys (fb0; the same in every shell; fl_kb_key has the letters)
    *:kb-hide) echo 732 993;; *:kb-backspace) echo 732 813;; *:kb-shift) echo 34 933;; *:kb-enter) echo 715 873;; *:kb-space) echo 384 993;;
    # the padlock on an https page, and the SSL dialog of a host with a questionable certificate (measured 2026-11-05 on
    # self-signed.badssl.com: Enyo a box mid-screen, Mochi a box under the toolbar, Mojo a sheet at the bottom)
    enyo:padlock) echo 184 54;; mochi:padlock) echo 172 53;; mojo:padlock) echo 27 51;;
    # The login offer (cavekit-login-autofill.md R1, T-682..T-684; measured 2026-11-28 on T-686's probe2 frames, an http
    # page): the key stands where the padlock does, and its sheet hangs under the bar with Save, Never for this site and
    # Not now one under another (Enyo's at the key's right, Mochi's and Mojo's at the bar's left)
    enyo:login-key) echo 186 55;; mochi:login-key) echo 172 54;; mojo:login-key) echo 28 52;;
    enyo:login-save) echo 286 184;; enyo:login-never) echo 286 226;; enyo:login-later) echo 286 268;;
    mochi:login-save) echo 148 192;; mochi:login-never) echo 148 240;; mochi:login-later) echo 148 290;;
    mojo:login-save) echo 148 188;; mojo:login-never) echo 148 244;; mojo:login-later) echo 148 302;;
    # the sheet's Not now with the device turned left, in the panel's upright pixels (the finger's), read off
    # site-logins-reach's sheet-landscape screen frames (suite7b, 2026-11-29): the button's middle in each shell
    enyo:login-later-left) echo 268 738;; mochi:login-later-left) echo 289 876;; mojo:login-later-left) echo 302 878;;
    # bookmarks (T-686 R3.5), read off bookmark-look's screen frames (2026-11-29): "Add Bookmark" in the share button's
    # menu; the history button's "Bookmarks" (Enyo's panel opens on its bookmarks tab: the tab itself, tapped again)
    enyo:bm-add) echo 542 100;; mochi:bm-add) echo 618 110;; mojo:bm-add) echo 596 876;;
    enyo:bm-menu) echo 510 56;; mochi:bm-menu) echo 598 108;; mojo:bm-menu) echo 524 876;;
    # the bookmarks list's first row, the newest (bookmark-look2's frames; Mojo's below its header's spacer, 2026-11-29)
    enyo:bm-row1) echo 560 110;; mochi:bm-row1) echo 250 120;; mojo:bm-row1) echo 300 118;;
    enyo:ssl-always) echo 293 547;; enyo:ssl-once) echo 473 547;; enyo:ssl-deny) echo 653 547;;
    # Mochi's certificate dialog grows with its message: two lines put its buttons at y 228-268 (an IP host, 2026-11-29),
    # three at 250-290 (self-signed.badssl.com, 2026-11-05); 259 is inside both
    mochi:ssl-deny) echo 309 259;; mochi:ssl-once) echo 442 259;; mochi:ssl-always) echo 579 259;;
    mojo:ssl-always) echo 384 880;; mojo:ssl-once) echo 384 935;; mojo:ssl-deny) echo 384 990;;
    # the proxy's login dialog (measured 2026-11-05): Enyo's centres in what the keyboard leaves, so these are its places
    # with the keyboard down (its script drops the keyboard between fields); Mojo's sheet comes up with the keyboard up
    enyo:auth-user) echo 384 520;; enyo:auth-pass) echo 384 566;; enyo:auth-ok) echo 453 608;; enyo:auth-cancel) echo 313 608;;
    mochi:auth-user) echo 383 208;; mochi:auth-pass) echo 383 250;; mochi:auth-ok) echo 612 297;; mochi:auth-cancel) echo 523 297;;
    # Mojo's login sheet stands on the keyboard when that is up and at the bottom when not: counted from its measured top
    mojo:auth-user) echo 383 $(($(fl_dialog_mojo) + 80));; mojo:auth-pass) echo 383 $(($(fl_dialog_mojo) + 131));;
    mojo:auth-ok) echo 383 $(($(fl_dialog_mojo) + 198));; mojo:auth-cancel) echo 383 $(($(fl_dialog_mojo) + 253));;
    *:usbclose) echo 583 232;;   # the system's "Connected" alert's Close after a LunaSysMgr restart (fb0)
    *) echo "fl_chrome: no '$1' in the $FL_V table" >&2; return 1;;
  esac
}

# --- marks and waits ---------------------------------------------------------------------------------------------
# A file's size from its listing (2026-12-01, T-584): this busybox's `wc -c < FILE` reads the whole file, and the marks
# and waits below read the daemon's log (up to 2 MB before it rotates) and the syslog five times a second: some 450 ms
# of a core each time at nice -1, above the browser's nice 5, before every tap of a timed script (docs/rounds/
# t584-2026-11-27, probe35). There is no stat(1) here; the listing's fifth field is the size. 0 for no file.
fl_fsize() { set -- $(ls -ln "$1" 2>/dev/null); echo ${5:-0}; }
fl_mark() { FL_B=$(fl_fsize $FL_LOG); FL_BO=$(ls -l $FL_LOG.old 2>/dev/null); if [ -f $FL_SYS ]; then FL_SB=$(fl_fsize $FL_SYS); else FL_SB=0; fi; }
# The daemon's log rotates in place at 2 MB (the old lines to .old, the file cut to nothing): a file shorter than the
# mark is that, and what came since the mark is the old file's rest and the new file whole. A ten minute script
# meets one rotation; read as "nothing since the mark" it failed four of nine cycle runs on a load that had come
# (docs/rounds/t580-2026-11-24/).
# A new file that has grown past the mark again is no shorter than it: the old generation's listing (its size and
# time), noted at the mark, says a rotation came between (the review of 2026-11-24, F-006: 2 MB between a mark and
# its read, which the verify mode's lines reach). The old file's rest is counted from its END: this busybox's
# `tail -c +N` skips some 8 KB whatever N is (found 2026-11-14 in game-round.py).
fl_since() {
  local L O
  # THE LOG'S SIZE IS READ LAST, WITH NOTHING BETWEEN IT AND THE TAIL. `tail -c N` takes the file's last N bytes as it
  # is when tail opens it, and under a playing movie the log grows by some 18 KB a second: whatever is done between the
  # size's reading and the tail moves the window forward and drops the bytes just after the mark, where an inject's
  # answer stands. The rotation's look stood there at first (a listing, and the old file's 2 MB counted): every third
  # answer was missed and the first script on the device ran ten minutes into a syntax error (2026-11-24, run7's
  # own check). So the old file is listed first, and counted only when its listing changed.
  O=0; L=$(ls -l $FL_LOG.old 2>/dev/null)
  [ "$L" != "${FL_BO:-}" ] && [ -f $FL_LOG.old ] && O=$(fl_fsize $FL_LOG.old)
  E=$(fl_fsize $FL_LOG)
  # (the daemon copies the log to .old and then cuts it: while the copy is being made the listing has changed and the
  # log is still whole, so a changed listing counts only once the log is the smaller of the two)
  if [ "$E" -lt "$FL_B" ] || [ "$E" -lt "$O" ]; then
    [ -f $FL_LOG.old ] && { O=$(fl_fsize $FL_LOG.old); [ "$O" -gt "$FL_B" ] && tail -c $((O - FL_B)) $FL_LOG.old; }
    cat $FL_LOG
  elif [ "$E" -gt "$FL_B" ]; then tail -c $((E - FL_B)) $FL_LOG; fi
}
# the syslog rotates under a round (messages -> messages.0 and a new file): a file shorter than the mark is read whole
fl_syssince() { [ -f $FL_SYS ] || return 0; E=$(fl_fsize $FL_SYS); if [ "$E" -lt "$FL_SB" ]; then cat $FL_SYS; elif [ "$E" -gt "$FL_SB" ]; then tail -c $((E - FL_SB)) $FL_SYS; fi; }
# the last line matching PATTERN since the mark, within BOUND seconds (five reads a second); 1 when none came
fl_wait() {
  local n m
  n=$(( ${2:-5} * 5 ))
  while [ $n -gt 0 ]; do
    if [ "${3:-}" = sys ]; then m=$(fl_syssince | grep -a "$1" | tail -1); else m=$(fl_since | grep -a "$1" | tail -1); fi
    [ -n "$m" ] && { echo "$m"; return 0; }
    usleep 200000; n=$((n-1))
  done
  return 1
}
# the card's own word since the mark: an image entry's toast, which each card logs as "[word] TEXT" (JihadToast): the
# system log's line of THIS interface's card (its id and a colon: Enyo's id begins the other two's), within BOUND s
fl_wait_word() { fl_wait "$FL_ID: .*\[word\] $1" "${2:-5}" sys; }
# a line of this card with TEXT in the system log since the mark (fl_wait_card TEXT [BOUND]: the card's own say, T-720)
fl_wait_card() { fl_wait "$FL_ID: .*$1" "${2:-5}" sys; }
# the card's word NOT said: no card of the browser (any shell's id, so one card may not speak for another's page) logs
# "[word] TEXT" since the mark, looked for each second until SECS from now (cavekit-email-phone-links.md R7: a page's
# script makes no card say a refusal). 0 when none came, 1 (the line printed) when one did; the mark stays as it was
fl_wait_quiet_word() { # TEXT [SECS]
  local m t0
  t0=$(cut -d. -f1 /proc/uptime)
  while :; do
    m=$(fl_syssince | grep -a "jihad-browser[a-z-]*: .*\[word\] $1" | tail -1)
    [ -n "$m" ] && { echo "$m"; return 1; }
    [ $(( $(cut -d. -f1 /proc/uptime) - t0 )) -ge ${2:-5} ] && break
    sleep 1
  done
  return 0
}
# the absence of a line for SECS (a check on what must not happen: a video starting by itself): 0 when PATTERN never
# came since the mark within SECS, 1 (the line printed) when it did
# BY THE CLOCK, and each look at what came since the look before. It counted its looks, a second's sleep after
# each, and every look read everything since the mark again: a wait of 600 s beside a playing movie read megabytes a
# look and took 930 s (2026-11-25: the ten minute music player's track of 630 s was over before the check after the
# wait), and the reading itself was work beside the thing measured. The mark is as it was when the wait ends.
fl_wait_quiet() {
  local m b0 bo0 t0 now
  b0=$FL_B; bo0=${FL_BO:-}; t0=$(cut -d. -f1 /proc/uptime)
  while :; do
    fl_since > /tmp/fl-quiet.new          # in this shell: E is the size it read to
    m=$(grep -a "$1" /tmp/fl-quiet.new | tail -1)
    [ -n "$m" ] && { echo "$m"; FL_B=$b0; FL_BO=$bo0; rm -f /tmp/fl-quiet.new; return 1; }
    # the next look begins 8 KB before this one's end, never before the wait's own mark (the review 2026-11-27,
    # H-005): fl_since's tail takes the file's end as it is a moment after the size was read, so a look that began
    # exactly where the last one's reading ended could leave the bytes written between the two to neither. A line
    # seen twice is nothing to a check of absence.
    if [ $E -gt $((b0 + 8192)) ]; then FL_B=$((E - 8192)); else FL_B=$b0; fi
    FL_BO=$(ls -l $FL_LOG.old 2>/dev/null)
    now=$(cut -d. -f1 /proc/uptime)
    [ $((now - t0)) -ge ${2:-10} ] && break
    sleep 1
  done
  FL_B=$b0; FL_BO=$bo0; rm -f /tmp/fl-quiet.new
  return 0
}
# one command at a time: the daemon reads the file whole, then removes it; a command written over one not yet taken
# lost it (2026-11-29, site-logins-two-cards in Mojo: `inject target first` overwritten by the next wait's gettext
# before the daemon's tick, so the readers stayed on the newest card). The previous one is waited for (3 s at most:
# no daemon takes it), and the file appears whole (written beside it, then renamed).
fl_inject() {
  local n=30
  while [ -e $FL_INJ ] && [ $n -gt 0 ]; do usleep 100000; n=$((n-1)); done
  umask 077; echo "$1" > $FL_INJ.new && mv -f $FL_INJ.new $FL_INJ
}
# a command and its answer line (the mark set first)
fl_ask() { fl_mark; fl_inject "$1"; fl_wait "$2" ${3:-5}; }

# --- the oracles ------------------------------------------------------------------------------------------------
# "docX docY W H cardX cardY sX sY cX cY": the element's document rect (its viewport rect plus the engine's scroll),
# the card's scroll, the engine's scroll, the centre (document px). Nothing (1) when there is no such element.
fl_drag_off() { # SEL DX0 DY0 DX1 DY1 [MS]: a drag between two offsets in document px from the element's top left (a slider's thumb)
  local r p0 p1
  fl_bring "$1" || { echo "  drag: no element $1"; return 1; }
  r=$(fl_screen_rect "$1") || return 1; set -- "$1" "$2" "$3" "$4" "$5" "${6:-600}" $r
  p0=$(awk -v x=$7 -v y=$8 -v dx=$2 -v dy=$3 -v z=$(fl_zoom) 'BEGIN { printf "%d %d", x + dx * z + 0.5, y + dy * z + 0.5 }')
  p1=$(awk -v x=$7 -v y=$8 -v dx=$4 -v dy=$5 -v z=$(fl_zoom) 'BEGIN { printf "%d %d", x + dx * z + 0.5, y + dy * z + 0.5 }')
  local b; b=$(fl_card_scroll)
  echo "  drag on $1 from $p0 to $p1 ($6 ms)"; /tmp/finger drag $p0 $p1 $6; fl_wait_settled 6; fl_moved "$b"
}
fl_rect() {
  local l r
  l=$(fl_ask "rect $1" 'inject rect ' 5) || return 1
  r=$(echo "$l" | awk '{ for (i = 1; i <= NF; i++) {
      if ($i ~ /^scroll=/) split(substr($i, 8), s, ","); else if ($i ~ /^rect=/) split(substr($i, 6), r, ",");
      else if ($i ~ /^[0-9]+x[0-9]+$/) split($i, w, "x"); else if ($i ~ /^center=/) split(substr($i, 8), c, ",");
      else if ($i ~ /^card=/) split(substr($i, 6), k, ","); }
    if (r[1] != "" && w[1] != "") print r[1] + s[1], r[2] + s[2], w[1], w[2], k[1] + 0, k[2] + 0, s[1] + 0, s[2] + 0, c[1] + s[1], c[2] + s[2] }')
  [ -n "$r" ] || return 1
  echo "$r"
}
# the element's text: gettext takes a bare CSS selector (rect's "sel:" and id forms are mapped onto it)
fl_text() {
  local q l
  case "$1" in sel:*) q=${1#sel:};; anon:*) echo "(gettext has no anon: form)"; return 1;; *) q="#$1";; esac
  l=$(fl_ask "gettext $q" 'inject gettext ' 5) || return 1; echo "$l" | sed 's/.* = \[\(.*\)\]$/\1/'
}
fl_pref() { local l; l=$(fl_ask "getpref $1 $2" 'inject getpref ' 5) || return 1; echo "$l" | sed 's/.* = \[\(.*\)\]$/\1/'; }
fl_popups() { local l; l=$(fl_ask "popups" 'inject popups=' 3) || return 1; echo "$l" | sed 's/.*popups=\([0-9]*\).*/\1/'; }
fl_zoom() { local z; z=$(grep -a 'painted shmid' $FL_LOG | tail -1 | sed -n 's/.*mZoom=\([0-9.]*\).*/\1/p'); echo "${z:-1.0000}"; }
# the URL: the last titleAndUrl line (a page back from the back-forward cache sends one, and no load done)
fl_url() {
  local u
  u=$(grep -a 'titleAndUrl ' $FL_LOG | tail -1 | sed -n 's/.* uri=\(.*\) back=.*/\1/p')
  [ -n "$u" ] || u=$(grep -a 'load done uri=' $FL_LOG | tail -1 | sed 's/.*load done uri=//')
  echo "$u"
}
fl_wait_url() { # PART [BOUND]
  local n u; n=$(( ${2:-10} * 3 ))
  while [ $n -gt 0 ]; do u=$(fl_url); case "$u" in *"$1"*) echo "$u"; return 0;; esac; usleep 300000; n=$((n-1)); done
  return 1
}
# the zoom asked for last (a pinch sends many); fl_zoom is the zoom of the last frame painted
fl_zoom_asked() { grep -a 'setZoomAndScroll zoom=' $FL_LOG | tail -1 | sed -n 's/.*zoom=\([0-9.]*\) .*/\1/p'; }
fl_card_scroll() { set -- $(fl_rect "sel::root") || return 1; echo "$5 $6"; }   # :root: a XUL page has no body, and an empty answer read as a card that moved
# the keyboard now: 1 up, 0 down — the window server's last IME line for this app (the daemon's last editorFocused
# line while the syslog is away). A tap on a field raises it and it covers the screen's lower 290 rows: the rows a
# finger can reach end at 600 while it is up (fl_bring; Enyo lost taps at 771 and 849, Mojo one at 673), and a check
# that needs it down says so
fl_kb() {
  local v
  [ -f $FL_SYS ] && v=$(grep -a "IME: Window got focus change in sysmgr $FL_ID focused:" $FL_SYS | tail -1 | sed -n 's/.*focused: \([01]\).*/\1/p')
  [ -n "$v" ] || v=$(grep -a 'editorFocused=' $FL_LOG | tail -1 | sed -n 's/.*editorFocused=\([01]\).*/\1/p')   # the syslog rotates
  echo "${v:-0}"
}
# the system keyboard on the screen: a field focused (fl_kb) and no hardware keyboard, which keeps it down (the emulated
# one of kernel-kbd: Enyo's find bar stood at the card's foot, not on a keyboard, find round 2026-11-19)
fl_vkb() { [ "$(fl_kb)" = 1 ] && ! grep -q 'Jihad Test Keyboard' /proc/bus/input/devices 2>/dev/null && echo 1 || echo 0; }
# the last clickAt since the mark: "x y" (document px)
fl_last_hit() { fl_since | grep -a 'clickAt x=' | tail -1 | sed -n 's/.*clickAt x=\(-*[0-9]*\) y=\(-*[0-9]*\).*/\1 \2/p'; }

# --- the geometry (R3) -------------------------------------------------------------------------------------------
# the screen point of a document point: X = docX * zoom - cardX; Y = top + docY * zoom - cardY - header, the header
# Mojo's address bar while it is scrolled away (FL_HDR)
fl_hdr() { [ "$FL_HDR" = 1 ] && echo $FL_HEADER || echo 0; }
# the card's scroll comes in page units (the daemon's debugCardScroll divides by the zoom), so it is scaled with the page:
# x*z - kx put a zoomed column 490 px right of where it stood (T-643's first run, 2026-11-12); at zoom 1 the two agree
# THE TURNED CARD (cavekit-flash.md R11, T-581). The finger and the frame reader speak the panel's upright pixels
# whichever way the device is held. Turned, the card's window is 1024 wide and its page area begins the same number
# of rows under the screen's top edge as upright (the status bar and the shell's bar), but that top edge is the
# panel's left side (turned left) or its right side (turned right). With u, v a point's place in the page area
# (u along the page's width, v down from the page area's top), read off the two landscape frames of
# docs/rounds/review-2026-11-24/first/kept (the movie at 40,40 stood at panel x 122, y 983 down to 683, turned
# left; at x 646 down to 421, y 40 to 340, turned right):
#   up     x = u              y = top + v
#   left   x = top + v        y = 1023 - u
#   right  x = 767 - top - v  y = u        (767: the page area's row 0 is the panel's last column but the bar's;
#                                           768 put every right-turned point one column into the bar, the review
#                                           2026-11-27 H-008, measured on two kept frames)
#   down   x = 767 - u        y = 1023 - top - v   (by the pattern of the two landscapes; not yet read off a frame)
# FL_ORIENT is set by fl_turn. What knows only the upright card stays upright's: the chrome table, the keyboard, the
# scroll indicator's column, the calibration.
fl_phys() { # u v -> the panel's x y
  case ${FL_ORIENT:-up} in
    left)  echo "$((FL_TOP + $2)) $((1023 - $1))";;
    right) echo "$((767 - FL_TOP - $2)) $1";;
    down)  echo "$((767 - $1)) $((1023 - FL_TOP - $2))";;
    *)     echo "$1 $((FL_TOP + $2))";;
  esac
}
fl_to_uv() { # docX docY cardX cardY -> u v
  awk -v x=$1 -v y=$2 -v kx=$3 -v ky=$4 -v z=$(fl_zoom) -v h=$(fl_hdr) \
    'function fl(a,  b) { b = int(a); return b > a ? b - 1 : b }
     BEGIN { printf "%d %d\n", fl((x - kx) * z + 0.5), fl((y - ky) * z - h + 0.5) }'
}
fl_to_screen() { # docX docY cardX cardY
  fl_phys $(fl_to_uv "$@")
}
fl_screen() { set -- $(fl_rect "$1") || return 1; fl_to_screen $9 ${10} $5 $6; }
# "X0 Y0 X1 Y1": the element's screen rect
fl_screen_rect() {
  local a b
  set -- $(fl_rect "$1") || return 1
  a=$(fl_to_screen $1 $2 $5 $6); b=$(fl_to_screen $(($1 + $3)) $(($2 + $4)) $5 $6)
  # turned, the element's two corners are no longer its top left and bottom right on the panel
  set -- $a $b
  [ $1 -gt $3 ] && set -- $3 $2 $1 $4; [ $2 -gt $4 ] && set -- $1 $4 $3 $2
  echo "$1 $2 $3 $4"
}
# "u0 v0 u1 v1": the element's rect in the page area (fl_phys turns a point of it into the panel's)
fl_uv_rect() {
  local a b
  set -- $(fl_rect "$1") || return 1
  a=$(fl_to_uv $1 $2 $5 $6); b=$(fl_to_uv $(($1 + $3)) $(($2 + $4)) $5 $6); echo "$a $b"
}
# the page's top on the screen, measured: a tap on the element's centre aimed with the table's constant, the clickAt
# read back; prints "measured aimedY clickY" — nothing (1) when the tap reached no clickAt
fl_measure_top() {
  local p ky l got
  fl_bring "$1" || return 1
  set -- $(fl_rect "$1") || return 1
  p=$(fl_to_screen $9 ${10} $5 $6); ky=$6
  fl_mark; /tmp/finger tap $p
  l=$(fl_wait 'clickAt x=' 4) || return 1
  got=$(echo "$l" | sed -n 's/.*clickAt x=\(-*[0-9]*\) y=\(-*[0-9]*\).*/\2/p')
  set -- $p
  awk -v ty=$2 -v got=$got -v ky=$ky -v z=$(fl_zoom) -v h=$(fl_hdr) 'BEGIN { printf "%d %d %d\n", ty - (got - ky) * z + h + 0.5, ty, got }'
}
# the page top as the model has it now, against a tap: the header rule and the card's scroll checked after a gesture
fl_check_top() { # NAME SEL [TOL]
  local m d ev
  m=$(fl_measure_top "$2") || { fl_check FAIL "$1" "the tap on $2 reached no clickAt"; return 1; }
  set -- "$1" "$2" "${3:-10}" $m
  d=$(fl_abs $(($4 - FL_TOP))); ev="the page's top measured $4 (the tap at y $5 landed on document y $6), the model says $FL_TOP (header hidden: $FL_HDR)"
  if [ $d -le $3 ]; then fl_check ok "$1" "$ev"; else fl_check FAIL "$1" "$ev"; fi
}
# R3's calibration: the table's constant checked by one tap before any test; a disagreement stops the round
fl_calibrate() {
  local tol m d
  tol=${2:-10}
  fl_pull_header   # Mojo: the bar back first (a session may start where the last one left the page)
  m=$(fl_measure_top "$1") || { echo "CALIBRATION FAIL ($FL_V): the tap on $1 aimed with the page top $FL_TOP0 reached no clickAt — the round stops"; fl_keep calibration; exit 3; }
  set -- $m
  d=$(($1 - FL_TOP0)); [ $d -lt 0 ] && d=$((-d))
  if [ $d -gt $tol ]; then
    echo "CALIBRATION FAIL ($FL_V): the page's top measured $1 on the screen (the tap at y $2 landed on document y $3), the table says $FL_TOP0: off by $d px — the round stops"
    fl_keep calibration
    exit 3
  fi
  FL_TOP=$1
  echo "calibrated ($FL_V): the page's top on the screen $FL_TOP (the table said $FL_TOP0, the tap at y $2 landed on document y $3)"
}

# --- gestures with their marks ---------------------------------------------------------------------------------
# the card scrolled so the element sits in the middle of what a finger can reach (outside rows 120..880, or
# 120..600 with the keyboard up), settled
fl_bring() {
  local p want lim mid
  fl_pinch_moved
  set -- $(fl_rect "$1") || return 1
  # turned, the panel's y is the page's horizontal axis: this test and its scroll are the upright card's (H-006).
  # A turned script's element must be in view already; the tap itself follows the turn (fl_phys). One that is not
  # is said and refused, not tapped off the card (J-019): its centre in the card's own view, the turned card's size.
  if [ "${FL_ORIENT:-up}" != up ]; then
    set -- $(fl_to_uv $9 ${10} $5 $6) ${FL_ORIENT}
    case $3 in down) want="768 $((1024 - FL_TOP))";; *) want="1024 $((768 - FL_TOP))";; esac
    set -- $1 $2 $want
    if [ $1 -lt 0 ] || [ $2 -lt 0 ] || [ $1 -ge $3 ] || [ $2 -ge $4 ]; then
      echo "  (turned: the element's centre $1,$2 is outside the card's view ${3}x$4; a turned script's element must be in view)"
      return 1
    fi
    return 0
  fi
  p=$(fl_to_screen $9 ${10} $5 $6); set -- $p $6
  if [ "$(fl_kb)" = 1 ]; then lim=600; mid=350; else lim=880; mid=500; fi   # the keyboard's reach: Mojo's took a tap at 673
  if [ $2 -lt 120 ] || [ $2 -gt $lim ]; then
    # the card's scroll reads in page units, cardscroll takes screen px: scaled by the zoom (2026-11-12)
    want=$(awk -v ky=$3 -v sy=$2 -v mid=$mid -v z=$(fl_zoom) 'BEGIN { printf "%d", ky * z + sy - mid + 0.5 }'); [ $want -lt 0 ] && want=0
    fl_card_to $want
  fi
}
fl_wait_settled() { # the card's scroll read twice the same, BOUND s at most
  local n last cur
  n=$(( ${1:-5} * 3 )); last=
  while [ $n -gt 0 ]; do cur=$(fl_card_scroll); [ -n "$cur" ] && [ "$cur" = "$last" ] && return 0; last=$cur; usleep 300000; n=$((n-1)); done
  echo "  (the card's scroll did not settle: $last)"; return 1
}
# a cardscroll that moves the view hides Mojo's bar; one to where the view already is moves nothing (measured 2026-11-04:
# the bar stayed after "cardscroll 0 0" on an unscrolled page, went after "cardscroll 0 300" and stayed away after the
# "cardscroll 0 0" that followed)
fl_card_to() { set -- $1 $(fl_card_scroll); [ "$1" != "${3:-}" ] && FL_HDR=1; fl_inject "cardscroll 0 $1"; usleep 300000; fl_wait_settled 5; }
# Mojo's address bar goes with the page only when the card scrolls: a drag that stays on a control (a slider) leaves it
# showing, and counting it gone put the scrubber's drag 46 px above the control bar (T-598, 2026-11-13)
fl_moved() { [ "$(fl_card_scroll)" != "$1" ] && FL_HDR=1; return 0; }   # BEFORE: the card's scroll before the gesture
# a pinch on Mojo keeps the card's scroll before it (FL_PB, finger-run's pinch); once its zoom has settled (wait zoom,
# wait settled, or the next element's tap) a card that moved hid the bar as a drag does (docs/rounds/t679-2026-11-27)
FL_PB=""
fl_pinch_moved() { [ -n "$FL_PB" ] || return 0; fl_moved "$FL_PB"; FL_PB=""; }
fl_drag() { local b; b=$(fl_card_scroll); /tmp/finger drag $1 $2 $3 $4 ${5:-600}; fl_wait_settled 6; fl_moved "$b"; }
fl_flick() { local b; b=$(fl_card_scroll); /tmp/finger flick $1 $2 $3 $4 ${5:-160}; fl_wait_settled 10; fl_moved "$b"; }
# the slow human's drags (T-565): a slow drag at 2 px a scan (the panel's 100 Hz: 200 px a second), a jittered path
# (+-2 px each way on every scan), a drag that pauses mid-way (PAUSE ms, 700 by default); each settled after
fl_drag_slow() { local b; b=$(fl_card_scroll); /tmp/finger drag $1 $2 $3 $4 $(( ( ($4 - $2) < 0 ? ($2 - $4) : ($4 - $2) ) * 5 )); fl_wait_settled 8; fl_moved "$b"; }
fl_drag_jitter() { local b; b=$(fl_card_scroll); FINGER_JITTER=2 /tmp/finger drag $1 $2 $3 $4 ${5:-600}; fl_wait_settled 6; fl_moved "$b"; }
fl_drag_paused() { local b; b=$(fl_card_scroll); FINGER_PAUSE_MS=${5:-700} /tmp/finger drag $1 $2 $3 $4 ${6:-600}; fl_wait_settled 6; fl_moved "$b"; }
# the frame sampler over the gestures that follow (T-565, R6: the stream's numbers in the report): the stream under
# /media/internal/.jihad-finger/stream.fbs, the finger's trace joined; fl_stream_stop waits for it
fl_stream_start() { # [SECONDS] [fbstream options...]
  local s; s=${1:-30}; shift 2>/dev/null; mkdir -p $FL_KEEP; rm -f $FL_KEEP/stream.fbs $FL_KEEP/stream.fin $FL_KEEP/stream.fbs.crops
  /tmp/fbstream $FL_KEEP/stream.fbs -s $s -f $FL_KEEP/stream.fin "$@" > /tmp/fl-stream.out 2>&1 & FL_SP=$!
  export FINGER_TRACE=$FL_KEEP/stream.fin; usleep 500000; echo "  stream on for $s s ($*)"
}
fl_stream_stop() {
  [ -n "${FL_SP:-}" ] && { kill $FL_SP 2>/dev/null; wait $FL_SP 2>/dev/null; }; unset FINGER_TRACE FL_SP; echo "  stream: $(cat /tmp/fl-stream.out 2>/dev/null | head -1 | cut -c1-160)"
  # a stream started with -X RECT (fbstream: the rectangle at every sample): kept as the script's K-th, the finger's
  # trace beside it, for the host (T-724: tools/host/mojo-icons/bar-read.py's `change`)
  if [ -s $FL_KEEP/stream.fbs.crops ]; then
    FL_SK=$((${FL_SK:-0} + 1)); mv $FL_KEEP/stream.fbs.crops $FL_KEEP/crops-$FL_SK.crops; cp $FL_KEEP/stream.fin $FL_KEEP/crops-$FL_SK.fin 2>/dev/null
    echo "  crops kept: $FL_KEEP/crops-$FL_SK.crops"
  fi
}
# Mojo's bottom bar kept for the host's reader (T-724, `icons NAME`): the shown frame whole, as a failed check's is; the
# runner keeps the bar's rows of it without loss (tools/host/mojo-icons/bar-read.py reads them)
fl_icons() { fl_keep "icons-$1"; }
# a button held under the finger and its frame kept meanwhile (`press X Y NAME`): the finger down 1.5 s, the frame kept
# 0.9 s in, then the finger slid up off the bar and lifted there, so Mojo sends no tap (finger.c `press`)
fl_press() { # X Y NAME
  local p
  /tmp/finger press $1 $2 1500 $1 $(($2 - 140)) & p=$!
  usleep 900000; fl_keep "icons-$3"; wait $p; usleep 400000; echo "  pressed at $1,$2 (no tap: lifted off it)"
}
# the daemon stopped as upstart stops it (SIGTERM) and started again on the same page: a persistence check's restart
# (/tmp/fl-daemon-start.sh is daemon-start.sh, put there by the runner; KEEP=1 leaves the profile and the log alone)
fl_daemon_restart() { # URL
  [ -x /tmp/fl-daemon-start.sh ] || [ -f /tmp/fl-daemon-start.sh ] || { echo "  restart: no /tmp/fl-daemon-start.sh"; return 1; }
  KEEP=1 sh /tmp/fl-daemon-start.sh $FL_V "$1" 2>&1 | sed 's/^/  restart: /'; fl_mark
}
# Mojo's address bar back: the card at the page's top, then a drag down there (120 px, more than the bar)
fl_pull_header() { [ $FL_HEADER -gt 0 ] || return 0; fl_card_to 0; /tmp/finger drag 480 300 480 420 300; FL_HDR=0; FL_PB=""; fl_wait_settled 5; }
fl_tap_at() { # X Y: a tap, the clickAt read back into FL_HIT (document px); 1 when none
  local l t0
  FL_TX=$1; FL_TY=$2; fl_mark; t0=$(fl_cs); /tmp/finger tap $1 $2
  # 8 s, and the time it took said (t714 m12-m14, 2026-12-07: after another app's return and a drag the tap's clickAt
  # came past the 4 s this waited, the link followed all the same; how late is the measure)
  l=$(fl_wait 'clickAt x=' 8) || { FL_HIT=""; echo "  tap at $1,$2: no clickAt in 8 s"; return 1; }
  FL_HIT=$(echo "$l" | sed -n 's/.*clickAt x=\(-*[0-9]*\) y=\(-*[0-9]*\).*/\1 \2/p'); echo "  tap at $1,$2 -> clickAt $FL_HIT, seen $(( ($(fl_cs) - t0) * 10 )) ms after the tap"
}
fl_tap_off() { # SEL DX DY: a tap at an offset in document px from the element's top left (a field inside a frame the rect cannot see)
  local p r
  fl_bring "$1" || { echo "  tap: no element $1"; FL_HIT=""; return 1; }
  r=$(fl_screen_rect "$1") || return 1; set -- "$1" "$2" "$3" $r
  p=$(awk -v x=$4 -v y=$5 -v dx=$2 -v dy=$3 -v z=$(fl_zoom) 'BEGIN { printf "%d %d\n", x + dx * z + 0.5, y + dy * z + 0.5 }'); fl_tap_at $p
}
# a tap on an element's centre with NO clickAt awaited: a control the daemon reports as interactive (a button in a
# video's bar) takes the pen pair itself and the adapter sends no clickAt for it; the caller's wait is the mark
fl_touch() { # SEL
  local p
  fl_bring "$1" || { echo "  touch: no element $1"; return 1; }
  p=$(fl_screen "$1") || return 1; fl_mark; /tmp/finger tap $p; echo "  touch $1 at $p"
}
fl_tap() { # SEL
  local p
  fl_bring "$1" || { echo "  tap: no element $1"; FL_HIT=""; return 1; }
  p=$(fl_screen "$1") || return 1; fl_tap_at $p
}
# the system keyboard (fb0, the same in every shell; measured 2026-11-05): the rows at y 759 (digits), 813, 873, 933,
# 993; a key every 70 px in the letter rows from x 34 (q) / 69 (a) / 104 (z), every 64 px in the digit row from 34
fl_kb_key() { # CHAR -> "X Y"
  local c i row x0 pitch
  c=$1
  case "$c" in
    " ") echo 384 993; return;; .) echo 662 933; return;; ,) echo 592 933; return;; -) echo 662 993; return;;
    /) echo 244 993; return;; "'") echo 592 993; return;; [0-9]) i=$(( (${c#0} + 9) % 10 )); [ "$c" = 0 ] && i=9; echo $(( 34 + 64 * i )) 759; return;;
  esac
  for row in "qwertyuiop 34 813" "asdfghjkl 69 873" "zxcvbnm 104 933"; do
    set -- $row; i=$(expr index "$1" "$c" 2>/dev/null)
    [ "$i" -gt 0 ] && { echo $(( $2 + 70 * (i - 1) )) $3; return; }
  done
  echo "fl_kb_key: no key for '$c'" >&2; return 1
}
# TEXT typed on the system keyboard, a tap a character (letters, a capital by the shift key, digits, space . , - / ' :, '<' for Backspace), 130 ms apart;
# the caller reads the field afterwards (the page's readout, a pref) — the keys themselves have no mark
fl_type() {
  local s c p
  s=$1
  usleep 400000   # the keyboard slides in after its IME line, and it is on fb0 where the sampler cannot watch it
  while [ -n "$s" ]; do
    c=${s%"${s#?}"}; s=${s#?}
    # a capital: the shift key, then its letter (the shift is for one letter); '<' is Backspace
    case "$c" in
      "<") /tmp/finger tap $(fl_chrome kb-backspace); usleep 130000; continue;;
      # ':' is on the symbols layer (its key, the bottom row's second, opens it and ABC in the same place closes it;
      # the layer stays until then: read on the device 2026-11-18)
      :) /tmp/finger tap 104 993; usleep 300000; /tmp/finger tap 628 873; usleep 200000; /tmp/finger tap 104 993; usleep 300000; continue;;
      [A-Z]) /tmp/finger tap $(fl_chrome kb-shift); usleep 200000; c=$(echo "$c" | tr 'A-Z' 'a-z');;
    esac
    p=$(fl_kb_key "$c") || return 1; /tmp/finger tap $p; usleep 130000
  done
  echo "  typed [$1] on the keyboard"
}
fl_kb_hold() { # NAME [MS]: a key held (kb-backspace: the repeat)
  local p; p=$(fl_chrome $1) || return 1; /tmp/finger hold $p ${2:-1500}; echo "  $1 held ${2:-1500} ms"
}
fl_hold() { # SEL [MS]: a long press on an element's centre (the context menu); the clickAt is not awaited (a hold has none)
  local p
  fl_bring "$1" || { echo "  hold: no element $1"; return 1; }
  p=$(fl_screen "$1") || return 1; FL_TX=${p% *}; FL_TY=${p#* }; fl_mark; /tmp/finger hold $p ${2:-1500}; echo "  hold on $1 at $p"
}
# the new page's first content frame, in ms from the load's start (the daemon's own clock: "nav: first paint N ms")
fl_check_nav_paint() { # NAME MAX_MS [BOUND]
  local l n
  l=$(fl_wait 'nav: first paint [0-9]* ms' ${3:-30}) || { fl_check FAIL "$1" "no first paint of a new page within the bound"; return; }
  n=$(echo "$l" | sed -n 's/.*first paint \([0-9]*\) ms.*/\1/p')
  # "no longer waits for the whole page": the frame must come before the load's end, not with it
  fl_since | grep -a 'nav: first paint\|load done uri=' | head -1 | grep -aq 'nav: first paint' || { fl_check FAIL "$1" "the load was done before the new page's first paint ($n ms)"; return; }
  [ "${n:-999999}" -le "$2" ] && fl_check ok "$1" "the new page's first paint $n ms after the load started (at most $2)" || fl_check FAIL "$1" "the new page's first paint $n ms after the load started, over $2"
}
fl_hold_off() { # SEL DX DY [MS]: a long press at an offset in document px from the element's top left (a field in a frame)
  local p r ms
  ms=${4:-1500}
  fl_bring "$1" || { echo "  hold: no element $1"; return 1; }
  r=$(fl_screen_rect "$1") || return 1; set -- "$1" "$2" "$3" $r
  p=$(awk -v x=$4 -v y=$5 -v dx=$2 -v dy=$3 -v z=$(fl_zoom) 'BEGIN { printf "%d %d\n", x + dx * z + 0.5, y + dy * z + 0.5 }')
  FL_TX=${p% *}; FL_TY=${p#* }; fl_mark; /tmp/finger hold $p $ms; echo "  hold on $1 +$2,$3 at $p"
}
fl_chrome_tap() { # NAME: the shell's table entry; Mojo's address bar pulled back first for its entries
  local p
  p=$(fl_chrome $1) || return 1
  case $FL_V:$1 in mojo:address|mojo:reload|mojo:padlock|mojo:login-key) fl_pull_header;; esac
  fl_mark; /tmp/finger tap $p; echo "  chrome $1 tapped at $p"
}
# a frame region still: three reads 150 ms apart with one hash, after a 200 ms floor (a Mojo popup fades and slides
# in: two early reads agreed before it moved, 2026-11-04), BOUND s at most — the card's own animations have no line
# in any log; the shown frame is their oracle
fl_wait_still() { # REGION [BOUND]
  local n last cur same
  n=$(( ${2:-4} * 6 )); last=""; same=0; usleep 200000
  while [ $n -gt 0 ]; do
    cur=$(fl_region "$1" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p')
    if [ -n "$cur" ] && [ "$cur" = "$last" ]; then same=$((same + 1)); [ $same -ge 2 ] && return 0; else same=0; fi
    last=$cur; usleep 150000; n=$((n-1))
  done
  return 1
}
# a frame region changed from what it shows now, BOUND s at most (a video playing, a canvas drawing: its mark)
fl_wait_log() { # PATTERN [BOUND]: a line anywhere in this daemon's log (what came before the last mark counts)
  local n l
  n=$(( ${2:-5} * 3 ))
  while [ $n -gt 0 ]; do l=$(grep -a -- "$1" $FL_LOG | tail -1); [ -n "$l" ] && { echo "$l"; return 0; }; usleep 300000; n=$((n-1)); done
  return 1
}
# --- a movie (cavekit-flash.md R2, T-572) -------------------------------------------------------------------------
# a stage point on the screen: the element's screen rect, the stage's size and how the movie scales it
fl_flash_point() { # SEL SW SH MODE SX SY
  local r
  # in the page area (u, v), where the stage's axes are the page's whichever way the device is held; then the panel's
  r=$(fl_uv_rect "$1") || return 1
  set -- "$2" "$3" "$4" "$5" "$6" $r $(fl_zoom)
  fl_phys $(awk -v sw=$1 -v sh=$2 -v m=$3 -v sx=$4 -v sy=$5 -v x0=$6 -v y0=$7 -v x1=$8 -v y1=$9 -v z=${10} 'BEGIN {
    w = x1 - x0; h = y1 - y0; ax = w / sw; ay = h / sh
    if (m == "exactFit") { kx = ax; ky = ay }
    else if (m == "noScale") { kx = z; ky = z }
    else if (m == "noBorder") { kx = ky = (ax > ay ? ax : ay) }
    else { kx = ky = (ax < ay ? ax : ay) }
    printf "%d %d\n", fl(x0 + (w - sw * kx) / 2 + sx * kx + 0.5), fl(y0 + (h - sh * ky) / 2 + sy * ky + 0.5) }
    function fl(a,  b) { b = int(a); return b > a ? b - 1 : b }')
}
# a tap on a stage point; the report's count changed is its mark (a movie's tap has no clickAt when the lock holds it)
# a real title has no report to wait on: the raw tap and drag at a stage point (showAll), the caller's wait the mark
fl_stage_tap() { # SEL SW SH SX SY
  local p
  p=$(fl_flash_point "$1" $2 $3 showAll $4 $5) || { echo "  stage tap: no element $1"; return 1; }
  FL_TX=${p% *}; FL_TY=${p#* }; fl_mark; /tmp/finger tap $p; echo "  tap on stage $4,$5 at $p$(fl_sound_at)"
}
fl_stage_drag() { # SEL SW SH X0 Y0 X1 Y1 [MS]
  local p q
  p=$(fl_flash_point "$1" $2 $3 showAll $4 $5) || { echo "  stage drag: no element $1"; return 1; }
  q=$(fl_flash_point "$1" $2 $3 showAll $6 $7) || return 1
  fl_mark; /tmp/finger drag $p $q ${8:-600}; echo "  drag on stage $4,$5 to $6,$7 ($p to $q)"
}
fl_flash_tap() { # SEL SW SH MODE SX SY
  local p c0 n
  p=$(fl_flash_point "$@") || { echo "  flash tap: no element $1"; return 1; }
  c0=$(fl_text count); FL_TX=${p% *}; FL_TY=${p#* }; /tmp/finger tap $p; echo "  flash tap on stage $5,$6 ($4) at $p"
  n=15; while [ $n -gt 0 ]; do [ "$(fl_text count)" != "$c0" ] && return 0; usleep 200000; n=$((n-1)); done
  return 1
}
fl_check_flash_at() { # NAME SX SY [TOL]: the last down the instrumented movie reported, in stage pixels
  local l tol n
  tol=${4:-3}; n=15
  while [ $n -gt 0 ]; do l=$(fl_text down); case "$l" in down*) break;; esac; usleep 200000; n=$((n-1)); done
  set -- "$1" "$2" "$3" "$tol" $l
  case "$5" in down) ;; *) fl_check FAIL "$1" "the movie reported no down: [$l]"; return 1;; esac
  if awk -v a=$6 -v b=$7 -v x=$2 -v y=$3 -v t=$4 'BEGIN { d = a - x; e = b - y; if (d < 0) d = -d; if (e < 0) e = -e; exit !(d <= t && e <= t) }'; then
    fl_check ok "$1" "the movie reported down $6,$7 for stage $2,$3 (within $4)"
  else fl_check FAIL "$1" "the movie reported down $6,$7 for stage $2,$3 (more than $4 off)"; fi
}
fl_check_flash_drawn() { # NAME REGION yes|no: drawn is 8 or more colours in the rectangle (never brightness)
  local reg c
  reg=$(fl_region "$2"); c=$(echo "$reg" | sed -n 's/.*colours \([0-9]*\).*/\1/p'); c=${c:-0}
  if [ "$3" = yes ]; then [ $c -ge 8 ] && fl_check ok "$1" "drawn: $reg" || fl_check FAIL "$1" "not drawn: $reg"
  else [ $c -lt 8 ] && fl_check ok "$1" "reported not drawn, as it should be: $reg" || fl_check FAIL "$1" "reported drawn: $reg"; fi
}
fl_flash_region() { fl_region_of "$1" | tr -d ' '; }
fl_flash_rate() { # REGION SECONDS: "content ...: flips F (f/s), changes C (c/s) ..."
  /tmp/fbstream /tmp/fl-content -C "$(fl_flash_region "$1")" -s ${2:-5} -P 2000 2>/dev/null
}
fl_rate_of() { echo "$1" | sed -n 's/.*changes [0-9]* (\([0-9.]*\)\/s).*/\1/p'; }
fl_check_flash_rate() { # NAME REGION SECONDS MIN MAX: the content rate within the bounds
  local l r
  l=$(fl_flash_rate "$2" "$3"); r=$(fl_rate_of "$l")
  if awk -v r=${r:-0} -v a=$4 -v b=$5 'BEGIN { exit !(r >= a && r <= b) }'; then fl_check ok "$1" "$l (wanted $4..$5/s)"; else fl_check FAIL "$1" "$l (wanted $4..$5/s)"; fi
}
fl_check_flash_rate_report() { # NAME REGION SECONDS: the content rate against the movie's own count of its frames, within 5 %
  local a b l r m
  a=$(fl_text frames); l=$(fl_flash_rate "$2" "$3"); b=$(fl_text frames); r=$(fl_rate_of "$l")
  m=$(echo "$a $b" | awk '{ print ($5 > $2 && $6 != $3) ? ($5 - $2) * 1000 / (substr($6, 3) - substr($3, 3)) : 0 }')
  if awk -v r=${r:-0} -v m=$m 'BEGIN { exit !(m > 0 && r >= m * 0.95 && r <= m * 1.05) }'; then fl_check ok "$1" "$l; the movie's own rate $m/s ($a .. $b)"
  else fl_check FAIL "$1" "$l; the movie's own rate $m/s ($a .. $b)"; fi
}
fl_flash_control() { # REGION SECONDS: what the movie shows with no input: the list the reacted check compares against
  /tmp/fbstream /tmp/fl-control -C "$(fl_flash_region "$1")" -s ${2:-4} -P 2000 2>/dev/null | sed 's/^/  control: /'
}
fl_check_flash_reacted() { # NAME REGION SECONDS yes|no: reads showing what the control never showed: half or more is a reaction
  local l a b v
  l=$(/tmp/fbstream /tmp/fl-after -C "$(fl_flash_region "$2")" -s ${3:-4} -P 2000 -B /tmp/fl-control 2>/dev/null)
  a=$(echo "$l" | sed -n 's/.* new \([0-9]*\) of .*/\1/p'); b=$(echo "$l" | sed -n 's/.* new [0-9]* of \([0-9]*\).*/\1/p')
  if [ "${b:-0}" -gt 0 ] && [ $((${a:-0} * 2)) -ge ${b:-0} ]; then v=yes; else v=no; fi
  [ "$v" = "$4" ] && fl_check ok "$1" "reacted: $v ($l)" || fl_check FAIL "$1" "reacted: $v, wanted $4 ($l)"
}
# a device path a script names: APP/... is in the shell's own app directory (its profile: APP/profile/...)
fl_path() { case "$1" in APP/*) echo "$FL_APP/${1#APP/}";; *) echo "$1";; esac; }
fl_check_file() { # NAME GLOB TEXT: the newest file the glob names on the device holds the text (a download's bytes over USB)
  local f
  f=$(ls -t $(fl_path "$2") 2>/dev/null | head -1)
  [ -n "$f" ] || { fl_check FAIL "$1" "no file $2 on the device"; return 1; }
  if grep -q -- "$3" "$f" 2>/dev/null; then fl_check ok "$1" "$f ($(wc -c < "$f") bytes) holds [$3]"; else fl_check FAIL "$1" "$f lacks [$3]"; fi
}
fl_check_min_height() { # NAME SEL MIN: the element is at least MIN CSS px tall (a finger's control: 44)
  local r h
  r=$(fl_rect "$2") || { fl_check FAIL "$1" "no element $2"; return 1; }
  h=$(echo "$r" | awk '{print $4}')
  if [ "${h:-0}" -ge "$3" ]; then fl_check ok "$1" "$2 is $h px tall (at least $3)"; else fl_check FAIL "$1" "$2 is $h px tall, under $3"; fi
}
fl_check_gpu_calm() { # NAME: no new GPU fault in the kernel's log since the script started (T-672)
  local a b
  a=$(cat /tmp/fl-kgsl0 2>/dev/null || echo 0); b=$(fl_kgsl_count)
  [ "$b" -le "$a" ] && fl_check ok "$1" "no new GPU fault in the kernel's log ($b lines, $a at the start)" || fl_check FAIL "$1" "the kernel logged $((b - a)) GPU fault line(s) since the start: $(dmesg | grep 'kgsl_postmortem_dump\|spun too long' | tail -1)"
}
fl_check_file_lacks() { # NAME GLOB TEXT: the newest file the glob names is there and does not hold the text (a secret kept
  # encrypted: logins.json)
  local f
  f=$(ls -t $(fl_path "$2") 2>/dev/null | head -1)
  [ -n "$f" ] || { fl_check FAIL "$1" "no file $2 on the device"; return 1; }
  if grep -q -- "$3" "$f" 2>/dev/null; then fl_check FAIL "$1" "$f holds [$3]"; else fl_check ok "$1" "$f ($(wc -c < "$f") bytes) lacks [$3]"; fi
}
fl_check_decoder() { # NAME ok: the kernel's hardware video decoder (Flash's H.264, the system's video player) usable on this boot.
  # A boot was seen (2026-11-17, five days up after a panic) on which every start of it failed, in the stock browser and the
  # system's player too, a restart of the device curing it: a blank H.264 clip on such a boot is the device's, and this says so.
  # read after the clip's metadata (the decoder has been started): a fault line of the last two minutes is this clip's
  local last up
  last=$(dmesg | grep 'memory arena is not initialized' | tail -1 | sed -n 's/^\[ *\([0-9]*\)\..*/\1/p'); up=$(cut -d. -f1 /proc/uptime)
  if [ -n "$last" ] && [ $((up - last)) -le 120 ]; then fl_check FAIL "$1" "DEVICE: the kernel's video decoder has lost its memory arena (dmesg: pmem_kalloc, $((up - last)) s ago); restart the device, then run again"
  else fl_check ok "$1" "the kernel's video decoder: no arena fault in the last two minutes${last:+ (the last $((up - last)) s ago)}"; fi
}
fl_check_number() { # NAME SEL MIN MAX: the number an element holds, within the bounds
  local v
  v=$(fl_text "$2")
  if awk -v v="${v:-x}" -v a=$3 -v b=$4 'BEGIN { exit !(v + 0 == v && v >= a && v <= b) }'; then fl_check ok "$1" "$2 = $v (wanted $3..$4)"
  else fl_check FAIL "$1" "$2 = [$v] (wanted $3..$4)"; fi
}
fl_check_flash_el() { # NAME EL SX SY TOL: the stage point of the last line of that kind the movie reported
  local l
  l=$(fl_text "$2"); set -- "$1" "$2" "$3" "$4" "$5" $l
  if awk -v a="${7:-x}" -v b="${8:-x}" -v x=$3 -v y=$4 -v t=$5 'BEGIN { d = a - x; e = b - y; if (d < 0) d = -d; if (e < 0) e = -e; exit !(d <= t && e <= t) }'; then fl_check ok "$1" "the movie's $2 at $7,$8 for $3,$4 (within $5)"
  else fl_check FAIL "$1" "the movie's $2 at [$7,$8] for $3,$4 (more than $5 off)"; fi
}
fl_check_press_rate() { # NAME MIN: the moves a press sent on, a second, by the daemon's line for the last press
  local l r
  l=$(grep -a "a press of" $FL_LOG | tail -1)
  r=$(echo "$l" | sed -n 's/.*moves from the card in \([0-9]*\) ms, \([0-9]*\) sent on.*/\2 \1/p' | awk '{ if ($2 > 0) printf "%.1f", $1 * 1000 / $2 }')
  if awk -v r="${r:-0}" -v m=$2 'BEGIN { exit !(r >= m) }'; then fl_check ok "$1" "$r moves a second sent on (at least $2): $(echo "$l" | cut -c10-)"
  else fl_check FAIL "$1" "${r:-no} moves a second sent on (at least $2): $(echo "$l" | cut -c10-)"; fi
}
fl_check_above_keyboard() { # NAME SEL: the element ends above the keyboard's top, which a shell's card is cut at (y 733)
  local r
  r=$(fl_screen_rect "$2") || { fl_check FAIL "$1" "no element $2"; return 1; }
  set -- "$1" "$2" $r
  if [ $4 -ge 0 ] && [ $6 -le 740 ]; then fl_check ok "$1" "$2 on the screen at $3,$4-$5,$6, above the keyboard"
  else fl_check FAIL "$1" "$2 on the screen at $3,$4-$5,$6, under the keyboard"; fi
}
fl_check_lock() { # NAME 0|1 [BOUND]: the adapter's gesture lock, by its own line in the system log since the mark
  local n l
  n=${3:-5}
  while [ $n -gt 0 ]; do l=$(grep -a "jihad: flashGestureLock ->" /var/log/messages | tail -1); case "$l" in *"-> $2 "*) fl_check ok "$1" "the gesture lock is $2"; return 0;; esac; sleep 1; n=$((n-1)); done
  fl_check FAIL "$1" "the gesture lock is not $2: [$(echo "$l" | sed 's/.*flashGestureLock/flashGestureLock/')]"
}
fl_check_flash_behind() { # NAME REGION RRGGBB yes|no: that colour, the page's behind the movie, in half the region's cells or more
  local g n
  g=$(fl_screen_sig "$2")
  n=$(echo "$g $3" | awk '{ r0 = hex(substr($2,1,2)); g0 = hex(substr($2,3,2)); b0 = hex(substr($2,5,2)); n = 0; for (i = 1; i <= length($1); i += 6) { r = hex(substr($1,i,2)); gg = hex(substr($1,i+2,2)); b = hex(substr($1,i+4,2)); if (abs(r-r0) <= 24 && abs(gg-g0) <= 24 && abs(b-b0) <= 24) n++ } print n }
    function abs(v) { return v < 0 ? -v : v }
    function hex(h,  i, v) { v = 0; h = tolower(h); for (i = 1; i <= length(h); i++) v = v * 16 + index("0123456789abcdef", substr(h, i, 1)) - 1; return v }')
  if { [ "$4" = yes ] && [ "${n:-0}" -ge 96 ]; } || { [ "$4" = no ] && [ "${n:-0}" -lt 96 ]; }; then fl_check ok "$1" "the colour $3 in ${n:-0} of 192 cells (wanted $4)"
  else fl_check FAIL "$1" "the colour $3 in ${n:-0} of 192 cells (wanted $4)"; fi
}
# The daemon's verify mode (env JIHAD_GPU_VERIFY=1: a frame against its whole composite) beside a playing movie
# (cavekit-flash.md R11): the movie's own rows differ between a frame and its later reference, as its picture
# does; a structurally wrong block anywhere else is the page's. A frame's row r is the page's row y + r, so the
# movie stands at rows top*zoom - y to bottom*zoom - y of it (a block of 16 rows each side allowed). The line names
# its runs of blocks, joined; a line that names fewer rows than it counts (cut short, " ..." at its end, or a daemon
# from before the runs were joined) has rows nobody placed, and those count as outside: the first version let them
# pass whenever the count was no more than the movie's height, however little of the movie was in the frame (the
# review of 2026-11-24, F-001).
fl_check_verify_outside() { # NAME SEL: no structurally wrong rows outside SEL's rows in the verify lines since the mark
  local r v
  r=$(fl_rect "$2") || { fl_check FAIL "$1" "no element $2"; return 1; }
  set -- "$1" "$2" $r
  v=$(fl_since | grep -a 'verify .*rows structurally wrong:' | awk -v y0=$4 -v h=$6 -v z=$(fl_zoom) '
    { i = index($0, "(y "); j = index($0, " rows structurally wrong:"); if (!i || !j) next
      y = substr($0, i + 3) + 0; k = split(substr($0, 1, j - 1), a, " "); cnt = a[k] + 0; n++
      if (cnt == 0) next
      sf++; lo = y0 * z - y - 16; hi = (y0 + h) * z - y + 16; out = 0; named = 0
      runs = substr($0, j + 25); m = split(runs, b, " ")
      for (q = 1; q <= m; q++) if (split(b[q], c, "[.][.]") == 2) { named += c[2] - c[1]; if (c[1] + 0 < lo || c[2] + 0 > hi) out += c[2] - c[1] }
      if (named < cnt) out += cnt - named
      if (out > 0) { bad++; if (worst == "") worst = "frame at y " y ", the movie at rows " int(lo + 16) ".." int(hi - 16) ": " cnt " rows (" named " of them named):" runs }
    }
    END { printf "%d %d %d %s\n", n, sf, bad, worst }')
  set -- "$1" "$2" $v
  if [ "${3:-0}" -eq 0 ]; then fl_check FAIL "$1" "no frame was verified (JIHAD_GPU_VERIFY in the script's env, and a pan before the check)"
  elif [ "${5:-0}" -eq 0 ]; then fl_check ok "$1" "$3 frames verified, $4 with structurally wrong rows, all of them in $2's rows"
  else r=$1; shift 5; fl_check FAIL "$r" "structurally wrong rows outside the movie, or not placed, in a frame: $*"; fi
}
fl_screen_sig() { /tmp/fbstream /tmp/fl-sig -Q "$(fl_flash_region "$1")" -S 2>/dev/null | sed -n 's/.* grid \([0-9a-f]*\).*/\1/p'; }
fl_check_screen() { # NAME REGION REF want [TOL]: want is same|other; the mean difference per channel against the reference
  local l d tol
  tol=${5:-5}
  l=$(/tmp/fbstream /tmp/fl-sig -Q "$(fl_flash_region "$2")" -M "$3" 2>/dev/null); d=$(echo "$l" | sed -n 's/.* griddiff \([0-9.]*\).*/\1/p')
  if [ -z "$d" ]; then fl_check FAIL "$1" "no signature to compare"; return 1; fi
  if awk -v d=$d -v t=$tol -v w=$4 'BEGIN { s = (d <= t); exit !((w == "same" && s) || (w == "other" && !s)) }'; then fl_check ok "$1" "the screen against its reference: difference $d (same is $tol or less; wanted $4)"
  else fl_check FAIL "$1" "the screen against its reference: difference $d (same is $tol or less; wanted $4)"; fi
}
# the movie's process: this shell's plugin-container
fl_plugin_pid() { local p c; for p in $(pgrep -f plugin-container 2>/dev/null); do c=$(tr '\0' ' ' < /proc/$p/cmdline 2>/dev/null); case "$c" in *applications/$FL_ID/*plugin-container*) echo $p; return 0;; esac; done; return 1; }
fl_plugin_cpu() { set -- $(sed 's/.*) //' /proc/$1/stat 2>/dev/null); echo "$1 $(( ${12:-0} + ${13:-0} ))"; }   # state, utime + stime in ticks
fl_check_plugin() { # NAME [SECONDS] [want]: alive (it uses the CPU over the bound, a movie's own timer does) | wedged | gone
  local p a b v s0 c0 s1 c1
  p=$(fl_plugin_pid)
  if [ -z "$p" ]; then v=gone
  else
    set -- "$1" "${2:-3}" "${3:-alive}" $(fl_plugin_cpu $p); s0=$4; c0=$5
    sleep $2
    set -- "$1" "$2" "$3" $(fl_plugin_cpu $p); s1=$4; c1=$5
    if [ -z "$s1" ]; then v=gone; elif [ "$s1" = T ] || [ "$s1" = D ] || [ "$c1" = "$c0" ]; then v=wedged; else v=alive; fi
  fi
  [ "$v" = "${3:-alive}" ] && fl_check ok "$1" "plugin-container ${p:-none}: $v (state ${s1:-?}, cpu ticks ${c0:-?} to ${c1:-?})" || fl_check FAIL "$1" "plugin-container ${p:-none}: $v, wanted ${3:-alive} (state ${s1:-?}, cpu ticks ${c0:-?} to ${c1:-?})"
}
# the movie's audio: a stream of the player's process open on the device's playback device, and running
fl_audio_state() { # -> "open running audible|open running|open|closed": the player's stream on PulseAudio (the ALSA
  # plug-in's), the codec's PCM, and whether a person can hear it: the stream above 0 % and the speaker amp on. "open
  # running" alone passed while the owner heard nothing (T-614, 2026-11-13: the audio policy had the stream at 0 %)
  local p f st v
  p=$(fl_plugin_pid)
  st=closed
  if [ -n "$p" ] && pactl list 2>/dev/null | grep -q "application.process.id = \"$p\""; then st=open; fi
  for f in /proc/asound/card*/pcm*p/sub*/status; do grep -q 'state: RUNNING' $f 2>/dev/null && { [ $st = open ] && st="open running"; break; }; done
  if [ "$st" = "open running" ]; then
    v=$(pactl list 2>/dev/null | awk -v p="\"$p\"" '/^[^ \t]/ {i=0; vol=""} /^Sink Input #/ {i=1} i && /^\tVolume: 0:/ {vol=$3} i && /application.process.id = / && $3 == p && vol != "0%" {print "up"; exit}')
    [ "$v" = up ] && amixer -c 0 cget numid=87 2>/dev/null | grep -q 'values=on' && st="open running audible"
  fi
  echo "$st"
}
fl_check_audio() { # NAME open|running|audible|closed [BOUND]
  local n s
  n=$(( ${3:-6} * 2 ))
  while [ $n -gt 0 ]; do s=$(fl_audio_state); case "$2:$s" in open:open*|running:*running*|audible:*audible|closed:closed) fl_check ok "$1" "the movie's audio: $s"; return 0;; esac; usleep 500000; n=$((n-1)); done
  fl_check FAIL "$1" "the movie's audio: $s, wanted $2"
}
fl_wait_content() { # REGION [BOUND]: 8+ colours in the region (a slow page's first picture)
  local n c
  n=$(( ${2:-10} * 2 ))
  while [ $n -gt 0 ]; do c=$(fl_region "$1" | sed -n 's/.*colours \([0-9]*\).*/\1/p'); [ "${c:-0}" -ge 8 ] && return 0; usleep 500000; n=$((n-1)); done
  return 1
}
fl_wait_changed() { # REGION [BOUND]
  local n first cur
  n=$(( ${2:-5} * 5 )); first=$(fl_region "$1" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p')
  while [ $n -gt 0 ]; do usleep 200000; cur=$(fl_region "$1" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p'); [ -n "$cur" ] && [ "$cur" != "$first" ] && return 0; n=$((n-1)); done
  return 1
}
# an element's text holding TEXT, BOUND s at most (the page's own readout as a mark)
fl_wait_text() { # SEL TEXT [BOUND]
  local n t
  n=$(( ${3:-5} * 2 ))
  while [ $n -gt 0 ]; do t=$(fl_text "$1"); case "$t" in *"$2"*) echo "$t"; return 0;; esac; usleep 500000; n=$((n-1)); done
  return 1
}
fl_pick() { # SEL INDEX [ROWS]: the select brought mid-screen (an Enyo/Mochi list needs room below), tapped, the
            # card's picker open and its list still, its INDEXth row tapped (Mojo: by the centred rule, ROWS needed),
            # the picker gone (Mojo: its region still again; the caller's readback decides)
  local n p rx ry reg
  set -- "$1" "$2" "${3:-}" $(fl_rect "$1") || return 1; [ -n "${13:-}" ] || { echo "  pick: no element $1"; return 1; }
  p=$(fl_to_screen ${12} ${13} $8 $9); set -- "$1" "$2" "$3" $p $9
  if [ $5 -lt 200 ] || [ $5 -gt 420 ]; then n=$(awk -v ky=$6 -v sy=$5 -v z=$(fl_zoom) 'BEGIN { printf "%d", ky * z + sy - 350 + 0.5 }'); [ $n -lt 0 ] && n=0; fl_card_to $n; fi
  fl_tap "$1" || return 1
  fl_wait 'popupMenuShow id=' 4 >/dev/null || { echo "  pick: the tap on $1 opened no picker"; return 1; }
  if [ $FL_PICK_CX -gt 0 ]; then
    # Mojo's popup is centred on the visible card area — lower with the keyboard down, higher with it up — so it is
    # measured where it is: the span of light rows at the popup's centre column (white over the dimmed page)
    reg="$(( FL_PICK_CX - 140 )),60,$(( FL_PICK_CX + 140 )),1000"
    fl_wait_still "$reg" 4 || echo "  pick: the list never held still"
    set -- "$1" "$2" "$3" $(fl_region "$reg" | sed -n 's/.* light \([0-9]*\)-\([0-9]*\).*/\1 \2/p')
    [ -n "${5:-}" ] || { echo "  pick: no light rows where Mojo's popup should be"; return 1; }
    rx=$FL_PICK_CX; ry=$(( $4 + FL_PICKROW / 2 + FL_PICKROW * $2 ))
    echo "  pick: Mojo's popup at rows $4-$5, row $2 at $ry"
  else
    rx=$FL_TX; ry=$(( FL_TY + FL_PICK0 + FL_PICKROW * $2 ))
    reg="0,$(( FL_TY + 20 )),756,$(( FL_TY + 20 + FL_PICKROW * 8 ))"
    fl_wait_still "$reg" 4 || echo "  pick: the list never held still"
  fi
  /tmp/finger tap $rx $ry
  if [ $FL_PICK_CX -gt 0 ]; then fl_wait_still "$reg" 4 >/dev/null; return 0; fi
  n=15; while [ $n -gt 0 ]; do [ "$(fl_popups)" = 0 ] && return 0; usleep 200000; n=$((n-1)); done
  echo "  pick: the picker is still open after the row's tap"; return 1
}
# a pref read until it differs from OLD (BOUND s, 3 by default): prints the value read last — unchanged after the bound
# is the caller's failed check, not a skip
fl_wait_pref() { # T NAME OLD [BOUND]
  local n v
  n=$(( ${4:-3} * 3 )); v="$3"
  while [ $n -gt 0 ]; do v=$(fl_pref $1 $2); [ "$v" != "$3" ] && break; usleep 300000; n=$((n-1)); done; echo "$v"
}
# an element present and laid out (its rect answered with a size) within BOUND s: a hidden one has none
fl_wait_rect() {
  local n r; n=$(( ${2:-5} * 2 ))
  while [ $n -gt 0 ]; do r=$(fl_rect "$1") && { set -- "$1" "${2:-5}" $r; [ "$5" -gt 0 ] && [ "$6" -gt 0 ] && return 0; }; usleep 400000; n=$((n-1)); done
  return 1
}
fl_wait_load() { fl_wait 'load done uri=' ${1:-30}; }
# SEL with a size, OK tapped on each card dialog that comes in the meantime: a slow script asked about and continued, as
# a person does (EaglercraftX's asset extraction asked once in one run and twice in the next: round t666-2026-11-18).
# A dialog first: the daemon's main thread waits on its answer, so the element is not asked for while one stands.
# SECS seconds in which OK is tapped on each card dialog that comes (EaglercraftX's game start after its Launch asks
# again: round t666-2026-11-18); the count is printed
# Every 60 s it also prints the browser daemons' VmSize and VmRSS and the device's free memory (a heavy page's start ran
# the daemon out of memory: round t666-2026-11-18).
fl_mem_line() {
  local p
  for p in $(pidof ld-2.23.so); do
    grep -q jihad-browserserver /proc/$p/cmdline 2>/dev/null || continue
    echo "  mem $(date +%H:%M:%S) daemon $p: $(sed -n 's/^\(VmSize\|VmRSS\|VmSwap\):[^0-9]*\([0-9]*\) kB/\1 \2/p' /proc/$p/status | tr '\n' ' ')"
  done
  echo "  mem $(date +%H:%M:%S) device: $(sed -n 's/^\(MemFree\|SwapFree\):[^0-9]*\([0-9]*\) kB/\1 \2/p' /proc/meminfo | tr '\n' ' ')"
}
fl_dialogs_ok() { # SECS
  local end n l next
  end=$(( $(date +%s) + ${1:-60} )); n=0; next=0
  while [ $(date +%s) -lt $end ]; do
    [ $(date +%s) -ge $next ] && { fl_mem_line; next=$(( $(date +%s) + 60 )); }
    l=$(ls $FL_STATE/dialog-*.fifo 2>/dev/null | tail -1)
    if [ -n "$l" ]; then fl_chrome_tap dialog-ok; n=$((n + 1)); fl_wait 'dialog .* -> ' 8 >/dev/null; usleep 500000; continue; fi
    usleep 500000
  done
  echo "  $n dialog(s) answered OK in ${1:-60} s"; return 0
}
fl_wait_rect_ok() { # SEL BOUND
  local end n l r
  end=$(( $(date +%s) + ${2:-60} )); n=0
  while [ $(date +%s) -lt $end ]; do
    l=$(ls $FL_STATE/dialog-*.fifo 2>/dev/null | tail -1)
    if [ -n "$l" ]; then fl_chrome_tap dialog-ok; n=$((n + 1)); fl_wait 'dialog .* -> ' 8 >/dev/null; usleep 500000; continue; fi
    r=$(fl_rect "$1") && { set -- "$1" "$2" $r; [ "$5" -gt 0 ] && [ "$6" -gt 0 ] && { echo "  $n dialog(s) answered OK on the way"; return 0; }; }
    usleep 400000
  done
  echo "  $n dialog(s) answered OK on the way"; return 1
}
fl_wait_painted() { fl_wait 'painted shmid=0x[0-9a-f]* bytes=[1-9]' ${1:-20}; }
# a zoom since the mark, settled: the asked zoom unchanged over 600 ms and a frame painted at it
fl_wait_zoom() {
  local n a last same
  fl_wait 'setZoomAndScroll zoom=' ${1:-10} >/dev/null || return 1
  n=$(( ${1:-10} * 3 )); last=""; same=0
  while [ $n -gt 0 ]; do
    a=$(fl_zoom_asked)
    if [ "$a" = "$last" ]; then same=$((same + 1)); else same=0; fi
    last=$a
    if [ $same -ge 2 ] && awk -v p=$(fl_zoom) -v a=$a 'BEGIN { d = p - a; if (d < 0) d = -d; exit !(d < 0.002) }'; then echo "$a"; return 0; fi
    usleep 300000; n=$((n-1))
  done
  return 1
}
fl_wait_gone() { # SEL [BOUND]: no such element, or one with no size
  local n r; n=$(( ${2:-5} * 2 ))
  while [ $n -gt 0 ]; do r=$(fl_rect "$1") || return 0; set -- "$1" "${2:-5}" $r; { [ "$5" = 0 ] || [ "$6" = 0 ]; } && return 0; usleep 400000; n=$((n-1)); done
  return 1
}
fl_wait_pref_has() { # T NAME TEXT [BOUND]: the pref's value holding TEXT
  local n v; n=$(( ${4:-5} * 2 ))
  while [ $n -gt 0 ]; do v=$(fl_pref $1 $2); case "$v" in *"$3"*) echo "$v"; return 0;; esac; usleep 500000; n=$((n-1)); done
  echo "$v"; return 1
}
fl_wait_differs() { # REGION SAMPLE [BOUND]: the region no longer shows the sample (a menu that came up during a hold)
  local n s cur
  s=$(eval "echo \$FL_S_$(echo $2 | tr -c 'A-Za-z0-9_' '_')"); n=$(( ${3:-5} * 5 ))
  [ -n "$s" ] || return 1
  while [ $n -gt 0 ]; do cur=$(fl_region "$1" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p'); [ -n "$cur" ] && [ "$cur" != "$s" ] && return 0; usleep 200000; n=$((n-1)); done
  return 1
}
fl_load() { fl_mark; fl_inject "url $1"; fl_wait_load ${2:-40} >/dev/null || { echo "  load: no load done for $1 in ${2:-40} s (the log's mark $FL_B, now $(wc -c < $FL_LOG), kept $(wc -c < $FL_LOG.old 2>/dev/null); the daemon's last lines since the mark:"; fl_since | grep -a 'jihad-bs' | tail -14 | cut -c1-170 | sed 's/^/    /'; echo "  )"; return 1; }; FL_HDR=0; FL_PB=""; fl_wait_painted 20 >/dev/null; }

# --- the checks (R1) ---------------------------------------------------------------------------------------------
fl_check() { # ok|FAIL NAME EVIDENCE
  FL_CHECKS=$((FL_CHECKS + 1))
  if [ "$1" = ok ]; then echo "CHECK ok $2: $3"; else FL_FAILS=$((FL_FAILS + 1)); echo "CHECK FAIL $2: $3"; fl_keep "$2"; fi
}
fl_keep() { # the shown frame, whole, for a failed check
  local n
  n=$(echo "$1" | tr -c 'A-Za-z0-9_-' '_' | cut -c1-60)
  /tmp/fbstream $FL_KEEP/$n -Q 0,0,768,1024 -L >/dev/null 2>&1 && echo "  frame kept: $FL_KEEP/$n.last.raw"
}
# The screen as the system's own screenshot service writes it (`shoot-screen NAME`): the card view and the system's
# bar are in it, which the framebuffer read of fl_keep is not always (a card view stood as the app last in front in
# three frames, 2026-11-24).
fl_keep_screen() {
  local n
  n=$(echo "$1" | tr -c 'A-Za-z0-9_-' '_' | cut -c1-60)
  rm -f $FL_KEEP/$n.screen.png
  luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"'"$FL_KEEP/$n.screen.png"'"}' >/dev/null 2>&1
  local i=0; while [ ! -s $FL_KEEP/$n.screen.png ] && [ $i -lt 10 ]; do usleep 500000; i=$((i+1)); done
  [ -s $FL_KEEP/$n.screen.png ] && echo "  screen kept: $FL_KEEP/$n.screen.png" || echo "  (no screenshot written for $1)"
}
# a region: "X0,Y0,X1,Y1" as given, or an element (sel:/id) as its screen rect now, cut at column 756 (the card's
# scroll indicator stands in 757..767) — a fixed part is checked where it now is (Mojo's page moves up by its
# address bar once the card is scrolled)
fl_region_of() { # X0,Y0,X1,Y1 on the screen | SEL (the element's box) | SEL@SW,SH:X0,Y0,X1,Y1 (a rectangle of a movie's stage, showAll)
  local x1 a b sel st rc
  case "$1" in
    [0-9]*,*) echo "$1";;
    *@*:*) sel=${1%%@*}; st=${1#*@}; rc=${st#*:}; st=${st%%:*}
      a=$(fl_flash_point "$sel" ${st%,*} ${st#*,} showAll $(echo $rc | cut -d, -f1) $(echo $rc | cut -d, -f2)) || return 1
      b=$(fl_flash_point "$sel" ${st%,*} ${st#*,} showAll $(echo $rc | cut -d, -f3) $(echo $rc | cut -d, -f4)) || return 1
      set -- ${a% *} ${a#* } ${b% *} ${b#* }
      [ $1 -gt $3 ] && set -- $3 $2 $1 $4; [ $2 -gt $4 ] && set -- $1 $4 $3 $2   # turned: the two corners in the panel's order
      echo "$1,$2,$3,$4";;
    *) set -- $(fl_screen_rect "$1") || return 1; x1=$3; [ $x1 -gt 756 ] && x1=756
      [ $1 -lt 0 ] && set -- 0 $2 $3 $4; [ $2 -lt 0 ] && set -- $1 0 $3 $4; [ $4 -gt 1023 ] && set -- $1 $2 $3 1023   # partly off the screen: the part on it
      echo "$1,$(($2 + 1)),$x1,$(($4 - 1))";;
  esac
}
fl_region() { local r; r=$(fl_region_of "$1") || { echo "region (no element $1)"; return 1; }; /tmp/fbstream /tmp/fl-region -Q $r 2>/dev/null; }   # "region ...: colours N hash H rows R uniform U"
fl_abs() { if [ $1 -lt 0 ]; then echo $(( 0 - $1 )); else echo $1; fi; }
fl_check_scroll() { # NAME ENGINE_Y CARD_Y TOL
  local r ey ky de dk ev
  r=$(fl_rect "sel:body") || { fl_check FAIL "$1" "no rect of body"; return 1; }
  set -- "$1" "$2" "$3" "$4" $r
  ey=${12}; ky=${10}; de=$(fl_abs $((ey - $2))); dk=$(fl_abs $((ky - $3)))
  ev="the engine's scroll y $ey (want $2), the card's $ky (want $3), within $4"
  if [ $de -le $4 ] && [ $dk -le $4 ]; then fl_check ok "$1" "$ev"; else fl_check FAIL "$1" "$ev"; fi
}
fl_check_card_scroll() { # NAME CARD_Y TOL: the card's own scroll alone (the engine's reported beside it)
  local r ky dk ev
  r=$(fl_rect "sel:body") || { fl_check FAIL "$1" "no rect of body"; return 1; }
  set -- "$1" "$2" "$3" $r
  ky=$9; dk=$(fl_abs $((ky - $2))); ev="the card's scroll y $ky (want $2 within $3); the engine's ${11}"
  if [ $dk -le $3 ]; then fl_check ok "$1" "$ev"; else fl_check FAIL "$1" "$ev"; fi
}
fl_check_card_scroll_min() { # NAME MIN: the card's scroll y at least MIN (a flick coasted)
  local r ky
  r=$(fl_rect "sel:body") || { fl_check FAIL "$1" "no rect of body"; return 1; }
  set -- "$1" "$2" $r; ky=$8
  if [ $ky -ge $2 ]; then fl_check ok "$1" "the card's scroll y $ky (at least $2)"; else fl_check FAIL "$1" "the card's scroll y $ky (want at least $2)"; fi
}
fl_check_zoom_min() { # NAME Z: the zoom at least Z
  local z ok
  z=$(fl_zoom); ok=$(awk -v z=$z -v w=$2 'BEGIN { print (z >= w) ? 1 : 0 }')
  if [ "$ok" = 1 ]; then fl_check ok "$1" "zoom $z (at least $2)"; else fl_check FAIL "$1" "zoom $z (want at least $2)"; fi
}
fl_check_zoom_max() { # NAME Z: the zoom at most Z (T-643: a fit-zoomed page not zoomed onto a field)
  local z ok
  z=$(fl_zoom); ok=$(awk -v z=$z -v w=$2 'BEGIN { print (z <= w) ? 1 : 0 }')
  if [ "$ok" = 1 ]; then fl_check ok "$1" "zoom $z (at most $2)"; else fl_check FAIL "$1" "zoom $z (want at most $2)"; fi
}
fl_check_visible() { # NAME SEL: the element's screen rect inside what a finger can reach (above the keyboard while it is up)
  local r lim
  r=$(fl_screen_rect "$2") || { fl_check FAIL "$1" "no element $2"; return 1; }
  set -- "$1" "$2" $r; if [ "$(fl_kb)" = 1 ]; then lim=600; else lim=1024; fi
  # an element with no size is not on the screen (a hidden control bar read as visible at 0,82-0,82, 2026-11-08)
  [ $5 -gt $3 ] && [ $6 -gt $4 ] || { fl_check FAIL "$1" "$2 has no size on the screen ($3,$4-$5,$6)"; return 1; }
  if [ $4 -ge $FL_TOP ] && [ $6 -le $lim ]; then fl_check ok "$1" "$2 on the screen at $3,$4-$5,$6 (the reach ends at $lim, keyboard $(fl_kb))"; else fl_check FAIL "$1" "$2 on the screen at $3,$4-$5,$6 is not within $FL_TOP..$lim (keyboard $(fl_kb))"; fi
}
fl_check_zoom() { # NAME Z TOL
  local z ok
  z=$(fl_zoom); ok=$(awk -v z=$z -v w=$2 -v t=$3 'BEGIN { d = z - w; if (d < 0) d = -d; print (d <= t) ? 1 : 0 }')
  if [ "$ok" = 1 ]; then fl_check ok "$1" "zoom $z (want $2 within $3)"; else fl_check FAIL "$1" "zoom $z (want $2 within $3)"; fi
}
fl_check_hit() { # NAME SEL: the last tap's clickAt inside the element's document rect
  local r
  [ -n "$FL_HIT" ] || { fl_check FAIL "$1" "the last tap reached no clickAt"; return 1; }
  r=$(fl_rect "$2") || { fl_check FAIL "$1" "no element $2"; return 1; }
  set -- "$1" "$2" $FL_HIT $r
  if [ $3 -ge $5 ] && [ $3 -lt $(($5 + $7)) ] && [ $4 -ge $6 ] && [ $4 -lt $(($6 + $8)) ]; then
    fl_check ok "$1" "clickAt $3,$4 inside $2 at $5,$6 $7x$8"; else fl_check FAIL "$1" "clickAt $3,$4 outside $2 at $5,$6 $7x$8"; fi
}
fl_check_element_at() { # NAME SEL X Y: the element's screen rect holds the point
  local r
  r=$(fl_screen_rect "$2") || { fl_check FAIL "$1" "no element $2"; return 1; }
  set -- "$1" "$2" "$3" "$4" $r
  if [ $3 -ge $5 ] && [ $3 -lt $7 ] && [ $4 -ge $6 ] && [ $4 -lt $8 ]; then
    fl_check ok "$1" "$2 on the screen at $5,$6-$7,$8 holds $3,$4"; else fl_check FAIL "$1" "$2 on the screen at $5,$6-$7,$8 does not hold $3,$4"; fi
}
fl_check_text() { # NAME SEL TEXT
  local t
  t=$(fl_text "$2") || { fl_check FAIL "$1" "no answer for $2"; return 1; }
  if [ "$t" = "$3" ]; then fl_check ok "$1" "$2 = [$t]"; else fl_check FAIL "$1" "$2 = [$t], want [$3]"; fi
}
fl_check_text_has() { # NAME SEL TEXT
  local t
  t=$(fl_text "$2") || { fl_check FAIL "$1" "no answer for $2"; return 1; }
  case "$t" in *"$3"*) fl_check ok "$1" "$2 = [$t] holds [$3]";; *) fl_check FAIL "$1" "$2 = [$t] lacks [$3]";; esac
}
# the system clipboard: the card WebKit's shared file (libWebKitLuna's SharedClipboardFile; plain text, read at each
# paste, written at each copy: read on the device 2026-11-16). A test primes it and reads it back.
FL_CLIP=/var/tmp/webkit-clipboard
fl_clipboard_set() { printf '%s' "$1" > $FL_CLIP; echo "  the system clipboard set to [$1]"; }
fl_check_clipboard() { # NAME TEXT: within 5 s (a card's copy follows the daemon's answer; an entry of a menu has no mark of its own)
  local t n=10
  while [ $n -gt 0 ]; do t=$(cat $FL_CLIP 2>/dev/null); [ "$t" = "$2" ] && break; usleep 500000; n=$((n - 1)); done
  [ "$t" = "$2" ] && fl_check ok "$1" "the system clipboard holds [$t]" || fl_check FAIL "$1" "the system clipboard holds [$t], wanted [$2]"
}
fl_check_text_lacks() { # NAME SEL TEXT
  local t
  t=$(fl_text "$2") || { fl_check FAIL "$1" "no answer for $2"; return 1; }
  case "$t" in *"$3"*) fl_check FAIL "$1" "$2 = [$t] holds [$3]";; *) fl_check ok "$1" "$2 = [$t] lacks [$3]";; esac
}
# a probe inside the page: the compat component's on-demand probe (jihad.compat.trace on for the run; the inject
# channel's javascript: URL is refused silently by a page's Content-Security-Policy, YouTube's). B64 is the script,
# base64 on the host (the device has no base64); the answer is FL_PROBE, printed to 300 chars
FL_PROBE=""
fl_probe() { # NAME B64
  local l
  fl_mark; fl_inject "setpref s jihad.compat.probe $2"; l=$(fl_wait 'probe \[' 30) || return 1
  FL_PROBE=$(echo "$l" | sed 's/.*probe \[[^]]*\] //'); echo "  probe $1: $(echo "$FL_PROBE" | cut -c1-300)"
  # the pref emptied once answered: left set, the probe ran again in each page loaded after it, 25 s on (a form
  # submitted again, a dialog no step asked for)
  # (the mark kept: a line the probe made is still the next step's to read)
  fl_inject "setpref s jihad.compat.probe "; fl_wait 'jihad.compat.probe =  -> ok=1' 5 >/dev/null
}
fl_check_probe_lacks() { # NAME TEXT
  case "$FL_PROBE" in *"$2"*) fl_check FAIL "$1" "the probe's answer [$(echo "$FL_PROBE" | cut -c1-200)] holds [$2]";; *) fl_check ok "$1" "the probe's answer lacks [$2]";; esac
}
fl_check_probe_has() { # NAME TEXT
  case "$FL_PROBE" in *"$2"*) fl_check ok "$1" "the probe's answer holds [$2]";; *) fl_check FAIL "$1" "the probe's answer [$(echo "$FL_PROBE" | cut -c1-200)] lacks [$2]";; esac
}
fl_check_url() { # NAME PART
  local u
  u=$(fl_url); case "$u" in *"$2"*) fl_check ok "$1" "load done uri=$u";; *) fl_check FAIL "$1" "load done uri=[$u] lacks $2";; esac
}
fl_check_dialog() { # NAME present|answered [BOUND]: since the mark
  local pat l n
  if [ "$2" = present ]; then
    # a dialog logs nothing until it is answered; its reply pipe stands in the state directory while it is up
    n=$(( ${3:-10} * 3 ))
    while [ $n -gt 0 ]; do l=$(ls $FL_STATE/dialog-*.fifo 2>/dev/null | tail -1); [ -n "$l" ] && { fl_check ok "$1" "the dialog's reply pipe stands: $l"; return 0; }; usleep 300000; n=$((n-1)); done
    fl_check FAIL "$1" "no dialog's reply pipe in $FL_STATE within ${3:-10} s"; return 1
  fi
  if [ "$2" = none ]; then   # nothing asked within the bound (cavekit-site-data.md R1: a switch off, a never-saved site)
    n=$(( ${3:-5} * 3 ))
    while [ $n -gt 0 ]; do l=$(ls $FL_STATE/dialog-*.fifo 2>/dev/null | tail -1); [ -n "$l" ] && { fl_check FAIL "$1" "a dialog was raised: $l"; return 1; }; usleep 300000; n=$((n-1)); done
    fl_check ok "$1" "no dialog within ${3:-5} s"; return 0
  fi
  case $2 in answered) pat='dialog .* -> ';; *) pat="$2";; esac
  l=$(fl_wait "$pat" ${3:-10}) && fl_check ok "$1" "$l" || fl_check FAIL "$1" "no '$pat' in the daemon log within ${3:-10} s"
}
fl_check_keyboard() { # NAME up|down [BOUND]: the keyboard's state by fl_kb (a state, not an edge: already up is up)
  local f n
  case $2 in up) f=1;; down) f=0;; esac
  n=$(( ${3:-8} * 3 ))
  while [ $n -gt 0 ]; do [ "$(fl_kb)" = "$f" ] && { fl_check ok "$1" "the keyboard is $2 (the window server's last IME line for $FL_ID, or the daemon's editorFocused)"; return 0; }; usleep 300000; n=$((n-1)); done
  fl_check FAIL "$1" "the keyboard is not $2 within ${3:-8} s (its last reading: focused ${f:-?} wanted, $(fl_kb) read)"
}
fl_check_content() { # NAME REGION SEL [TEXT]: content in the region (8+ colours), the element's rect meeting it
  local reg nc r meet ev t
  reg=$(fl_region "$2"); nc=$(echo "$reg" | sed -n 's/.*colours \([0-9]*\).*/\1/p'); [ -n "$nc" ] || nc=0
  r=$(fl_screen_rect "$3") || { fl_check FAIL "$1" "no element $3; $reg"; return 1; }
  set -- "$1" "$2" "$3" "${4:-}" $(fl_region_of "$2" | tr ',' ' ') $r
  meet=0; [ ${9} -lt $7 ] && [ ${11} -gt $5 ] && [ ${10} -lt $8 ] && [ ${12} -gt $6 ] && meet=1
  ev="$reg; $3 on the screen at $9,${10}-${11},${12}"
  if [ -n "$4" ]; then t=$(fl_text "$3"); case "$t" in *"$4"*) ev="$ev, text holds [$4]";; *) meet=0; ev="$ev, text [$t] LACKS [$4]";; esac; fi
  if [ $nc -ge 8 ] && [ $meet = 1 ]; then fl_check ok "$1" "$ev"; else fl_check FAIL "$1" "$ev"; fi
}
fl_sample() { # NAME REGION
  local h
  h=$(fl_region "$2" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p'); eval "FL_S_$(echo $1 | tr -c 'A-Za-z0-9_' '_')=$h"; echo "  sample $1 of $2: hash $h"
  # a movie's rectangle: its grid signature too, for a comparison that allows the frame path's own rounding (region-near)
  h=$(fl_screen_sig "$2" 2>/dev/null); [ -n "$h" ] && eval "FL_G_$(echo $1 | tr -c 'A-Za-z0-9_' '_')=$h"
}
fl_check_region_near() { # NAME REGION SAMPLE [TOL]: a movie's rectangle against its sample, the mean difference per channel TOL (2) or less.
  # The same frame of a movie reaches the screen by two paths (the compositor's, the plugin lane's copy) that differ by a
  # level or two a channel all over (2026-11-18: at most 2 of 255, measured on kept screens of a paused video): a hash calls
  # that a different picture, the eye and this do not.
  local g l d tol
  tol=${4:-2}; g=$(eval "echo \$FL_G_$(echo $3 | tr -c 'A-Za-z0-9_' '_')")
  if [ -z "$g" ]; then fl_check FAIL "$1" "no sample $3 with a signature"; return 1; fi
  l=$(/tmp/fbstream /tmp/fl-sig -Q "$(fl_flash_region "$2")" -M "$g" 2>/dev/null); d=$(echo "$l" | sed -n 's/.* griddiff \([0-9.]*\).*/\1/p')
  if [ -n "$d" ] && awk -v d=$d -v t=$tol 'BEGIN { exit !(d <= t) }'; then fl_check ok "$1" "the picture against the sample $3: difference $d ($tol or less)"
  else fl_check FAIL "$1" "the picture against the sample $3: difference ${d:-(none read)} (wanted $tol or less)"; fi
}
fl_check_region_equal() { # NAME REGION [SAMPLE-NAME]
  local s reg h
  s=$(eval "echo \$FL_S_$(echo ${3:-$1} | tr -c 'A-Za-z0-9_' '_')"); reg=$(fl_region "$2"); h=$(echo "$reg" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p')
  if [ -n "$s" ] && [ "$h" = "$s" ]; then fl_check ok "$1" "$reg = the sample's hash"; else fl_check FAIL "$1" "$reg, the sample's hash ${s:-(none)}"; fi
}
fl_check_region_changed() { # NAME REGION [SAMPLE-NAME]
  local s reg h
  s=$(eval "echo \$FL_S_$(echo ${3:-$1} | tr -c 'A-Za-z0-9_' '_')"); reg=$(fl_region "$2"); h=$(echo "$reg" | sed -n 's/.*hash \([0-9a-f]*\).*/\1/p')
  if [ -n "$s" ] && [ "$h" != "$s" ]; then fl_check ok "$1" "$reg against the sample's hash $s"; else fl_check FAIL "$1" "$reg = the sample's hash ${s:-(none)}"; fi
}
# --- hardware with no hand (T-653: no test is a person's; /tmp/hwinput, hwinput.c) ---------------------------------
# the device turned: sensord's own orientation event sent to its subscribers (LunaSysMgr turns the cards). The values
# as CE 3.1.0 took them on 2026-11-16: 4 upright, 3 upside down, 5 and 6 the two landscapes. The turn stands until
# the next one (sensord speaks only when the device really moves): fl_summary turns it back.
fl_turn() { # up|down|left|right
  local v
  case $1 in up) v=4;; down) v=3;; left) v=5;; right) v=6;; *) echo "  fl_turn: $1?"; return 1;; esac
  fl_mark; /tmp/hwinput orientation $v >/dev/null || return 1
  if [ $1 = up ]; then rm -f /tmp/fl-turned; else : > /tmp/fl-turned; fi
  FL_ORIENT=$1
  echo "  the device turned $1 (orientation $v to sensord's subscribers)"
}
# the volume rocker: a key event written to the kernel's gpio-keys device, which hidd reads and publishes
fl_volume() { luna-send -n 1 palm://com.palm.audio/media/status '{}' 2>/dev/null | sed -n 's/.*"volume":\([0-9]*\).*/\1/p'; }
fl_volume_key() { # up|down [TIMES]
  local c n
  case $1 in up) c=115;; down) c=114;; *) return 1;; esac
  fl_mark
  n=${2:-1}; while [ $n -gt 0 ]; do /tmp/hwinput key $c 120 >/dev/null || return 1; usleep 400000; n=$((n-1)); done
  echo "  volume key $1 x${2:-1}: the media volume now $(fl_volume)"
}
fl_volume_mark() { # the first mark of a script is what fl_hw_restore puts back
  FL_VOL=$(fl_volume); [ -f /tmp/fl-vol0 ] || [ -z "$FL_VOL" ] || echo "$FL_VOL" > /tmp/fl-vol0; echo "  the media volume is $FL_VOL"
}
# the system's answer to the rocker, read at the window server: LunaSysMgr logs the alert it raises for the key
# ("alert: got the following message", then the transient alert's activation). On CE 3.1.0 that alert draws nothing
# in the frame buffer (looked 2026-11-16: screenshots 0.1 s and 0.7 s after a key, with and without sound playing,
# show no HUD), so the log line is the reading, and the check says which it saw. The line is the key's: three 4 s
# windows without a key logged none, three with a key up and three with a key down logged it each time (2026-11-16);
# the transient alert is deactivated again some 2.5 s later.
fl_check_volume_hud() { # NAME [BOUND]: since the last volume key
  local l
  l=$(fl_wait 'LunaSysMgr.*slotTransientAlertActivated' ${2:-4} sys) && fl_check ok "$1" "the window server raised its alert for the key (syslog: $(echo "$l" | sed 's/.*LunaSysMgr}: //' | cut -c1-90)); it draws no HUD in the frame buffer on this build" || fl_check FAIL "$1" "the window server logged no alert for the volume key"
}
fl_volume_set() { # N: the media volume put at a known level before the keys (the audio service's own call; setup, not the test)
  luna-send -n 1 palm://com.palm.audio/media/setVolume '{"volume":'"$1"'}' >/dev/null 2>&1; usleep 500000
  echo "  the media volume set to $1: it reads $(fl_volume)"
}
fl_check_volume() { # NAME higher|lower|same|zero: against fl_volume_mark's reading; level: the codec follows it
  local v n l; v=$(fl_volume)
  # level: the speaker's output level (WM8994 numid 74, 0..63) is the media volume's, within two seconds of a change.
  # The daemon sets it from the audio service's events while a sound plays (audio-track.sh): nothing else read it
  if [ "$2" = level ]; then
    n=10; while [ $n -gt 0 ]; do
      v=$(fl_volume); l=$(amixer -c 0 cget numid=74 2>/dev/null | sed -n 's/.*: values=\([0-9]*\).*/\1/p' | head -1)
      [ -n "$v" ] && [ -n "$l" ] && [ "$l" -eq $((v * 63 / 100)) ] && { fl_check ok "$1" "the codec's output level $l of 63 for the media volume $v"; return; }
      usleep 200000; n=$((n-1))
    done
    fl_check FAIL "$1" "the codec's output level ${l:-unread} of 63, the media volume ${v:-unread} wants $(( ${v:-0} * 63 / 100 ))"; return
  fi
  [ -n "$v" ] || { fl_check FAIL "$1" "the audio service gave no media volume"; return; }
  case "$2" in higher|lower|same) [ -n "$FL_VOL" ] || { fl_check FAIL "$1" "no marked volume to compare with (volume-mark read nothing)"; return; };; esac
  case "$2" in
    higher) [ "$v" -gt "${FL_VOL:-0}" ];; lower) [ "$v" -lt "${FL_VOL:-0}" ];; same) [ "$v" = "${FL_VOL:-0}" ];; zero) [ "$v" -eq 0 ];; *) false;;
  esac && fl_check ok "$1" "the media volume $v, $2 (marked $FL_VOL)" || fl_check FAIL "$1" "the media volume $v, wanted $2 (marked $FL_VOL)"
}
# sound with no ear: one second of the output sink's monitor (what PulseAudio hands the codec, after every stream's
# volume), its level by hwinput; "heard" wants a signal there AND the speaker amp on (or a headset in)
fl_sound_level() { # -> "peak P rms R frames N hz H" (hwinput records: the device's parec refuses every stream name)
  /tmp/hwinput record pcm_output.monitor 1000 2>&1
}
# heard: a signal at the sink AND the way out open (the speaker amp on, the media volume above 0: the volume is the
# codec's, after the sink, so the sink's level does not move with it); muted: the signal there and the way out shut;
# silent: no signal. No state passes on an instrument that did not answer: the recorder must hand back its second of
# frames, the mixer its switch and the audio service its volume, or the read is not a reading.
fl_check_sound() { # NAME heard|silent|muted [BOUND] [MIN_RMS] [HZ]: HZ, the pitch wanted, within a tenth
  local n l r h f amp pitch vol read
  n=${3:-10}; amp=?; l="no reading"
  while [ $n -gt 0 ]; do
    l=$(fl_sound_level); r=$(echo "$l" | sed -n 's/.*rms \([0-9]*\).*/\1/p')
    h=$(echo "$l" | sed -n 's/.*hz \([0-9]*\).*/\1/p'); f=$(echo "$l" | sed -n 's/.*frames \([0-9]*\).*/\1/p')
    amp=$(amixer -c 0 cget numid=87 2>/dev/null | sed -n 's/.*: values=on.*/on/p;s/.*: values=off.*/off/p' | head -1)
    vol=$(fl_volume)
    read=1; [ -n "$r" ] && [ -n "$h" ] && [ "${f:-0}" -ge 40000 ] && [ -n "$amp" ] && [ -n "$vol" ] || read=0
    if [ $read = 1 ]; then
      pitch=1; [ -n "$5" ] && { [ $((h * 10)) -ge $(($5 * 9)) ] && [ $((h * 10)) -le $(($5 * 11)) ] || pitch=0; }
      case $2 in
        muted) [ "$r" -ge "${4:-60}" ] && [ $pitch = 1 ] && { [ $amp = off ] || [ "$vol" -eq 0 ]; } && { fl_check ok "$1" "the route muted (the speaker amp $amp, the media volume $vol) with the signal still at the sink ($l): no sound out"; return 0; };;
        heard) [ "$r" -ge "${4:-60}" ] && [ $amp = on ] && [ "$vol" -gt 0 ] && [ $pitch = 1 ] && { fl_check ok "$1" "sound at the output sink: $l, the speaker amp $amp, the media volume $vol${5:+, the pitch wanted $5 Hz}"; return 0; };;
        silent) [ "$r" -lt "${4:-60}" ] && { fl_check ok "$1" "no sound at the output sink: $l"; return 0; };;
      esac
    fi
    n=$((n-2))
  done
  fl_check FAIL "$1" "sound at the output sink: $l, the speaker amp ${amp:-unread}, the media volume ${vol:-unread}; wanted $2${5:+ at $5 Hz}"
}
# a short sound (a drum hit, a spoken symbol) is over before a recorder started after the tap connects: the recorder
# runs ACROSS the gesture. `sound-watch MS` starts it and waits for it to be connected; the gestures follow;
# `expect sound-watched heard|silent [MIN_PEAK]` waits for its end and reads the window's peak (a hit's rms over
# seconds is small) with the way out open, as fl_check_sound does.
# the centiseconds since the boot; and, while a recording runs, how long after its start a gesture came (the envelope's
# steps are 0.2 s: the two together are the time from the finger to the sound)
fl_cs() { sed 's/ .*//; s/\.//' /proc/uptime; }
fl_sound_at() { [ -f /tmp/fl-snd.t0 ] && echo ", $(( ($(fl_cs) - $(cat /tmp/fl-snd.t0)) * 10 )) ms after the recording was asked for"; }
fl_audio_watch() { # the player's audio stream read every second in the background (cavekit-flash.md R8: open and running for a
  # clip's whole length) until fl_check_audio_watched: the codec's PCM state each second (a file read), and every fifth
  # second that the stream on the sound server is the plugin's (pactl, ~50 ms of a core: not each second, beside a
  # rate being measured). Bounded at ten minutes whatever happens to the script.
  rm -f /tmp/fl-aw.out /tmp/fl-aw.stop
  ( local p i s f; p=$(fl_plugin_pid); i=0
    while [ ! -e /tmp/fl-aw.stop ] && [ $i -lt 600 ]; do
      s=stopped; for f in /proc/asound/card*/pcm*p/sub*/status; do grep -q 'state: RUNNING' $f 2>/dev/null && s=running; done
      [ -n "$p" ] && [ -d /proc/$p ] || s=no-plugin
      if [ $((i % 5)) = 0 ] && [ $s = running ]; then pactl list 2>/dev/null | grep -q "application.process.id = \"$p\"" || s=not-the-plugin; fi
      echo "$(fl_cs) $s" >> /tmp/fl-aw.out; i=$((i+1)); sleep 1
    done ) >/dev/null 2>&1 &
  echo "  the audio watched every second from here"
}
fl_check_audio_watched() { # NAME running: every reading since fl_audio_watch running, but those of the last 3 s (the
  # stream closes at the clip's end, which the script has just read)
  local now l t st n bad first last
  touch /tmp/fl-aw.stop; usleep 1200000; now=$(fl_cs); n=0; bad=""; first=""; last=""
  while read -r t st; do
    [ $((now - t)) -lt 300 ] && continue
    n=$((n+1)); [ -z "$first" ] && first=$t; last=$t
    [ "$st" = running ] || { [ -z "$bad" ] && bad="$st at +$(( (t - first) / 100 )) s"; }
  done < /tmp/fl-aw.out
  rm -f /tmp/fl-aw.out /tmp/fl-aw.stop
  if [ $n -lt 3 ]; then fl_check FAIL "$1" "the audio watched: $n readings, too few"
  elif [ -n "$bad" ]; then fl_check FAIL "$1" "the audio watched: $n readings over $(( (last - first) / 100 )) s, not running: $bad"
  else fl_check ok "$1" "the audio watched: $n readings over $(( (last - first) / 100 )) s, all running, the stream the plugin's"; fi
}
# The sink's samples themselves over a title's minute (cavekit-flash.md R14: dropouts and clicks counted, a tap's sound
# timed): hwinput writes them raw beside the level's line, with the first sample's time in the clock the finger's trace
# has. On /media/internal (a minute is 10.6 MB; /tmp is a 40 MB tmpfs). The runner pulls the file and the trace.
# With a REGION (T-584) the frame sampler reads that region over the same time (fbstream -C ... -T): every read's time,
# whether the card flipped, the mean light and the hash, for a sound against the picture that shows its event and a
# tap against its first changed picture (tools/host/av-sync.py). The sink's latency is read before and after: what
# the monitor records is what the sink mixed, which the speaker plays that much later.
fl_sound_record() { # MS [REGION]
  mkdir -p $FL_KEEP; rm -f $FL_KEEP/sound.raw $FL_KEEP/sound.raw.t $FL_KEEP/sound.fin $FL_KEEP/pic.tl $FL_KEEP/sink.lat /tmp/fl-sndrec.out /tmp/fl-pic.out; : > $FL_KEEP/sound.fin
  pactl list sinks 2>/dev/null | grep -i 'name:\|state:\|latency' | sed 's/^/before /' > $FL_KEEP/sink.lat
  # and twice while it records: before and after, the sink is often idle (no latency then), 2026-11-27's sync rounds
  ( usleep $(( $1 * 333 )); pactl list sinks 2>/dev/null | grep -i 'name:\|state:\|latency' | sed 's/^/during /' >> $FL_KEEP/sink.lat
    usleep $(( $1 * 333 )); pactl list sinks 2>/dev/null | grep -i 'name:\|state:\|latency' | sed 's/^/during /' >> $FL_KEEP/sink.lat ) >/dev/null 2>&1 &
  /tmp/hwinput record pcm_output.monitor $1 hwinput $FL_KEEP/sound.raw > /tmp/fl-sndrec.out 2>&1 & FL_RP=$!
  if [ -n "${2:-}" ]; then
    /tmp/fbstream /tmp/fl-pic.grids -C "$(fl_flash_region "$2")" -s $(( $1 / 1000 + 1 )) -P 1000 -T $FL_KEEP/pic.tl > /tmp/fl-pic.out 2>&1 & FL_PP=$!
  fi
  [ -n "${FINGER_TRACE:-}" ] || { export FINGER_TRACE=$FL_KEEP/sound.fin; FL_RT=1; }
  usleep 900000; echo "  the sink's samples recorded for $1 ms from here${2:+, and the pictures of $2}"
}
fl_sound_record_end() {
  [ -n "${FL_RP:-}" ] && wait $FL_RP 2>/dev/null
  [ -n "${FL_PP:-}" ] && { wait $FL_PP 2>/dev/null; sed 's/^/  pictures: /' /tmp/fl-pic.out | cut -c1-200; rm -f /tmp/fl-pic.grids /tmp/fl-pic.out; }
  [ -f $FL_KEEP/sink.lat ] && pactl list sinks 2>/dev/null | grep -i 'name:\|state:\|latency' | sed 's/^/after /' >> $FL_KEEP/sink.lat
  [ "${FL_RT:-}" = 1 ] && unset FINGER_TRACE
  unset FL_RP FL_RT FL_PP
  sed 's/^/  recorded: /' /tmp/fl-sndrec.out 2>/dev/null | cut -c1-200
  grep '^pcm ' /tmp/fl-sndrec.out 2>/dev/null || echo "  recorded: no samples file (the recorder's words above)"
}
fl_sound_watch() { # MS
  rm -f /tmp/fl-snd.out; fl_cs > /tmp/fl-snd.t0
  /tmp/hwinput record pcm_output.monitor ${1:-3000} > /tmp/fl-snd.out 2>&1 &
  usleep 900000; echo "  the sink recorded for ${1:-3000} ms from here"
}
# why a sound was not heard, into the run's text: the sound server's streams with their volumes, and what the daemon
# said of the plugin's stream over the whole run
fl_sound_why() {
  pactl list 2>/dev/null | awk '/^Sink Input #/ {i=1; s=$3; v=""; c=""} /^[^ \t]/ && !/^Sink Input #/ {i=0} i && /^\tVolume:/ {v=$0} i && /^\tCorked:/ {c=$2} i && /application.name = / {print "  stream " s " corked " c " " v " " $0}' | tr -s ' \t' ' ' | cut -c1-220
  grep -a 'flash audio\|audio-on\|audio-off\|audio: ' $FL_LOG 2>/dev/null | tail -n 12 | cut -c1-200 | sed 's/^/  log: /'
}
fl_check_sound_watched() { # NAME heard|silent [MIN_PEAK]
  local n l pk f amp vol
  n=40; while [ $n -gt 0 ] && ! grep -q 'frames\|hwinput:' /tmp/fl-snd.out 2>/dev/null; do usleep 500000; n=$((n-1)); done
  l=$(cat /tmp/fl-snd.out 2>/dev/null); pk=$(echo "$l" | sed -n 's/.*peak \([0-9]*\).*/\1/p'); f=$(echo "$l" | sed -n 's/.*frames \([0-9]*\).*/\1/p')
  amp=$(amixer -c 0 cget numid=87 2>/dev/null | sed -n 's/.*: values=on.*/on/p;s/.*: values=off.*/off/p' | head -1); vol=$(fl_volume)
  rm -f /tmp/fl-snd.t0
  if [ -z "$pk" ] || [ "${f:-0}" -lt 40000 ] || [ -z "$amp" ] || [ -z "$vol" ]; then fl_check FAIL "$1" "no reading of the sink over the gesture: [$l], the amp ${amp:-unread}, the volume ${vol:-unread}"; return; fi
  case $2 in
    heard) [ "$pk" -ge "${3:-1500}" ] && [ $amp = on ] && [ "$vol" -gt 0 ] && fl_check ok "$1" "sound at the output sink over the gesture: $l, the speaker amp $amp, the media volume $vol" || { fl_sound_why; fl_check FAIL "$1" "the sink over the gesture: $l, the speaker amp $amp, the media volume $vol; wanted heard (a peak of ${3:-1500})"; };;
    silent) [ "$pk" -lt "${3:-1500}" ] && fl_check ok "$1" "no sound at the output sink over the gesture: $l" || fl_check FAIL "$1" "the sink over the gesture: $l; wanted silent";;
    *) fl_check FAIL "$1" "sound-watched takes heard or silent";;
  esac
}
# another app in front, then the browser asked for a page the way an app asks (the application manager's launch with a
# target: what Email and Messaging send for a tapped link)
fl_app_pids() { luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 "\"$1\"" | grep processid | sed 's/.*"processid": *"\([0-9]*\)".*/\1/'; }
fl_launch_from() { # OTHER_APP_ID URL
  local pid
  luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$1"'"}' >/dev/null 2>&1; sleep 4
  pid=$(fl_app_pids "$1" | head -1); [ -n "$pid" ] || { echo "  $1 did not start"; return 1; }
  echo "$1" > /tmp/fl-other-app
  fl_mark
  luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$FL_ID"'","params":{"target":"'"$2"'"}}' >/dev/null 2>&1
  echo "  $1 in front (process $pid), then the browser launched with the target $2"
}
# The card's life (cavekit-flash.md R9, R10): this shell's card closed by the application manager, sent behind another
# app, and brought back from the card view
# A new card of this shell on URL (after card-close: `launch` only sends a URL to the page the card had, gone with it),
# its load done and a frame painted
# The old card must be gone (card-close's) and a card process there after the load: a reopening that reached the
# old card would measure nothing new (the review of 2026-11-20).
fl_card_open() { # URL [SECS]
  local old i=0
  old=$(fl_app_pids "$FL_ID")
  while [ -n "$old" ] && [ $i -lt 10 ]; do sleep 1; i=$((i+1)); old=$(fl_app_pids "$FL_ID"); done
  [ -z "$old" ] || { echo "  card-open: the old card (process $old) still there"; return 1; }
  fl_mark
  luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$FL_ID"'","params":{"target":"'"$1"'"}}' >/dev/null 2>&1
  fl_wait_load ${2:-40} >/dev/null || { echo "  card-open: no load done for $1 in ${2:-40} s"; return 1; }
  [ -n "$(fl_app_pids "$FL_ID")" ] || { echo "  card-open: loaded, but no card process of $FL_ID"; return 1; }
  echo "  card-open: a new card (process $(fl_app_pids "$FL_ID" | tr '\n' ' '))"
  FL_HDR=0; FL_PB=""; fl_wait_painted 20 >/dev/null
}
fl_card_close() { local pid n=0; for pid in $(fl_app_pids "$FL_ID"); do luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1; n=$((n+1)); done; fl_cs > /tmp/fl-closed-at; echo "  the card closed ($n process(es))"; }
fl_card_away() { # OTHER_APP_ID
  luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$1"'"}' >/dev/null 2>&1; fl_mark; echo "$1" > /tmp/fl-other-app; fl_cs > /tmp/fl-away-at
  echo "  $1 asked to the front (the log marked), the card behind it"
}
# Back: the app in front closed (the system then shows its card view, this card in the middle) and the card tapped there,
# as a person does. A launch with no target is NOT a way back: both this browser and the stock one open a new card for it.
# Two ways this went wrong (t714 m2 and m5, 2026-12-06/07): the system went straight back to this card when the other
# app closed, and the tap in the middle hit the page (a link); the other app's card was still closing in the middle of
# the card view, and the tap opened it again, this card left frozen behind. So: the log marked before the close, the
# other app waited for until it is off the running list, and the tap made only when this card has not come to the front
# by itself (the daemon's "card thawed"); then the thaw waited for, and said when it does not come.
fl_card_back() {
  local pid o i=0 how
  o=$(cat /tmp/fl-other-app 2>/dev/null)
  fl_mark
  for pid in $(fl_app_pids "$o"); do luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1; done
  while [ -n "$o" ] && [ -n "$(fl_app_pids "$o")" ] && [ $i -lt 10 ]; do sleep 1; i=$((i+1)); done
  rm -f /tmp/fl-other-app; sleep 3
  if fl_wait 'card thawed' 1 >/dev/null; then how="the card came to the front by itself, no tap"
  else /tmp/finger tap 384 512; if fl_wait 'card thawed' 6 >/dev/null; then how="the card tapped in the card view"; else how="the card tapped in the card view, NO thaw within 6 s (another card in front?)"; fi; fi
  fl_mark; fl_cs > /tmp/fl-back-at; echo "  the other app closed ($i s off the list), $how (the log marked)"
}
# Two cards at once (cavekit-flash.md R10). A second card of this shell on URL beside the one there. Mochi and Mojo:
# the shell's new-card button, then the address through the inject channel (a launch with a target takes the page
# into the card they have). Enyo: a launch with a target, which opens a new card there, as a link from another app
# does (its new-card button opens a card with the shell's own start page and no page in the daemon until an address
# is entered; measured 2026-11-24). Its page connected to the daemon, its load done and a frame painted. The inject channel then speaks to the new card (the newest); `inject target focus`
# turns it to whichever card is in front, `inject target last` back.
fl_card_second() { # URL [SECS]
  if [ $FL_V = enyo ]; then
    fl_mark
    luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$FL_ID"'","params":{"target":"'"$1"'"}}' >/dev/null 2>&1
    fl_wait 'jihad-bs. connect [0-9]' 20 >/dev/null || { echo "  card-second: no new page connected to the daemon in 20 s of the launch"; return 1; }
    fl_wait_load ${2:-40} >/dev/null || { echo "  card-second: no load done for $1 in ${2:-40} s"; return 1; }
    FL_HDR=0; FL_PB=""; fl_wait_painted 20 >/dev/null
  else
    fl_chrome_tap newcard >/dev/null || return 1
    fl_wait 'jihad-bs. connect [0-9]' 20 >/dev/null || { echo "  card-second: no new page connected to the daemon in 20 s of the new-card button's tap"; return 1; }
    FL_HDR=0; FL_PB=""; fl_wait_painted 20 >/dev/null
    fl_load "$1" ${2:-40} || { echo "  card-second: no load done for $1 in ${2:-40} s"; return 1; }
  fi
  echo "  card-second: a second card on $1"
}
# The card view as a person reaches it here: the other app in front (card-away's) closed, and the system shows the
# cards. Nothing is tapped: `card-pick X Y` taps the card wanted (screen px; the log marked before the tap).
fl_card_view() {
  local pid o n=0 i=0
  o=$(cat /tmp/fl-other-app 2>/dev/null)
  while [ -z "$(fl_app_pids "$o")" ] && [ $i -lt 10 ]; do sleep 1; i=$((i+1)); done   # an app just launched is not listed at once
  for pid in $(fl_app_pids "$o"); do luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1; n=$((n+1)); done
  rm -f /tmp/fl-other-app; sleep 3; echo "  the other app ($o, $n process(es), listed after $i s) closed: the card view"
}
# The system's UI restarted (as sysmgr-restart.sh does it): every card is closed with it, the shell's daemon runs on. With
# the USB cable in, the restart raises the "Connected / USB Drive" alert in the upper right, which stays until tapped:
# the tap belongs to the restart (the owner's rule). What stays across it (the wallpaper) is read after.
fl_sysmgr_restart() {
  local n=0
  killall -9 LunaSysMgr
  while [ $n -lt 30 ]; do [ "$(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | grep -c returnValue)" = 1 ] && break; sleep 2; n=$((n+1)); done
  sleep 45; /tmp/finger tap 583 232; sleep 2; /tmp/finger tap 583 232; sleep 1; fl_mark
  echo "  LunaSysMgr restarted (the manager answered after $((n * 2)) s), the USB alert's Close tapped; the log marked"
}
fl_card_pick() { fl_mark; /tmp/finger tap $1 $2; fl_cs > /tmp/fl-back-at; echo "  the card at $1,$2 tapped in the card view (the log marked)"; }
# the plugin's streams on the sound server, by their index: marked, then gone (a reload: the old stream closed, a new
# one may open)
fl_audio_streams() { local p; p=$(fl_plugin_pid); [ -n "$p" ] || return 0; pactl list sink-inputs 2>/dev/null | awk -v p="\"$p\"" '/^Sink Input #/ {i=substr($3,2)} /application.process.id = / && $3 == p {print i}'; }
fl_audio_mark() { fl_audio_streams > /tmp/fl-audio-mark; echo "  the plugin's streams marked: $(tr '\n' ' ' < /tmp/fl-audio-mark)"; }
fl_check_audio_renewed() { # NAME [BOUND]: every stream marked is gone within the bound (from the last gesture); the ones open now are named
  local n i left now
  n=$(( ${2:-2} * 4 )); left=x
  while [ $n -gt 0 ]; do
    now=$(fl_audio_streams | tr '\n' ' '); left=""
    for i in $(cat /tmp/fl-audio-mark 2>/dev/null); do case " $now " in *" $i "*) left="$left $i";; esac; done
    [ -z "$left" ] && break; usleep 250000; n=$((n-1))
  done
  if [ ! -s /tmp/fl-audio-mark ]; then fl_check FAIL "$1" "no stream was marked"
  elif [ -z "$left" ]; then fl_check ok "$1" "the marked streams ($(tr '\n' ' ' < /tmp/fl-audio-mark)) are gone within ${2:-2} s; open now: ${now:-none}"
  else fl_check FAIL "$1" "still open after ${2:-2} s:$left (open now: $now)"; fi
}
# The movie's life (cavekit-flash.md R10): every plugin-container of this shell, and the daemon's resident memory
fl_plugin_pids() { local p c; for p in $(pgrep -f plugin-container 2>/dev/null); do c=$(tr '\0' ' ' < /proc/$p/cmdline 2>/dev/null); case "$c" in *applications/$FL_ID/*plugin-container*) echo $p;; esac; done; }
fl_check_wallpaper() { # NAME TEXT [BOUND]: the system's wallpaper preference names TEXT (its file's name) within BOUND s
  local n w
  n=$(( ${3:-10} * 2 ))
  while [ $n -gt 0 ]; do
    w=$(luna-send -n 1 palm://com.palm.systemservice/getPreferences '{"keys":["wallpaper"]}' 2>/dev/null | sed -n 's/.*"wallpaperName": *"\([^"]*\)".*/\1/p')
    case "$w" in *"$2"*) fl_check ok "$1" "the wallpaper is $w"; return 0;; esac
    usleep 500000; n=$((n - 1))
  done
  fl_check FAIL "$1" "the wallpaper is ${w:-(none read)}, not $2, after ${3:-10} s"
}
# The system's media index, which is what the Photos app lists (cavekit-image-menu.md R4). db8's media kinds refuse an
# anonymous reader ("db: permission denied", 2026-11-28): read under the Photos app's own name.
fl_photos_find() { luna-send -n 1 -a com.palm.app.photos palm://com.palm.db/find '{"query":{"from":"'"$1"'","where":[{"prop":"path","op":"=","val":"'"$2"'"}]}}' 2>&1; }
fl_check_photos() { # NAME FILE ALBUM|absent [BOUND]: /media/internal/FILE is in the media index in the album named ALBUM, or is in it no longer
  local n r a al
  n=$(( ${4:-60} / 2 ))
  while [ $n -gt 0 ]; do
    r=$(fl_photos_find com.palm.media.image.file:1 "/media/internal/$2")
    case "$3:$r" in
      absent:*'"results":[]'*) fl_check ok "$1" "the media index has no /media/internal/$2"; return 0;;
      absent:*) ;;
      *:*'"_id"'*)
        a=$(echo "$r" | sed -n 's/.*"albumPath":"\([^"]*\)".*/\1/p')
        al=$(fl_photos_find com.palm.media.image.album:1 "$a" | sed -n 's/.*"name":"\([^"]*\)".*/\1/p')
        [ "$al" = "$3" ] && fl_check ok "$1" "the media index lists /media/internal/$2 in the album $al" || fl_check FAIL "$1" "the media index lists /media/internal/$2 in the album [$al], not $3"
        return 0;;
    esac
    sleep 2; n=$((n - 1))
  done
  # the system's file watcher was found wedged once (2026-11-29: "We already are running an activity" at every change, its
  # indexing half gone, nothing indexed until its job was restarted): a failure here says whether that is the state
  a=$(grep -c 'filenotifyd.*We already are running an activity' /var/log/messages 2>/dev/null)
  [ "$3" = absent ] && fl_check FAIL "$1" "the media index still lists /media/internal/$2 after ${4:-60} s" || fl_check FAIL "$1" "the media index does not list /media/internal/$2 after ${4:-60} s (the file watcher's 'already running an activity' lines: ${a:-0}): $(echo "$r" | cut -c1-120)"
}
fl_check_file_sum() { # NAME PATH MD5: the file's bytes are the ones the server sent (not drawn again)
  local m
  m=$(md5sum "$2" 2>/dev/null | cut -d' ' -f1)
  [ "$m" = "$3" ] && fl_check ok "$1" "$2 ($(wc -c < "$2") bytes) has the md5 $m" || fl_check FAIL "$1" "$2 has the md5 [${m:-no file}], wanted $3"
}
fl_check_no_file() { # NAME GLOB [BOUND]: no file the glob names is on the device within BOUND s (a scratch file removed, no partial file left)
  local n f
  n=$(( ${3:-5} * 2 ))
  while [ $n -gt 0 ]; do
    f=$(ls -d $2 2>/dev/null | head -3 | tr '\n' ' ')
    [ -z "$f" ] && { fl_check ok "$1" "no file $2"; return 0; }
    usleep 500000; n=$((n - 1))
  done
  fl_check FAIL "$1" "still there after ${3:-5} s: $f"
}
# the wallpaper the fixture kept (suite/fixtures/wallpaper.sh: /media/internal/.jihad-fl-wallpaper.json) is the system's
# still, and its file is still in the system's own folder (R5: a refused image leaves the wallpaper as it was; the
# wallpaper before a new one stays the system's to pick)
fl_wallpaper_kept() { sed -n 's/.*"'"$1"'": *"\([^"]*\)".*/\1/p' /media/internal/.jihad-fl-wallpaper.json 2>/dev/null | sed 's/\\\//\//g'; }
fl_check_wallpaper_kept() { # NAME now|file: the wallpaper preference still names the kept one | the kept one's file is still there
  local k f w
  k=$(fl_wallpaper_kept wallpaperName); f=$(fl_wallpaper_kept wallpaperFile)
  [ -n "$k" ] || { fl_check FAIL "$1" "no kept wallpaper (fixture: wallpaper)"; return 1; }
  if [ "$2" = file ]; then
    [ -s "$f" ] && fl_check ok "$1" "the wallpaper before ($k) is still in the system's folder ($(wc -c < "$f") bytes)" || fl_check FAIL "$1" "the wallpaper before ($f) is gone"
  else
    w=$(luna-send -n 1 palm://com.palm.systemservice/getPreferences '{"keys":["wallpaper"]}' 2>/dev/null | sed -n 's/.*"wallpaperName": *"\([^"]*\)".*/\1/p')
    [ "$w" = "$k" ] && fl_check ok "$1" "the wallpaper is still $w" || fl_check FAIL "$1" "the wallpaper is ${w:-(none read)}, was $k"
  fi
}
fl_check_plugins() { # NAME MAX: at most MAX plugin-containers of this shell, none stopped or in a disk wait
  local n p st l=""
  n=0; for p in $(fl_plugin_pids); do st=$(sed 's/.*) //' /proc/$p/stat 2>/dev/null | cut -d' ' -f1); l="$l $p:$st"; n=$((n+1)); case "$st" in T|D|Z) n=$((n+100));; esac; done
  if [ $n -le $2 ]; then fl_check ok "$1" "plugin-containers:${l:- none} (at most $2)"; else fl_check FAIL "$1" "plugin-containers:$l (wanted at most $2, none stopped)"; fi
}
# The daemon a round runs against is daemon-start.sh's hand daemon, not the upstart job (stopped for the round: its
# status names no process, and flash-life-cycles-* read an empty pid, 2026-11-19); the job's own when no hand daemon is
# up. The loader's command line names the shell's own library path ("/<app id>/deviceroot/hl": the Enyo id is a prefix
# of the other two, the "/deviceroot" after it is not).
fl_daemon_pid() {
  local p
  local all="" q
  for p in $(pidof ld-2.23.so); do
    case "$(tr '\0' ' ' 2>/dev/null < /proc/$p/cmdline)" in
      *plugin-container*) ;;
      *jihad-browserserver*"/$FL_ID/deviceroot/hl"*) all="$all $p";;
    esac
  done
  # a child the daemon has forked and not yet exec'ed (its sound scripts, once a second while a movie sounds) carries
  # the daemon's command line for a moment: the daemon is the one that was started first (the 22nd field of its stat
  # file). "The one whose parent is not another of them" stood here before, and a child whose own parent had gone
  # already (init's child for that moment) was taken for the daemon: a memory check of twenty cycles said "the
  # daemon is another process" of a daemon that had not moved (2026-11-24, docs/rounds/t580-2026-11-24/final-cycles2).
  local best="" t0="" t
  for p in $all; do
    t=$(sed 's/.*) //' /proc/$p/stat 2>/dev/null | cut -d' ' -f20)
    [ -n "$t" ] || continue
    if [ -z "$t0" ] || [ "$t" -lt "$t0" ]; then t0=$t; best=$p; fi
  done
  [ -n "$best" ] && { echo $best; return 0; }
  initctl status $FL_JOB 2>/dev/null | sed -n 's/.*process \([0-9]*\).*/\1/p'
}
# (the kernel writes a tab after the colon: a pattern of spaces alone read nothing, 2026-11-24)
# the daemon's CPU from a mark (T-697, cavekit-youtube-acceleration.md R2: "the daemon's CPU, its main thread's and its
# memory are recorded"): jiffies of 10 ms, its threads together and its main thread, over the mark's time; its memory now
fl_cpu_jif() { # PID [TID]: utime + stime
  local f=/proc/$1/stat; [ -n "${2:-}" ] && f=/proc/$1/task/$2/stat
  set -- $(sed 's/^.*) //' $f 2>/dev/null); echo $(( ${12:-0} + ${13:-0} ))
}
fl_cpu_mark() { local p; p=$(fl_daemon_pid); echo "$p $(fl_cpu_jif $p) $(fl_cpu_jif $p $p) $(fl_cs)" > /tmp/fl-cpu0; echo "  the daemon's CPU marked (process $p)"; }
fl_cpu_say() { # NAME
  local p a m t s
  set -- "$1" $(cat /tmp/fl-cpu0 2>/dev/null)
  p=$(fl_daemon_pid)
  if [ "$p" != "${2:-}" ]; then echo "  cpu $1: no mark of this daemon (process $p, marked ${2:-none})"; return; fi
  a=$(( $(fl_cpu_jif $p) - $3 )); m=$(( $(fl_cpu_jif $p $p) - $4 )); t=$(( $(fl_cs) - $5 ))
  [ $t -gt 0 ] || t=1
  echo "  cpu $1: over $(( t / 100 )) s the daemon $(( a * 100 / t )) % of a core, its main thread $(( m * 100 / t )) %; resident $(( $(fl_rss_kb) / 1024 )) MB; the load $(cut -d' ' -f1 /proc/loadavg)"
}
fl_rss_kb() { sed -n 's/^VmRSS:[[:space:]]*\([0-9]*\) kB/\1/p' /proc/$(fl_daemon_pid)/status 2>/dev/null; }
# (T-699: the daemon's mappings are kept at the mark, and when the check fails they are kept again beside the mark's
# and the daemon's whole log, for the host to pull: which mapping grew, and what the daemon was doing)
fl_rss_mark() { fl_rss_kb > /tmp/fl-rss0; echo "$(fl_daemon_pid)" > /tmp/fl-rss0.pid; cat /proc/$(fl_daemon_pid)/smaps > /tmp/fl-smaps0 2>/dev/null; echo "  the daemon's resident memory marked: $(cat /tmp/fl-rss0) kB (process $(cat /tmp/fl-rss0.pid))"; }
fl_rss_keep() {
  cp /tmp/fl-smaps0 $FL_KEEP/rss-smaps0.txt 2>/dev/null; cat /proc/$(fl_daemon_pid)/smaps > $FL_KEEP/rss-smaps1.txt 2>/dev/null
  gzip -c "$FL_LOG" > $FL_KEEP/rss-daemon.log.gz 2>/dev/null
  echo "  memory kept: $FL_KEEP/rss-smaps0.txt $FL_KEEP/rss-smaps1.txt $FL_KEEP/rss-daemon.log.gz"
}
fl_check_rss_within() { # NAME KB: the daemon's resident memory now within KB of the mark, the same process
  local a b
  a=$(cat /tmp/fl-rss0 2>/dev/null); b=$(fl_rss_kb)
  if [ -z "$a" ] || [ -z "$b" ]; then fl_check FAIL "$1" "no reading (marked ${a:-none}, now ${b:-none})"
  elif [ "$(fl_daemon_pid)" != "$(cat /tmp/fl-rss0.pid)" ]; then fl_check FAIL "$1" "the daemon is another process than at the mark (process $(fl_daemon_pid), marked $(cat /tmp/fl-rss0.pid))"
  elif [ $((b - a)) -le $2 ]; then fl_check ok "$1" "the daemon's resident memory $b kB, $((b - a)) kB from the mark (at most $2)"
  else fl_check FAIL "$1" "the daemon's resident memory $b kB, $((b - a)) kB over the mark (at most $2)"; fl_rss_keep; fi
  rm -f /tmp/fl-rss0 /tmp/fl-rss0.pid /tmp/fl-smaps0
}
# The device's memory under a heavy movie (cavekit-flash.md R10): what is left (free, cached and free swap) is at
# least KB, the kernel has killed nothing for memory since the script began (its log's lines counted at fl_init), and
# the player and the daemon are both there; their resident memory is printed with it.
# The kernel's kills for memory since the script began. Not a count then and a count now: the kernel's ring is bounded,
# old lines leave it as new ones come, and two kills behind five old lines gone read as "-3 since" and passed (the
# review of 2026-11-24, F-005). The last such line at the start is kept; the lines after it now are the new ones, and
# if it has left the ring every line there counts.
fl_oom_lines() { dmesg 2>/dev/null | grep 'Out of memory\|Killed process\|lowmemorykiller\|send sigkill to'; }
fl_oom_last() { fl_oom_lines | tail -n 1; }
fl_oom_since() { fl_oom_lines | awk -v l="$(cat /tmp/fl-oom0 2>/dev/null)" 'BEGIN { f = (l == "") } f { n++ } $0 == l { f = 1; n = 0 } END { print f ? n + 0 : NR }'; }
fl_check_memory_left() { # NAME KB
  local free cached swap left k1 p d q
  free=$(sed -n 's/^MemFree:[^0-9]*\([0-9]*\) kB/\1/p' /proc/meminfo); cached=$(sed -n 's/^Cached:[^0-9]*\([0-9]*\) kB/\1/p' /proc/meminfo)
  swap=$(sed -n 's/^SwapFree:[^0-9]*\([0-9]*\) kB/\1/p' /proc/meminfo); left=$(( ${free:-0} + ${cached:-0} + ${swap:-0} ))
  k1=$(fl_oom_since)
  p=""; for q in $(fl_plugin_pids); do p="$p $(sed -n 's/^VmRSS:[[:space:]]*\([0-9]*\) kB/\1/p' /proc/$q/status 2>/dev/null)"; done
  d=$(fl_rss_kb)
  q="left $left kB (free ${free:-?}, cached ${cached:-?}, free swap ${swap:-?}), the player's resident memory${p:- none} kB, the daemon's ${d:-none} kB, the kernel's kills for memory since the script began: ${k1:-unread}"
  if [ $left -ge $2 ] && [ "${k1:-1}" = 0 ] && [ -n "$p" ] && [ -n "$d" ]; then fl_check ok "$1" "$q (at least $2 left)"; else fl_check FAIL "$1" "$q (wanted at least $2 left, no kill, the player and the daemon there)"; fi
}
fl_hw_restore() {
  local pid
  [ -f /tmp/fl-turned ] && fl_turn up
  if [ -s /tmp/fl-vol0 ]; then
    luna-send -n 1 palm://com.palm.audio/media/setVolume '{"volume":'"$(cat /tmp/fl-vol0)"'}' >/dev/null 2>&1; rm -f /tmp/fl-vol0
  fi
  if [ -f /tmp/fl-other-app ]; then
    for pid in $(fl_app_pids "$(cat /tmp/fl-other-app)"); do luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1; done
    rm -f /tmp/fl-other-app
  fi
  return 0
}
fl_summary() { fl_hw_restore; echo "CHECKS $FL_CHECKS FAILS $FL_FAILS"; [ $FL_FAILS = 0 ]; }
