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
A worn Persona whose icon colour (else its text colour) is dark swaps in a dark copy set that is itself mixed: some
icons shaded, some solid black, and a different new card glyph.

**The owner's answers, 2026-12-07 (the first three asked when the kit was written, the fourth after its review):**
1. The look every icon shares: **webOS embossed grey**, the stock Mojo look of the framework's back, forward and new
   card glyphs (a soft grey gradient with a bevel), redrawn for every icon.
2. What a worn Persona does: **tinted to the theme**: one set, recoloured to the theme's own colour (a red Persona gets
   red embossed icons), the shading kept.
3. Where: **the bottom command bar only**.
4. Which colour tints them: **"Icon colour, else text"**: the theme's icon colour (the Persona's `icons` slot) where it
   names one, else its text colour. This keeps today's rule of cavekit-persona-formats.md R3, whose glyphs "follow
   `icons` when given", else the text colour; only the light or dark set that rule chose between becomes one tinted set.

**How an icon is read** (the words R1 to R4 use; each is measured on a frame of the bar a script takes):
- An icon's **box** is the area its picture fills on its button, as the card lays it out: one frame of the framework's
  icon canvas, the 32x64 two-frame picture of cavekit-mojo-ui.md R6, which this kit keeps for the icons it redraws.
- Its **glyph** is found on a frame with no Persona worn: the pixels of the box whose colour differs from its circle's
  own by more than 8 levels of 255 in any channel, less that region's outermost 1 px ring, so the circle's colour
  blended at the edge is not counted. The circle's own colour is read on the same row, 2 px to the left of the box,
  where the circle is flat (a Persona's accent). The framework's own circle is not flat: its rim and its gloss cross
  the box's top and bottom seven rows, where a sample 2 px left of the box lands on the rim (254 of 255 over a white
  page against 122 at the box's middle) and whole rows would count as glyph. There the circle's own colour is the
  empty circle modelled at each pixel: the device's framework picture of the circle (palm-menu-button.png) over the
  page's colour read in the gap between two buttons, placed by matching it to the frame outside the box.
  Under a Persona every measure reads those same pixel positions, not a glyph found afresh against that Persona's
  circle (R2's shape criterion alone applies the rule afresh, to the picture's opaque and clear pixels only).
- An icon's **picture** with no Persona worn is the device's framework file for back, forward and new card, and the
  package's own for the four redrawn; a pixel is **opaque** there at an alpha over 128 of 255 and **clear** at 0.
- **Lightness**, **saturation** and **hue** are HSL's (lightness and saturation 0 to 100, hue 0 to 360 degrees); a
  difference of lightness is in points of that scale; a difference of hue is the shorter way around the circle, so 0
  and 360 are the same hue. A colour's **channel spread** is the largest of its R, G and B less the smallest, in levels
  of 255; a colour **has a hue** when its spread is 12 or more and **has none** when it is under 12 (saturation is not
  used for this: near white or near black it jumps on a few levels).
- An icon's **mid-tone** is the mean colour of its glyph's pixels. Its **light ratio** is the mean lightness of its
  glyph's top third over that of its bottom third (thirds of the glyph's own height). "Within 10 % of" a value is
  between 0.9 and 1.1 times it. A **dark tint** is a tint colour of lightness under 20 (Black's): there lightness is
  compared by differences in points, not ratios, which near black swing on a level or two.
- A side's **outermost glyph pixels** are each glyph row's leftmost glyph pixel (the left side), each row's rightmost
  (the right side), each glyph column's topmost (the top) and each column's bottommost (the bottom).
- The **reference frame** is a frame of the bar as it is today, with no Persona worn, kept before anything of this
  kit is built (R4); the **framework's glyphs** are back, forward and new card as that frame shows them.
- The theme's **tint colour** is its icon colour where it names one, else its **text colour**: its toolbar text colour
  where it names one, else its text colour (cavekit-persona-formats.md R3). Its **accent** is the colour its circles
  wear (cavekit-mojo-ui.md R6).
- An icon is **in R1's grey** when its mid-tone has no hue and a lightness within 6 points of its own with no Persona
  worn. It is **in a tint** T (a tint colour with a hue) when its mid-tone has a hue, a saturation of 25 or more, a hue
  within 8 degrees of T's and a lightness on T's side of 50 (above 50 when T's is, at most 50 when it is not). A
  mid-tone cannot both have a hue and have none, and the test tints' hues lie 60 or more degrees apart, so an icon is in
  at most one of these at a time.
- A tint **stands out** from its circle when the icons' mid-tone, tinted, would lie 25 or more points of lightness from
  the circle's colour: the theme's toolbar colour where it names one, else its accent, else the framework's own circle
  (its mean in the box over a dark page, lightness 14). The icons' mid-tone tinted is the tint's lightness where the
  tint is dark, else the tint's lightness kept from 50 (60 or more for a lighter tint, 42 or less for a darker one, as
  far as white allows).
- A pressed or disabled icon **shows** its state when the framework back icon's mean glyph lightness changes by 5 % or
  more of itself (under a dark tint, by 3 points or more).
- The **four test Personas** each name a text colour and an accent; White a toolbar text colour too, Blue-icons an
  icon colour too. Each accent lies 30 or more points of lightness from its Persona's tint colour; White's toolbar text
  colour lies 120 degrees of hue from its text colour and Blue-icons' icon colour 177 degrees from its text colour, so
  icons that took the text colour show it, and White's pale tint has a hue, so a bar left grey under it shows that too.
  A fifth, **Ink**, names a dark text colour and no accent, toolbar or icon colour: its circles stay the framework's
  dark ones, and its tint does not stand out from them.

| Test Persona | Text colour | Toolbar text colour | Icon colour | Accent (the circles) | Tint colour |
|--------------|-------------|---------------------|-------------|----------------------|-------------|
| White | #A000A0 (purple, hue 300, lightness 31) | #F0F0C8 (pale yellow, hue 60, lightness 86) | none | #1E4620 (dark green, lightness 20) | its toolbar text colour |
| Black | #141414 (no hue, lightness 8) | none | none | #F0E68C (khaki, lightness 75) | its text colour |
| Red | #C01010 (hue 0, saturation 85, lightness 41) | none | none | #A0E0E0 (pale cyan, lightness 75) | its text colour |
| Blue-icons | #F0D020 (yellow, hue 51, lightness 53) | none | #6080FF (hue 228, saturation 100, lightness 69) | #503000 (dark brown, lightness 16) | its icon colour |
| Ink | #3A1010 (dark red, hue 0, lightness 15) | none | none | none (the framework's circles, lightness 14) | its text colour, which does not stand out: none worn |

**Out of scope:** the address bar's refresh, stop, padlock and saved-login key; the video screen-lock button; icons in
menus, in dialogs and in the library's views; Enyo and Mochi, each with its own look (cavekit-ui-shell.md,
cavekit-mochi-ui.md); which buttons the bar has and their order; the circles behind the glyphs, which already wear the
theme (cavekit-mojo-ui.md R6).

