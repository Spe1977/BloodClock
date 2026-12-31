# BloodClock assets

The two original engravings were created with the built-in ImageGen tool. The following sections preserve the original prompts. The app draws all animated elements in Blood.

## skull.png

Square art asset, full bleed coal BLACK background. Create an original, exceptionally detailed Gothic memento mori engraving, an absolutely frontal adult human skull with a lower jaw, symmetrical overall, hollow bottomless black eye sockets and a pinpoint of crimson light deep in each eye socket, realistic delicate cracks, a few missing teeth. The skull is centered exactly at the middle of the square and fills 70% of the height. Anatomy clearly legible even as a small thumbnail. Fine tarnished bone, muted ivory and smoky warm grey highlights carved out of black shadow, onyx shadows, a strong blood-red rim light. A symmetrical circular wreath of very intricate dark red blackthorn brambles and stray red ink spatters curls around the skull following the curve of a circle, like a thorn crown, with delicate razor sharp engraved gothic filigree. Rich grungy crosshatched antique anatomical metal etching aesthetic, like a macabre deluxe letterpress print for a vampire grimoire. Brooding and imposing. Dramatic and iconic. No writing or typography. No clock, NO pointers, no numbers, no symbols, no people, no body, no border. The thorns, ornaments and all marks must fade COMPLETELY to pure pitch black within a centered circle 94% the width of the square; leave the corners and all four edges totally black.

## signal.png

Original wide 3:2 landscape horror game graphic. On an utterly pitch-black background, at the BOTTOM of the image, one extremely sinister disembodied supernatural grinning mouth, the barely visible ivory edges of small very sharp irregular teeth glinting in deep dark red light. An impossibly wide crescent smile, long pointed canines, sinister upturned corners, slight opening between upper and lower teeth, seething black void within. Beautiful meticulously cross-hatched ink and scratchboard engraving, fine gritty distress texture, deep bloody crimson and desaturated bone highlights against black. Thin crimson CRT tracking streaks, analog video interference scratches, tiny red spatters and ink threads fray out horizontally and dissolve in the shadows. Sinister found footage aesthetic, elegant and beautifully rendered. EXACT LAYOUT: very wide, low grin, centered horizontally at 50 percent X, 74 percent Y, spans 68% of image width but only 23% image height. Upper 60 percent of canvas is empty velvet black, save a few VERY faint dark red video static specks and horizontal broken hairline streaks, reserved as negative space. All marks and details MUST fade fully into pure solid black before reaching outer 8% of canvas on all four sides. ONLY the disembodied smile. No head, no face, no eyes, no tongue, no nose, no lips, no chin, no people. No type, numerals, letters, clock, border, vignette frame or watermarks.

## Procedural effects

The illustrations remain unchanged. The Roman dial sizes the skull to 55% of the dial width. A separate 62% layer carries the fire between the skull and the hands. A seeded `64 × 8` grid with quintic interpolation, slow asymmetric hearth draft sway, two-pass Kelvin-Helmholtz domain warping, vertically stretched ridged tongues, and gentle low-frequency puffing produces 100 straight-alpha RGBA frames at 192 × 192 pixels. Soft box fading keeps the outermost pixel border transparent while avoiding a clipped circular dome above the crown. The seamless fireplace-paced loop lasts 5.0 seconds (`20 fps`, 12 exact cycles per minute), moving from smoky crimson through scarlet and amber into narrow gold-ivory cores. The jaw, eye sockets and Roman numeral ring stay visible. Rising curved embers share the same 5.0-second cycle, and pulsing eye-socket glints stay active when flames are toggled off (`B`, the ritual menu, or `--no-flames`).

The Roman hands default to stylized Gothic ritual weapons (broad notched dagger for hours, swept flared sword for minutes) with bat-wing quillons, blood-fuller grooves, bone-ivory edges, ruby guard gems, and a cruciform Gothic center hub; gnarled blackthorn branch hands remain selectable from the ritual menu (`H` or `--branches`).

The mirrored corner thorns, red bevels, hanging drops, central ornaments, divider, speaker, demonic Gothic eye menu icon, and modal panel border use native canvas primitives. Each red city or time label has its own measured area for two small droplets (switchable via `G`, the ritual menu, or `--no-drips`). Their three-second cycle is staggered by city and line. Only the large drop has a sound cue.

## drop.wav

OpenAI Sound generated the original liquid Foley effect (0.9 s mono). The earlier trimmed 480 ms dry copy was then processed into a haunting **780 ms mono 48 kHz PCM16 crypt drop** (`74,924` bytes, peak `-8.6 dBFS`, decaying cleanly through 780 ms):

- Pitch-shifted the first 150 ms attack down to `0.76×` and softened harsh highs with a ~3.6 kHz 1-pole low-pass filter for a heavier, more viscous blood drop.
- Blended a subtle dark wet-stone sub-resonance (`96 Hz` + `143 Hz`, exponential decay).
- Passed the result through prime-spaced early reflections (`29..311 ms`) and 4 parallel low-pass-damped feedback comb filters (`47, 67, 89, 113 ms`) with smooth 2 ms / 180 ms edge fades.
- At runtime, `audio.c` applies slight per-drop pitch (`0.86..1.06`) and gain (`0.76..1.00`) variation through SDL3's `SDL_SetAudioStreamFrequencyRatio` and `SDL_SetAudioStreamGain` so repeated impacts never sound mechanical. At the lowest ratio (`0.86`), the clip completes in ~907 ms, clear of the next 1-second cue.

## Attribution & Licensing

- **Artwork (`assets/skull.png`, `assets/signal.png`):** original engravings generated specifically for BloodClock via ImageGen during the OpenAI Codex authoring shifts, directed by Leonardo Sperduti (`@Spe1977`).
- **Audio (`assets/drop.wav`):** derived from an original liquid Foley clip generated via OpenAI Sound and processed into the 780 ms stone-crypt reverb drop during the Antigravity authoring shift.
- **Procedural graphics:** generated at runtime in Blood (`fire.blood`, `dial.blood`, `blood.blood`, `ornament.blood`).
- **License & credits:** distributed with the repository under the [MIT License](../LICENSE). See [`AUTHORS.md`](../AUTHORS.md) for contributor roles.
