# BloodClock Architecture

BloodClock is a native GPU desktop world clock written in Blood (`0.0.28`) with a single 52-line C17/SDL3 audio bridge (`audio.c`). It renders two animated faces over original Gothic engravings using `pkg/ui` (`wgpu-native` v29 / Vulkan, FreeType text atlas) while keeping state transitions, time calculations, procedural physics, and UI layout deterministic and testable without a GPU or audio device.

## Module & Effect Graph

```mermaid
flowchart TB
    subgraph Pure["Pure & Host-Agnostic Blood Modules"]
        clock["clock.blood\n(Lang, Reading, world, reading)"]
        blood["blood.blood\n(Track, hand_track, digit_track, liquid, bead)"]
        fire["fire.blood\n(flame_grid, flame, fire_index)"]
        dial["dial.blood\n(digital, analog, interference, embers)"]
        ornament["ornament.blood\n(frame, panel_frame, menu_icon, speaker, drips)"]
        sound["sound.blood\n(advance, DropAudio service)"]
    end

    subgraph App["Application Root & Platform Shell"]
        main["main.blood\n(State, Msg, on, draw, apply_flags, main)"]
        audio["audio.c\n(C17 / SDL3 audio stream)"]
    end

    subgraph Pkgs["Pinned Blood Packages (v0.0.28 / c3b7430)"]
        ui["pkg/ui (wgpu-native Vulkan + FreeType)"]
        time["pkg/time (zoneinfo DST rules)"]
        image["pkg/image (PNG decode via libpng)"]
    end

    main --> clock
    main --> blood
    main --> fire
    main --> dial
    main --> ornament
    main --> sound
    main --> ui
    main --> image
    clock --> time
    dial --> blood
    sound --> audio
```

Only `main.blood` wires live host layers (`ui.WindowHost`, `std.sys.SystemFs`, `std.sys.Clock.Live`, `std.sys.SystemEnv`, `DropAudio`). Model logic, procedural synthesis, geometry builders, and canvas renderers stay free of ambient I/O.

## Capabilities & Effect Boundary

`package.blood` requests least-privilege capabilities and explicit FFI symbols:

| Entry | Declared Value | Scope |
| --- | --- | --- |
| Package caps | `[.Clock, .Env, .Fs]` | Wall time, CLI args, asset and `zoneinfo` reads. No network capability. |
| `ui` dep | `source: .Blood`, `allow_ffi: true`, `allow_callbacks: ["blood_ui_live_relayout_cb"]` | Native windowing, Vulkan rendering, and live resize callback. |
| `time` dep | `source: .Blood`, `caps: [.Fs]` | Reads `/usr/share/zoneinfo` entries once at startup. |
| `image` dep | `source: .Blood` | Pure PNG decoding of `assets/skull.png` and `assets/signal.png` (`max_pixels: 2_000_000`). |
| App FFI | `bloodclock_audio_open`, `bloodclock_audio_play`, `bloodclock_audio_close` | Compiled from `audio.c` and linked against `SDL3` on Linux. |

In tests, `provide` replaces host layers cleanly:

- `std.sys.MemFs` proves `world()` degrades gracefully to a single working `UTC` entry when `zoneinfo` is absent.
- `ui.FakeShell`, `ui.OutlineText`, and `ui.Tape` drive full resize, key, pointer, menu, and rollover sequences headlessly without opening Vulkan or SDL3.

## Frame Loop & Zero-Allocation Invariants

The default window opens at `540 × 680 pt` (minimum `300 × 340 pt`). Layouts switch to compact geometry when `width < 454.0 || height < 450.0` and hide bottom city shortcuts below `530 pt` height or `300 pt` width.

- **Timer cadence:** `on(.Tick)` schedules `cmds.after(std.time.millis(20), Msg.Tick)`. `window.run_with` receives a `16 ms` frame pacing interval and samples wall time (`std.sys.Clock.wall()`) on every tick.
- **Zero warm allocations:** `warm_frames` in `ui_tests.blood` is annotated with `@budget(max_heap_allocs: 0)` and executes 12 consecutive ticks across a minute rollover for both faces after warmup.
- **Canvas primitive budget:** Every canvas draw path (`analog`, `digital`, `interference`, `embers`, `liquid`, `frame`, `panel_frame`, `menu_icon`, `speaker`, `drips`) asserts `ctx.dropped() == 0` under peak interference, during splash, and across both hand styles.
- **Headless Vulkan telemetry (`540 × 680 @ 2x`, `1080 × 1360` RGBA):**