Reference: cavekit-mojo-ui.md R6 (the bar, its buttons and circles), cavekit-persona-formats.md R3 (the colours a
theme gives the bar), cavekit-personas-ui.md R2 (wearing and taking off a Persona), cavekit-chrome-look.md R1 (each
shell's own look; Palm's framework files are not copied), cavekit-finger-testing.md (instruments only).

## Requirements

### R1: One look for the seven
**Description:** Every icon on the bar is in the webOS embossed grey of the framework's back, forward and new card
glyphs: the same box and optical size, the same grey gradient and bevel, the same light direction and padding, as if
the seven were one set. Back, forward and new card keep the framework's own glyphs, as the device has them; home, the
library's bookmark, share and find are redrawn to match them, on the framework's icon canvas. Measured with no Persona
worn (R2 holds it under one), over a dark page (about:personas): the framework's circle lets the page through at 5 to
25 %, and over a white page its own new card misses the back icon's thirds and light ratio (its bottom third by 6.0
points, its ratio 0.891 of back's), so there the redrawn four are held to the framework's own spread instead.
**Acceptance Criteria:**
- [ ] Back, forward and new card are the framework's own glyphs: each one's glyph matches the same glyph in the
  reference frame, every pixel within 8 levels of 255 a channel
- [ ] The package ships no picture of the framework's back, forward or new card, grey or tinted: no image in the
  installed package has the shape of the device's own framework picture of one of them (its pixels of alpha over half
  the same, within 1 px at the outline)
- [ ] Each of the seven icons' boxes is the size of the framework back icon's box, to the pixel
- [ ] Each glyph's width and its height lie within 2 px of the span of the framework's three glyphs: no less than the
  smallest of them less 2 px, no more than the largest plus 2 px
