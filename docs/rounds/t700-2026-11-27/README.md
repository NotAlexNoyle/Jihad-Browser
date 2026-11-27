# T-700: a movie beside a text field loses its frames until tapped (2026-11-27)

## What it was

A tap on a text field of the page a movie stands in blurs the movie's element. The engine turned that DOM blur into
Palm's lose-focus (`nsPluginInstanceOwner::ProcessEvent`, the headless arm), and Flash gives a movie without the
focus no frames of its own: the movie was drawn by the daemon's fallback alone until it was tapped again.

## What the stock browser does (read in `libWebKitLuna.so`, the device's, unstripped)

- `WebCore::PluginView::setFocus(bool)` at 0x4e7eb4 is one instruction, a branch to `WebCore::Widget::setFocus(bool)`
  at 0x552a5c, which is `bx lr`: an element's focus or blur reaches a plugin as nothing.
- `PluginView::handleEvent` (0x4de9e0) hands on to `handleKeyboardEvent` and `handleMouseEvent` only.
- The two system events (type 0x100; 3 gain-focus, 4 lose-focus) are built by `handlePageGainFocus` (0x4e6df0) and
  `handlePageLoseFocus` (0x4e6dc4) alone, reached through `PageGainFocusIterateCallback` and
  `PageLoseFocusIterateCallback`: the page's.

## The change

Engine 0136 (`cd465fa2a7`): the blur sends nothing. The element's focus still says gain-focus (Palm's host sends
neither; a movie that has the focus takes it as nothing, and every key script was proven with it).

## The runs (`flash-focus-field`: a clip playing, the movie tapped, the page's field tapped and "ab" typed, the
keyboard hidden, the rate read over five seconds, the movie tapped again; changed pictures a second, floor 12)

| | Enyo | Mochi | Mojo |
|---|---|---|---|
| engine 0135, after the field's tap (`before/`) | 6.8 | 6.8 | 6.6 |
| engine 0136, after the field's tap (`after/`) | 21.2 | 20.0 | 22.8 |
| before the tap, either engine | 19.0 to 23.7 | | |

On 0135 the three shells fail that one check and pass the others (Mojo's first reading, right after the movie's box
appeared, also read 8.7 with one gap of 1.4 s: the clip's start). On 0136: 3 of 3 pass.

Beside it on 0136 (`keys/`, 21 runs): `flash-input-keys`, `-keyhold`, `-kernel`, `-tap`, `-lock`, `flash-two-cards`
and `keyboard-arbitration` in the three shells: 20 pass. Mojo's `keyboard-arbitration` failed its address bar's
comparison (the bar's picture after the key against a sample taken one second after the page was ready); the kept
frame shows the address with no letter added and the key at the movie (`keydown 65 97`). Run twice more in
`arb1/`, `arb2/`.

## The thaw's focus call goes (the review of 2026-11-27, H-001, H-011, H-012)

Engine 0135 and the daemon's `thaw()` told a card's movies they have the focus when the card came in front, to undo a
lose-focus another card's tap had caused. With 0136 nothing sends lose-focus. `flash-two-cards` with the call left
out (`JIHAD_THAW_FOCUS=0`, `suite/flash-two-cards-nofocus.test`, `nofocus/`), the second card in front again and
then once more, changed pictures a second:

| | Enyo | Mochi | Mojo |
|---|---|---|---|
| the call made (`keys/`) | 15.3, 14.7 | 15.3, 14.3 | 13.3, 15.0 |
| the call left out (`nofocus/`) | 15.7, 16.3 | 17.0, 16.0 | 15.7, 15.3 |

The call is removed from the daemon (it waited on the plugin child under the frame lock at every thaw), the switch
with it; the engine's `jihad_plugin_palm_page_focus` and `GoannaRenderPage::PluginPageFocus` stay, called by nothing.
`final/` is `flash-two-cards` and `flash-focus-field` on that daemon.