| View | Quads | Text Runs | Strokes | Images | GPU Submit |
| --- | ---: | ---: | ---: | ---: | ---: |
| `digital-obsidian.png` | 3 | 17 | 465 | 1 | `2242 us` |
| `digital-ruby.png` | 3 | 17 | 465 | 1 | `2238 us` |
| `analog-flames.png` | 3 | 19 | 466 | 2 | `2274 us` |
| `analog-no-flames.png` | 3 | 19 | 410 | 1 | `2254 us` |
| `analog-branches.png` | 3 | 19 | 459 | 2 | `2264 us` |
| `ritual-menu.png` | 21 | 36 | 560 | 1 | `2362 us` |

## Procedural Subsystems

### 1. Fireplace Convection Field (`fire.blood`)

At startup (only when `skull.png` loads), Blood generates a seamless procedural flame animation on the CPU and uploads it as straight-alpha RGBA8 textures:

- **Grid:** `FIRE_COLS = 64` by `FIRE_ROWS = 8`, seeded deterministically via `std.rand.seeded(713)`.
- **Interpolation:** quintic fade `u^3 * (u * (u * 6 - 15) + 10)` to eliminate grid seams across looping edges.
- **Advection & warping:** slow asymmetric draft sway driven by `phase_rad`, two-pass Kelvin-Helmholtz domain warp (`w1`, `w2`), vertically stretched ridged tongues and wisps, and low-frequency breathing modulation (`0.90..1.00`).
- **Color ramp:** straight-alpha sRGB blackbody gradient from smoky crimson through scarlet and amber into narrow gold-ivory cores on the hottest shear ridges.
- **Dimensions & loop:** `FIRE_FRAMES = 100` frames at `192 × 192` RGBA8 (`14,745,600` bytes total, ~`14.06 MiB`), looping over `FIRE_LOOP_NS = 5_000_000_000` (`20 fps`, exactly `12` cycles per minute).
- **Border & occlusion invariants:** the outermost 1-pixel border stays strictly transparent (`alpha == 0`) to prevent texture-edge clamping artifacts; the inner skull region (`skull_r < 0.64`) stays clear so bone detail, jaw, and eye sockets remain legible.

Rising embers (`dial.blood:embers`) share the exact `5.0 s` cycle (`28` curved trails). When skull flames are disabled (`--no-flames`, `B`, or the `Ritual` menu), neither flame textures nor rising embers are emitted, while subtle crimson eye-socket glints keep pulsing on impact.

### 2. Gravity Blood Physics (`blood.blood`)

One primary drop animates across each wall second in local dial coordinates (`400 × 400` Roman, `440 × 290` digital) before scaling to the viewport:

- **Track selection:**
  - `hand_track` alternates every second between the hour dagger (`HOUR_LENGTH = 84.0`) and minute sword (`MINUTE_LENGTH = 117.0`). Raised blades shed inward toward the hub; lowered blades shed outward toward the tip, guaranteeing downhill flow (`start.y <= lip.y`).
  - `digit_track` cycles over slots `[1, 2, 0, 2, 3, 1, 2, 1]` at `DIGIT_X = [54.0, 150.0, 290.0, 386.0]`, `DIGIT_Y = 86.0`. Digits `1`, `4`, and `7` shed down their lit right vertical segment; remaining digits shed across their bottom bar. If slot `3` ends on `1`, `4`, or `7` (beyond the grin), it reroutes to slot `1`.
- **1-second phase timeline (`IMPACT_NS = 820_000_000`):**
  - `0.00..0.29`: liquid slides from `start` to `lip` (`smoothstep`).
  - `0.23..0.51`: neck stretches and pinches off while leaving a receding stain trail.
  - `0.34..0.82`: detached bulb accelerates quadratically (`t * t`) toward `track.floor`, accompanied by a trailing satellite droplet after `0.55`.
  - `0.82..1.00`: impact splash expands along the surface tangent (`track.tangent`) with 7 ballistic droplets.
- **Invariant:** `clock_tests.blood` sweeps every minute of a 24-hour day (at seconds `0, 1, 58, 59`) to verify downhill flow and vertical drop clearance above the floor curve.

### 3. Digital CRT Interference & Gothic Vector Chrome (`dial.blood`, `ornament.blood`)

- **Seven-segment matrix:** lit segments carry dual soft glow passes and beveled facets; unlit segments render at low alpha (`0.055`/`0.045`) to balance leading `1` hours.
- **Signal interference:** quiet on seconds where `sec % 5 == 0 || sec % 5 == 3`. On active fault seconds, one digit (`(sec * 7 + min) % 4`) dims in sync with its hanging wet runnels, shifts a clipped `106 × 12` horizontal band laterally, and draws broken tracking streaks. `--steady` / `F` disables all interference without altering the time display.
- **Gothic hands:** default stylized ritual dagger (hour: twin notched ricasso spurs, bat-wing quillons, blood fuller, ruby guard gem) and swept flared sword (minute) paired with a cruciform 4-spike hub. Optional gnarled blackthorn branches (`--branches` / `H`) swap in forward-angled thorns and a thorn-clasp hub.
- **Vector ornaments:** mirrored corner thorns, faceted lozenge gems, hanging rail drops, divider line, speaker icon, demonic Gothic eye menu icon (with vertical slit pupil when closed, red cross-dagger when open), and beveled modal panel frame.