- [ ] Each glyph's centre, measured from its own box's corner, lies within 2 px of the framework back glyph's
- [ ] Each icon's mid-tone has no hue: its channel spread under 12
- [ ] Each glyph's top third and its bottom third each have a mean lightness within 6 points of the framework back
  glyph's same third (the same grey gradient)
- [ ] Each icon's light ratio is within 10 % of the framework back icon's (the light running top to bottom the same
  way)
- [ ] Over a white page (no Persona), each redrawn glyph's top and bottom thirds lie no farther from the back glyph's
  than the farthest of the framework's three does, and its light ratio no farther from back's than theirs, read on the
  same frame (and never held closer than the two criteria above)
- [ ] Each glyph's bevel highlight is on the same side as the framework back glyph's: of its four sides, the one whose
  outermost glyph pixels are lightest on average is the same side as the back glyph's
- [ ] A picture of the seven side by side, with no Persona worn, is kept with the round's record
**Dependencies:** cavekit-mojo-ui.md R6, cavekit-chrome-look.md R1

### R2: Tinted to the theme
**Description:** With no Persona worn the icons are R1's embossed grey; with one worn, all seven take the theme's tint
colour (its icon colour, else its text colour), their light and shade kept, and no icon is ever in a second look. Each
criterion holds under each of the four test Personas unless it names fewer, read on the glyph positions found with no
Persona worn.
**Acceptance Criteria:**
- [ ] Where the tint colour has a hue (Red, Blue-icons), each icon's mid-tone has a hue and a saturation of 25 or more
- [ ] Where the tint colour has a hue, each icon's mid-tone hue is within 8 degrees of the tint colour's
- [ ] Where the tint colour has no hue (Black), each icon's mid-tone has none either
- [ ] Each icon's mid-tone lightness is on the tint colour's side of 50: above 50 when the tint colour's is (White,
  Blue-icons), at most 50 when it is not (Black, Red)
- [ ] The icon colour comes before the text colour: under Blue-icons, each icon's mid-tone hue is more than 90 degrees
  from its text colour's
- [ ] The toolbar text colour comes before the text colour: under White, each icon's mid-tone hue is within 8 degrees
  of its toolbar text colour's and more than 90 degrees from its text colour's
- [ ] A tint that does not stand out from its circle is not worn: under Ink, each glyph is within 8 levels of 255 a
  channel of its frame with no Persona worn (the seven stay in R1's grey, never near-black on near-black circles)
- [ ] The seven are one tint: where the tint colour has a hue, their mid-tone hues lie within 4 degrees of one another
- [ ] The seven are one shade: each glyph's top third and bottom third have a mean lightness within 6 points of the
  back glyph's same third under the same Persona
- [ ] The shading is kept: each icon's light ratio is within 10 % of its own with no Persona worn; under a dark tint
  (Black), instead, its glyph's top third and bottom third differ in mean lightness by at least 4 points, the same way
  round as with no Persona worn
- [ ] No icon is in a second look: by the Scope's 8-level rule against that Persona's circle, every pixel opaque in
  the icon's picture is glyph and every pixel clear there is not, but for 1 px at the outline (the pixels between, a
  soft shadow or the edge's blend, are not judged)
- [ ] Taking the Persona off (Default look) gives back R1's grey: each glyph within 8 levels of 255 a channel of its
  frame with no Persona worn, taken before the round's first Persona
- [ ] The tint holds through the card's own changes: after a page load, and in a new card opened while the Persona is
  worn, the seven still meet this requirement's measures (back, forward and share read while enabled)
- [ ] A picture of the bar under each of the four test Personas is kept with the round's record
**Dependencies:** R1, cavekit-persona-formats.md R3, cavekit-personas-ui.md R2

### R3: Every state alike
**Description:** Pressed, disabled and a change of theme alter the seven the same way, and together. The changes of
theme read are three: from no Persona to Red, from Red to Blue-icons, and from Blue-icons to none.
**Acceptance Criteria:**
- [ ] Disabled: back, forward and share, each disabled, keep the same fraction of their enabled glyph's mean lightness
  (disabled over enabled), the three fractions within 10 % of one another (under a dark tint, the three changes in
  mean lightness, disabled less enabled, within 3 points of one another), and the disabled state shows, with no
  Persona worn and under each of the four test Personas
- [ ] Pressed: each of the seven, held under a finger, keeps the same fraction of its glyph's mean lightness (pressed
  over not pressed), the seven fractions within 10 % of one another (under a dark tint, the seven changes in mean
  lightness, pressed less not pressed, within 3 points of one another), and the pressed state shows, with no Persona
  worn and under each of the four test Personas
