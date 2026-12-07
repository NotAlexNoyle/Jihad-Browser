---
created: "2026-12-07"
last_edited: "2026-12-07"
complexity: medium
---

# Cavekit: Mojo Toolbar Icons

## Scope
The owner, 2026-12-07: **"new kit: make all the mojo toolbar icons in the exact same style and color so that when
themes change them no buttons look out of place"**.

Where it stands (2026-12-07, when the kit was written; nothing of it built): Mojo's bottom command bar shows seven
buttons, in this order: back, forward, home, new card, the library (its menu holds Bookmarks, History and Downloads;
the button shows a bookmark glyph), share and find. Back, forward and share can be disabled; any of the seven can be
pressed. Their icons mix three looks:
- the framework's own embossed grey: back, forward and new card;
- flat white silhouettes: home, share and find;
- a stock grey bookmark: the library.
A worn Persona whose text colour is dark swaps in a dark copy set that is itself mixed: some icons shaded, some solid
black, and a different new card glyph.

**The owner's three answers, 2026-12-07 (asked the same day):**
1. The look every icon shares: **webOS embossed grey**, the stock Mojo look of the framework's back, forward and new
   card glyphs (a soft grey gradient with a bevel), redrawn for every icon.
2. What a worn Persona does: **tinted to the theme**: one set, recoloured to each theme's own text colour (a red
   Persona gets red embossed icons), the shading kept.
3. Where: **the bottom command bar only**.

**How an icon is read** (the words R1 to R4 use; each is measured on a frame of the bar a script takes):
- An icon's **box** is the area its picture fills on its button, as the card lays it out. Its **glyph** is the pixels
  of the box whose colour differs from its circle's own (read on the same row just outside the box) by more than 8
  levels of 255 in any channel, less that region's outermost 1 px ring, so the circle's colour blended at the edge is
  not counted.
- **Lightness**, **saturation** and **hue** are HSL's (lightness and saturation 0 to 100, hue 0 to 360 degrees); a
  difference of lightness is in points of that scale. An icon's **mid-tone** is the mean colour of its glyph's pixels.
- An icon's **light ratio** is the mean lightness of its glyph's top third over that of its bottom third (thirds of
  the glyph's own height). "Within 10 % of" a value is between 0.9 and 1.1 times it.
- The **reference frame** is a frame of the bar as it is today, with no Persona worn, kept before anything of this
  kit is built (R4); the **framework's glyphs** are back, forward and new card as that frame shows them.
- The theme's **text colour** is the colour a worn Persona gives the bar's text (its toolbar text colour where it
  names one, else its text colour: cavekit-persona-formats.md R3).
- The **four test Personas** have these text colours: near white and near black (both of saturation under 10), a
  saturated red and a saturated blue (both of saturation 80 or more).

**Out of scope:** the address bar's refresh, stop, padlock and saved-login key; the video screen-lock button; icons in
menus, in dialogs and in the library's views; Enyo and Mochi, each with its own look (cavekit-ui-shell.md,
cavekit-mochi-ui.md); which buttons the bar has and their order; the circles behind the glyphs, which already wear the
theme (cavekit-mojo-ui.md R6).

Reference: cavekit-mojo-ui.md R6 (the bar, its buttons and circles), cavekit-persona-formats.md R3 (the colours a
theme gives the bar), cavekit-personas-ui.md R2 (wearing and taking off a Persona), cavekit-chrome-look.md R1 (each
shell's own look), cavekit-finger-testing.md (instruments only).

## Requirements

### R1: One look for the seven
**Description:** Every icon on the bar is in the webOS embossed grey of the framework's back, forward and new card
glyphs: the same box and optical size, the same grey gradient and bevel, the same light direction and padding, as if
the seven were one set. Back, forward and new card keep the framework's own glyphs; home, the library's bookmark,
share and find are redrawn to match them. Measured with no Persona worn (R2 holds it under one).
**Acceptance Criteria:**
- [ ] Back, forward and new card are the framework's own glyphs: each one's glyph matches the same glyph in the
  reference frame, every pixel within 8 levels of 255 a channel
- [ ] Each of the seven icons' boxes is the size of the framework back icon's box, to the pixel
- [ ] Each glyph's width and its height lie within 2 px of the span of the framework's three glyphs: no less than the
  smallest of them less 2 px, no more than the largest plus 2 px
- [ ] Each glyph's centre, measured from its own box's corner, lies within 2 px of the framework back glyph's
- [ ] Each icon's mid-tone is grey: its saturation under 10
- [ ] Each glyph's top third and its bottom third each have a mean lightness within 6 points of the framework back
  glyph's same third (the same grey gradient)
- [ ] Each icon's light ratio is within 10 % of the framework back icon's (the light running top to bottom the same
  way)
- [ ] Each glyph's bevel highlight is on the same side as the framework back glyph's: of its four sides, the one whose
  outermost glyph pixels are lightest on average is the same side as the back glyph's
- [ ] A picture of the seven side by side, with no Persona worn, is kept with the round's record
**Dependencies:** cavekit-mojo-ui.md R6

### R2: Tinted to the theme
**Description:** With no Persona worn the icons are R1's embossed grey; with one worn, all seven take the theme's text
colour, their light and shade kept, and no icon is ever in a second look. Each criterion holds under each of the four
test Personas.
**Acceptance Criteria:**
- [ ] Where the text colour has a hue (saturation 10 or more), each icon's mid-tone hue is within 8 degrees of it
- [ ] Where the text colour has no hue (saturation under 10), each icon's mid-tone has none either (saturation under
  10)
