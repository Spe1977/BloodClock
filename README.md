<div align="center">

# BloodClock 0.1

**A native Gothic world clock for Linux, written in [Blood](https://github.com/anomalyco/blood).**

[**Blood 98.37%** · C 1.63% by source size](#source--documentation-map)

[Contributors](#authors) · [Leonardo Sperduti](https://github.com/Spe1977) · [Google Gemini](https://github.com/gemini-code-assist) · [OpenAI Codex](https://github.com/codex)

<p>
  <img src="https://img.shields.io/badge/Blood%20compiler-0.0.28-b50c24?style=flat-square" alt="Blood compiler 0.0.28">
  <img src="https://img.shields.io/badge/Renderer-Vulkan%20%2F%20wgpu-790010?style=flat-square" alt="Vulkan / wgpu">
  <img src="https://img.shields.io/badge/Audio-SDL3-4c141f?style=flat-square" alt="SDL3">
  <img src="https://img.shields.io/badge/Platform-Linux-28080f?style=flat-square" alt="Linux">
  <img src="https://img.shields.io/badge/License-MIT-1d1316?style=flat-square" alt="MIT License">
</p>

[Screenshots](#screenshots) · [Highlights](#highlights) · [Run & Controls](#run--controls) · [Build & Verify](#build--verify) · [Architecture](docs/ARCHITECTURE.md) · [Roadmap](roadmap.md) · [Authors](#authors)

</div>

**[Version 0.1](https://github.com/Spe1977/BloodClock/releases/tag/v0.1)** is the first Linux desktop release. The [roadmap](roadmap.md) outlines smartphone and tablet support for future releases, alongside performance improvements and bug fixes.

> [!NOTE]
> BloodClock targets **Blood `0.0.28`** (pre-alpha, no backward-compatibility guarantee before 1.0). Native UI rendering uses `pkg/ui` with `wgpu-native` v29 (Vulkan) and SDL3 (`3.4+`) for synchronized stone-crypt audio.

BloodClock renders two animated clock faces inside a blood-red Gothic thorn frame with a bilingual English/Italian interface (English by default). One primary drop slides, stretches, breaks free, and impacts at `820 ms` into every wall second with a soft crypt-reverb Foley echo and per-drop pitch/gain variation. Smaller silent droplets hang from the selected city and bottom world-time shortcuts.

## Screenshots

Captured directly from `./target/bloodclock --headless-render` on the native Vulkan backend (`1080 × 1360` RGBA, `540 × 680 @ 2x`, deterministic sample instant `2026-12-31T09:08:37.660Z`).

### Digital Face — Obsidian vs. Ruby Backdrop

| Obsidian (default) | Ruby backdrop (`--red` / `R`) |
| :---: | :---: |
| ![Digital face on obsidian black background](docs/screenshots/digital-obsidian.png) | ![Digital face on deep ruby background](docs/screenshots/digital-ruby.png) |
| Pitch-black `#000000` background, unlit ghost 7-segment matrix, CRT interference band, fanged grin engraving, and falling blood drop. | Deep ruby `#560516` backdrop with the grin smoothly alpha-blended at upload time. |

### Roman Face — Flaming Skull vs. Unlit Engraving

| With skull flames (default, `--analog`) | Without skull flames (`--analog --no-flames` / `B`) |
| :---: | :---: |
| ![Roman face with flaming skull and Gothic sword hands](docs/screenshots/analog-flames.png) | ![Roman face with unlit engraved skull and Gothic sword hands](docs/screenshots/analog-no-flames.png) |
| 100-frame `5.0 s` quintic Kelvin-Helmholtz fireplace flame loop and 28 matching rising embers around the engraved skull and blackthorn wreath. | Flames and rising embers disabled while preserving the skull engraving, blackthorn wreath, Gothic sword hands, and pulsing eye-socket glints. |

### Ritual Modal & Alternate Branch Hands

| Gothic `Ritual` modal (`--menu` / `O`) | Blackthorn branch hands (`--analog --branches` / `H`) |
| :---: | :---: |
| ![Gothic Ritual settings modal overlay in English](docs/screenshots/ritual-menu.png) | ![Roman face with gnarled blackthorn branch hands](docs/screenshots/analog-branches.png) |
| Centered modal overlay (`overlay: true, blocks_input: true`) with live language, hand style, audio, and effect toggles. | Gnarled blackthorn branch hands and thorn-clasp hub over the flaming skull. |

## Highlights

- **Dual GPU-rendered faces:** centered 24-hour red 7-segment digital clock with CRT interference and ghost LED balance; Roman face with hand-built crooked numerals, stylized Gothic ritual dagger/sword hands (or blackthorn branches), and impact-pulsing eye sockets.
- **Zero warm heap allocations:** frame updates across minute rollovers are guarded by `@budget(max_heap_allocs: 0)` in `ui_tests.blood` (`warm_frames`). Every canvas layer asserts `dropped() == 0`.
- **Procedural 5-second Vulkan fire:** CPU-synthesized `64 × 8` quintic domain-warped convection grid producing 100 straight-alpha `192 × 192` RGBA8 frames (`20 fps`, exactly 12 cycles per minute) with a transparent 1-pixel border and clear skull interior.
- **Downhill gravity blood physics:** alternating sword/dagger tracks and lit 7-segment tracks validated across all 1,440 minutes of a day so blood always flows downhill and clears the floor curve.
- **Offline world clock (IT/EN):** loads 18 named IANA zones from system `zoneinfo` (with guaranteed `UTC` fallback and DST rules). Bottom quick-select tiles match stable IANA IDs across instant language switches.
- **Synchronized stone-crypt audio:** `780 ms` mono 48 kHz PCM16 Foley WAV (`assets/drop.wav`) driven by a 52-line C17/SDL3 bridge (`audio.c`) with `xorshift32` pitch (`0.86..1.06`) and gain (`0.76..1.00`) variation and `SDL_FlushAudioStream` drain handling.
- **Accessible & responsive:** verified with `ui.lint_layout` across 7 viewports (`300 × 340 pt` to `980 × 600 pt`) in both English and Italian, modal open and closed, with accessibility role/label marks on controls.

## Run & Controls

Launch the compiled binary from the repository root. Flags may be combined in any order.

```sh
./target/bloodclock
./target/bloodclock --red --steady
./target/bloodclock --analog
./target/bloodclock --analog --no-flames
./target/bloodclock --analog --branches --it
./target/bloodclock --analog --mute --no-drips
./target/bloodclock --menu
```

### CLI Flags

| Flag | Default | Effect |
| --- | --- | --- |
| `--analog` | off (Digital) | Start on the Roman face. |
| `--red` | off (Obsidian) | Start with the `#560516` ruby backdrop on the Digital face. |
| `--steady` | off (flicker on) | Disable CRT interference on the Digital face. |
| `--no-flames` | off (flames on) | Hide the procedural fire loop and rising embers on the Roman face. |
| `--no-drips` | off (drips on) | Hide small droplets below city and bottom time labels. |
| `--branches` | off (Swords) | Start with gnarled blackthorn branch hands instead of Gothic swords. |
| `--it` | off (English) | Start with the Italian interface (`Digitale` / `Romano` / `Rituale`). |
| `--mute` | off (sound on) | Keep the SDL3 audio device closed until unmuted. |
| `--menu` | off (closed) | Open directly on the `Ritual` modal dialog. |

### Interactive Controls

| Control | Keyboard | Action |
| --- | --- | --- |
| City arrows (`‹` / `›`) | `Left` / `Right` | Cycle through available cities and `UTC` |
| City shortcuts | `Tab`, then `Enter` | Select New York, London, Tokyo, or Sydney |
| `Digital` / `Roman` | `D` / `A` | Switch clock faces |
| Speaker icon | `M` | Mute or enable the crypt drop sound |
| Demonic eye icon | `O` | Open or close the `Ritual` settings modal |
| Language (`Ritual`) | `L` | Switch between English and Italian |
| Hands (`Ritual`) | `H` | Switch between Gothic swords and blackthorn branches |
| CRT flicker (`Ritual`) | `F` | Toggle digital CRT interference |
| Skull flames (`Ritual`) | `B` | Toggle skull flames and rising embers |
| Dripping text (`Ritual`) | `G` | Toggle small droplets below labels |
| Ruby backdrop (`Ritual`) | `R` | Toggle black or ruby digital backdrop |
| — | `Home` | Return to the first city (normally Rome) |
| — | `Esc` | Close the modal if open, otherwise quit |

Bottom city shortcuts hide automatically below `530 pt` window height (or `300 pt` width). Preferences apply to the current session.

### Asset Resolution & Graceful Degradation

Keep `assets/` and `target/` under the same parent directory. BloodClock resolves `skull.png`, `signal.png`, and `drop.wav` relative to `/proc/self/exe` (`../assets/`), falling back to `./assets/`. Missing artwork is skipped cleanly. If `drop.wav` or an audio output device is unavailable, BloodClock starts muted; press `M` to retry after restoring it.

## Build & Verify

### Linux Requirements

- Blood **`0.0.28`** (`~/.blood/bin/blood`)
- **Clang 16+** (Clang 19+ recommended for `pkg/ui`). On hosts with Clang `23.1.0..=23.1.6`, set `BLOOD_CC=/usr/lib/llvm22/bin/clang` to avoid the known `-O2/-O3` loop-vectorization miscompile warning.
- **SDL3** headers and library (`pkg-config --modversion sdl3`; tested with `3.4.22`)
- **Vulkan** driver, **`wgpu-native` v29** installed in `/usr/local`, Wayland or X11, XKB, FreeType, HarfBuzz, Fontconfig
- System **`tzdata`** (`/usr/share/zoneinfo`)
- Optional font: **`Liberation Serif`** for display titles and city names (falls back to `ui.FACE_SEMIBOLD`)

### Commands

```sh
export PATH="$HOME/.blood/bin:$PATH"
# Required only if system Clang is 23.1.0..=23.1.6:
export BLOOD_CC=/usr/lib/llvm22/bin/clang

pkg-config --modversion sdl3
mkdir -p target

clang -std=c17 -Wall -Wextra -Werror -fsyntax-only audio.c
blood --frozen check
blood --frozen lint
blood --frozen lint --dead --entry bloodclock.main
blood --frozen test
blood --frozen build bloodclock.main -o target/bloodclock
```

If the local Blood package cache is empty, run `blood pkg fetch` once before the `--frozen` commands.

The **23 tests** (`clock_tests.blood`, `sound_tests.blood`, `ui_tests.blood`) cover timezone DST transitions, bilingual formatting, `UTC` fallback, CLI flags, drop kinematics over a full day, single-cue audio gating, WAV tail validation, `FakeShell`/`Tape` replay, frame audits across all 4 core visual states, zero-allocation warm frames, 7-viewport layout lint, modal interactions, fire loop invariants, and ornament budgets. Integration tests require system `tzdata` and need no audio device.

### Regenerate Screenshots

```sh
mkdir -p docs/screenshots
./target/bloodclock --headless-render docs/screenshots/digital-obsidian.png --frames 4 --sample
./target/bloodclock --headless-render docs/screenshots/digital-ruby.png --frames 4 --sample --red
./target/bloodclock --headless-render docs/screenshots/analog-flames.png --frames 4 --sample --analog
./target/bloodclock --headless-render docs/screenshots/analog-no-flames.png --frames 4 --sample --analog --no-flames
./target/bloodclock --headless-render docs/screenshots/analog-branches.png --frames 4 --sample --analog --branches
./target/bloodclock --headless-render docs/screenshots/ritual-menu.png --frames 4 --sample --menu
```

Headless rendering runs on the native Vulkan backend without opening the audio device (`--frames` and `--sample` are deterministic preview switches).

## Capabilities & FFI Boundary

`package.blood` pins Blood `0.0.28` with minimal capabilities and explicit native symbols:

| Entry | Value | Purpose |
| --- | --- | --- |
| `caps` | `[.Clock, .Env, .Fs]` | Wall clock, CLI flags, asset & `zoneinfo` reads (offline, no network) |
| `ui` | `source: .Blood`, `allow_ffi: true`, `allow_callbacks: ["blood_ui_live_relayout_cb"]` | Native window, GPU rendering, live resize |
| `time` | `source: .Blood`, `caps: [.Fs]` | System `zoneinfo` timezone database |
| `image` | `source: .Blood` | Pure PNG decoder for bundled engravings |
| `ffi.symbols` | `bloodclock_audio_open`, `bloodclock_audio_play`, `bloodclock_audio_close` | 52-line C17/SDL3 bridge (`audio.c`, linked with `-lSDL3`) |

## Source & Documentation Map

In [BloodClock 0.1](VERSION), the 11 `.blood` files total 100,306 bytes, including tests and the package manifest. The only C file is the [SDL3 audio bridge](audio.c) at 1,658 bytes. These percentages count tracked source bytes.

GitHub's automatic chart only counts [languages recognized by Linguist](https://github.com/github-linguist/linguist/blob/main/docs/overrides.md#detectable). Follow [Linguist #8427](https://github.com/github-linguist/linguist/pull/8427) for progress on Blood support.

| File | Description |
| --- | --- |
| [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) | System diagram, effect boundary, procedural math, SDL3 drain fix, and test matrix |
| [`assets/ART.md`](assets/ART.md) | Original engraving prompts, procedural effect notes, and WAV synthesis pipeline |
| [`roadmap.md`](roadmap.md) | Desktop baseline, GitHub publication status, and mobile/tablet roadmap (`ui.android`, `ui.web`, `ui.ios`) |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | Build prerequisites, Blood coding conventions, finish gate, and PR checklist |
| [`AUTHORS.md`](AUTHORS.md) | Detailed authorship and role breakdown |
| `main.blood` | App state, `apply_flags`, layout, `Ritual` modal, i18n, asset loading, and native timer |
| `clock.blood` | 18 bilingual IANA zones + `UTC` fallback and localized civil formatting |
| `dial.blood` | Digital 7-segment display, CRT glitch band, Roman numerals, Gothic swords/branches, embers |
| `blood.blood` | Downhill hand/digit tracks, glossy droplet geometry, neck pinch, fall, and splash |
| `fire.blood` | Seeded `64 × 8` quintic fireplace convection field and 100-frame RGBA8 texture generator |
| `ornament.blood` | Gothic thorn frame, modal bevel border, demonic eye icon, speaker, divider, label drips |
| `sound.blood` / `audio.c` | Impact-edge cue gating and SDL3 playback stream with pitch/gain variation |
| `clock_tests.blood`, `sound_tests.blood`, `ui_tests.blood` | 23 deterministic, audio, layout, budget, and canvas tests |

## Authors

| Author | Role |
| --- | --- |
| **Leonardo Sperduti** ([`@Spe1977`](https://github.com/Spe1977)) | Creator, project lead, art direction, requirements, and maintainer |
| **Google Gemini** via [Antigravity](https://antigravity.google/) ([`@gemini-code-assist`](https://github.com/gemini-code-assist)) | Co-author — ritual sword hands, 100-frame fireplace fire, demonic eye icon, `Ritual` modal & IT/EN i18n, crypt-reverb audio & SDL3 flush fix, CLI flags, docs, and GitHub release |
| **OpenAI Codex** ([`@codex`](https://github.com/codex)) | Co-author — initial dual-face world clock, Gothic thorn frame, dripping physics, engraved artwork integration, initial fire/SDL3 audio, `package.lock`, and UI test harness |

See [`AUTHORS.md`](AUTHORS.md) for the full attribution breakdown.

## License

BloodClock is released under the [MIT License](LICENSE).