- [ ] A theme change reaches every icon: 2 s after each of the three changes, all seven meet R2's measures for the new
  theme (R1's for none) and none is in the previous theme's state (in R1's grey, or in the previous Persona's tint)
- [ ] The seven change together: on each of the three changes, no frame of the bar sampled from the change to 2 s after
  it (the frame stream, cavekit-finger-testing.md R2) shows one icon in the new theme's state and another still in the
  previous one (the states are the Scope's, in R1's grey and in a tint, which exclude one another)
**Dependencies:** R1, R2

### R4: Proven on the device
**Description:** Every criterion of R1 to R3 is an instrument's reading, taken in Mojo on the bench, and the round
leaves the device's look as it found it.
**Acceptance Criteria:**
- [ ] The reference frame (the bar as it is today, no Persona worn) is taken and kept before anything of this kit is
  built
- [ ] The five test Personas exist as the round's own fixtures, with the colours the Scope's table names
- [ ] A script of the emulated finger (cavekit-finger-testing.md) reads the bar's seven icons with no Persona worn and
  with each test Persona worn, in Mojo on webOS CE 3.1.0, and applies R1 to R3's measures; each criterion of R1 to R3
  cites that script
- [ ] The round keeps the pictures R1 and R2 name
- [ ] The round ends with the Persona the device wore before it worn again (or none), and removes the test Personas it
  installed and nothing else
- [ ] The BrowserAdapter↔BrowserServer IPC contract is byte-identical (cavekit-ipc-contract.md)
**Dependencies:** R1 to R3, cavekit-finger-testing.md, cavekit-ipc-contract.md

## Cross-references
- cavekit-mojo-ui.md R6 (the bar, its circles; its notes: this kit supersedes two criteria, the 32x64 canvas kept)
- cavekit-persona-formats.md R3 (the bar's colours; its note: R2's one tinted set, the `icons`-else-text rule kept)
- cavekit-personas-ui.md R2 (wearing a Persona, Default look)
- cavekit-chrome-look.md R1 (Palm's framework files are not copied, so R1 ships no copy of the framework's three)
- cavekit-ui-shell.md, cavekit-mochi-ui.md (Enyo's and Mochi's own looks, out of scope here)
- cavekit-finger-testing.md R1, R2, R5 (instruments only, the frame stream, the device left as found)
- cavekit-ipc-contract.md (the frozen contract)

## Changelog
- 2026-12-07 (the adversarial review of Tier 103's build, REVISE, eleven findings): the framework's empty circle
  modelled at each pixel where it is not flat (F11); R1 read over a dark page, and over a white page the redrawn four
  held to the framework's own spread (F4); R3's pressed and disabled must show (back's reading changing 5 % or 3
  points), so a frame that changed nothing cannot pass (F1); a tint that does not stand out from its circle (25 points
  of lightness) is not worn, with a fifth test Persona, Ink (F2); White's toolbar text colour given a pale hue, so a
  bar left grey under it fails (F10); the test tints' hues 60 or more degrees apart. 35 criteria, none met.
- 2026-12-07 (second review): under a dark tint (lightness under 20, Black's) the shading kept (thirds 4 points apart,
  the same way round) and R3's disabled and pressed alike (changes within 3 points) are read in points, not ratios;
  R2's shape check judges only the picture's opaque and clear pixels, so a soft shadow against a light circle is not
  counted; White names a toolbar text colour over a hued text colour, with a criterion that the icons take it. 33
  criteria, none met.
- 2026-12-07 (later): revised after the kit's review, with the owner's fourth answer ("Icon colour, else text",
  cavekit-persona-formats.md R3's rule kept): a tinted icon's saturation and side of 50 checked, hues compared around
  the circle, hueless by channel spread; the test Personas' accents named, Blue-icons' icon colour added; measures
  under a Persona read the no-Persona glyph; the circle's sample and a side's outermost pixels defined; R1 keeps the
  framework's icon canvas and ships no copy of its three; R3's states exclusive. Neighbours' supersede notes added. 32
  criteria, none met.
- 2026-12-07: written at the owner's word ("new kit: make all the mojo toolbar icons in the exact same style and color
  so that when themes change them no buttons look out of place"), with three answers asked the same day (webOS
  embossed grey for every icon; tinted to the theme's text colour, the shading kept; the bottom command bar only).
  Nothing built yet.