### 4. Localization & Zoneinfo (`clock.blood`)

18 named IANA zones plus a guaranteed `UTC` fallback (19 total with full system `tzdata`). Bottom quick-select tiles match by stable IANA identifier (`America/New_York`, `Europe/London`, `Asia/Tokyo`, `Australia/Sydney`), so switching between English (default) and Italian (`--it` / `L`) updates city names, weekdays, months, and accessibility labels instantaneously without losing selection.

`assets/signal.png` has its black outer surround converted to smooth alpha at upload time so the fanged grin blends cleanly into either obsidian (`#000000`) or ruby (`#560516`).

## Audio Synchronization & SDL3 FFI Bridge (`sound.blood`, `audio.c`)

- **Impact-edge gating (`sound.blood:advance`):** audio fires only when `now.ns` moves strictly forward across `IMPACT_NS` (`820 ms`) with `elapsed <= 250 ms`. Redraws, face switches, city changes, unmuting, and resumes after sleep/suspend never replay or burst missed cues.
- **Bounded asset read:** `main.blood:asset` resolves relative to `/proc/self/exe`'s parent's parent (`../assets/`), falling back to `./assets/`. `drop.wav` is capped at `192,000` bytes; artwork PNGs are capped at `6,291,456` bytes.
- **Memory safety across FFI:** `bloodclock_audio_open` copies bytes via `SDL_IOFromConstMem` + `SDL_LoadWAV_IO` into SDL-owned memory. `audio.c` never retains a borrowed Blood slice pointer after returning.
- **Per-drop variation:** `bloodclock_audio_play` advances a lightweight `xorshift32` PRNG (`seed = 0x6d2b79f5u`) to modulate `SDL_SetAudioStreamFrequencyRatio` (`0.86..1.06`) and `SDL_SetAudioStreamGain` (`0.76..1.00`). At the slowest ratio (`0.86`), the `780 ms` crypt-reverb WAV finishes in `~907 ms`, clear of the next 1-second impact.
- **SDL3 resampler drain fix:** after calling `SDL_SetAudioStreamFrequencyRatio` and `SDL_PutAudioStreamData`, SDL3's resampler otherwise keeps 14 trailing bytes buffered indefinitely (`SDL_GetAudioStreamQueued(stream) == 14`), starving the `queued == 0` guard on every subsequent drop. Calling `SDL_FlushAudioStream(stream)` flushes the resampler tail cleanly to `0` after each cue (verified with an SDL disk-driver probe capturing 4 distinct attacks spaced `1000 ms` apart).
- **Lifecycle:** muting (`M`) destroys the stream and calls `SDL_QuitSubSystem(SDL_INIT_AUDIO)`; missing files or audio hardware start the app muted without crashing.

## Verification Pyramid (`23/23` Tests)

| Suite | Count | What Is Verified |
| --- | ---: | --- |
| `clock_tests.blood` | 10 | Midnight rollover in IT/EN, Rome DST spring-forward (`01:59 → 03:00`), localization, `UTC` fallback under `std.sys.MemFs`, wraparound navigation, state preservation across faces, Ritual menu toggles & Escape priority, drop fall kinematics, full-day downhill hand/digit clearance, steady mode suppression, and `apply_flags` CLI defaults/overrides. |
| `sound_tests.blood` | 3 | Single-fire impact gating across redraws/unmutes/backlogs, slow tick minute rollovers (`6` cues in `6 s`), and `drop.wav` header, mono PCM16 format, playback budget, and >200 ms crypt-reverb tail. |
| `ui_tests.blood` | 10 | Zero dropped canvas primitives across both faces/hand styles/splash, `FakeShell` + `Tape` resize/city/face replay, `ui.audit_frame_panes` across all 4 face/backdrop/flame variants with menu open and closed, zero-alloc `warm_frames` rollover, `ui.lint_layout` across 7 viewports (`300 × 340` to `980 × 600`) in IT/EN, full pointer/keyboard menu coverage, engraving decode limits, peak interference drawing budgets, 100-frame fire opacity/border/skull clearance invariants, and compact/standard ornament bounds. |

Note: `blood --frozen test` runs natively because `sound`/`ui` tests read system `zoneinfo` and `assets/` or exceed the VM step budget inside `flame()`.