- [ ] Where the text colour has no hue, the icons are light for a light text colour and dark for a dark one: each
  mid-tone's lightness above 50 when the text colour's is, at most 50 when it is not
- [ ] The seven are one tint: their mid-tone hues lie within 4 degrees of one another (a text colour with a hue)
- [ ] The seven are one shade: each glyph's top third and bottom third have a mean lightness within 6 points of the
  back glyph's same third under the same Persona
- [ ] The shading is kept: each icon's light ratio is within 10 % of its own with no Persona worn
- [ ] No icon is in a second look: each glyph has the shape it has with no Persona worn (the same pixels are glyph,
  within 1 px at its outline), under a dark text colour as under a light one
- [ ] Taking the Persona off (Default look) gives back R1's grey: each glyph within 8 levels of 255 a channel of its
  frame with no Persona worn, taken before the round's first Persona
- [ ] The tint holds through the card's own changes: after a page load, and in a new card opened while the Persona is
  worn, the seven still meet this requirement's measures (back, forward and share read while enabled)
- [ ] A picture of the bar under each of the four test Personas is kept with the round's record
**Dependencies:** R1, cavekit-persona-formats.md R3, cavekit-personas-ui.md R2

### R3: Every state alike
**Description:** Pressed, disabled and a change of theme alter the seven the same way, and together.
**Acceptance Criteria:**
- [ ] Disabled: back, forward and share, each disabled, keep the same fraction of their enabled glyph's mean lightness
  (disabled over enabled), the three fractions within 10 % of one another, with no Persona worn and under each test
  Persona
- [ ] Pressed: each of the seven, held under a finger, keeps the same fraction of its glyph's mean lightness (pressed
  over not pressed), the seven fractions within 10 % of one another, with no Persona worn and under each test Persona
- [ ] A theme change reaches every icon: 2 s after a Persona is worn, after a change from one Persona to another and
  after the Persona is taken off, all seven meet R2's measures for the new theme (or R1's for none) and no icon keeps
  the previous theme's colour
- [ ] The seven change together: on the changes from no Persona to the red test Persona and from the red to the blue,
  no frame of the bar sampled from the change to 2 s after it (the frame stream, cavekit-finger-testing.md R2) shows
  some icons in the new tint while others are still in the previous one (an icon is in a tint when its mid-tone hue is
  within 8 degrees of that tint's hue, and in R1's grey when its saturation is under 10)
**Dependencies:** R1, R2

### R4: Proven on the device
**Description:** Every criterion of R1 to R3 is an instrument's reading, taken in Mojo on the bench, and the round
leaves the device's look as it found it.
**Acceptance Criteria:**
- [ ] The reference frame (the bar as it is today, no Persona worn) is taken and kept before anything of this kit is
  built
- [ ] The four test Personas exist as the round's own fixtures, with the text colours the scope names
- [ ] A script of the emulated finger (cavekit-finger-testing.md) reads the bar's seven icons with no Persona worn and
  with each test Persona worn, in Mojo on webOS CE 3.1.0, and applies R1 to R3's measures; each criterion of R1 to R3
  cites that script
- [ ] The round keeps the pictures R1 and R2 name
- [ ] The round ends with the Persona the device wore before it worn again (or none), and removes the test Personas it
  installed and nothing else
- [ ] The BrowserAdapter↔BrowserServer IPC contract is byte-identical (cavekit-ipc-contract.md)
**Dependencies:** R1 to R3, cavekit-finger-testing.md, cavekit-ipc-contract.md

## Cross-references
- cavekit-mojo-ui.md R6 (the bar's buttons, the circles that wear the theme's accent; its criteria on the app's own
  two-frame icons and on the glyph set chosen for the text colour are what this kit changes)
- cavekit-persona-formats.md R3 (the colours a theme gives the bar; its light or dark glyph set for Mojo's second bar
  is what R2 replaces with one tinted set)
- cavekit-personas-ui.md R2 (wearing a Persona, Default look)
- cavekit-chrome-look.md R1 (each shell's own look, on Jihad's own pages)
- cavekit-ui-shell.md, cavekit-mochi-ui.md (Enyo's and Mochi's own looks, out of scope here)
- cavekit-finger-testing.md R1, R2, R5 (instruments only, the frame stream, the device left as found)
- cavekit-ipc-contract.md (the frozen contract)

## Changelog
- 2026-12-07: written at the owner's word ("new kit: make all the mojo toolbar icons in the exact same style and color
  so that when themes change them no buttons look out of place"), with three answers asked the same day (webOS
  embossed grey for every icon; tinted to the theme's text colour, the shading kept; the bottom command bar only).
  Nothing built yet.
