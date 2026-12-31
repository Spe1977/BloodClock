# BloodClock Roadmap

Development roadmap for **BloodClock**, a native Gothic world clock written in Blood (`0.0.28`).

> **Note:** Blood is pre-alpha (`0.0.x`) with no backward-compatibility guarantee before 1.0. Re-check `pkg/ui`, `ui.android`, `ui.web`, and `ui.ios` APIs whenever upgrading the toolchain.

## Current Baseline (`v0.1` — Linux Desktop)

- **Toolchain:** Blood `0.0.28` (`#de7e0ab5`, store `#b6a0044a`), Clang `22.1.8`, SDL3 `3.4.22`, `wgpu-native` v29 (Vulkan).
- **Quality gate:** `blood --frozen check`, `lint` (`0` findings), `lint --dead` (`0` dead), `23/23` tests passing, zero warm heap allocations (`@budget(max_heap_allocs: 0)`), and `clang -std=c17 -Wall -Wextra -Werror` clean on `audio.c`.
- **Responsive baseline:** Verified with `ui.lint_layout` across 7 viewports from `300 × 340 pt` up to `980 × 600 pt` in both English and Italian, with the modal menu open and closed.

---

## Phase 1 — Linux Desktop Application `[Completed]`

- [x] Dual animated faces:
  - **Digital:** centered 24-hour red 7-segment display over `signal.png`, subtle unlit ghost LED matrix, synchronized CRT glitch runnels, scanlines, and optional ruby backdrop.
  - **Roman:** custom Gothic Roman numerals over `skull.png`, stylized Gothic ritual dagger/sword hands with cruciform hub (default), optional blackthorn branch hands, 100-frame `5.0 s` fireplace-paced flame loop (`192 × 192`), matching rising embers, and eye-socket impact pulses.
- [x] Shared blood-red Gothic thorn frame, dripping city/time labels, aligned city navigation arrows, and demonic Gothic eye menu icon.
- [x] Modal `Ritual` / `Rituale` settings menu (`overlay: true, blocks_input: true`) with wax-red `ON`/`OFF` badge pills:
  - Language (**English** default / **Italian**, `L`, `--it`)
  - Hands (**Swords** default / **Branches**, `H`, `--branches`)
  - Drop sound (`M`, `--mute`), CRT flicker (`F`, `--steady`), Skull flames (`B`), Dripping text (`G`), Ruby backdrop (`R`, `--red`)
- [x] Offline world clock (18 named IANA zones + `UTC` fallback) using system `zoneinfo` and stable IANA shortcut matching (`America/New_York`, `Europe/London`, `Asia/Tokyo`, `Australia/Sydney`).
- [x] Synchronized `820 ms` drop impact and `780 ms` stone-crypt reverb blood-drop WAV (`assets/drop.wav`) with organic per-drop pitch (`0.86..1.06`) and gain (`0.76..1.00`) variation in `audio.c` (`SDL_FlushAudioStream` drain fix verified across 4 consecutive drops).
- [x] Accessibility marks (`describe_dialog`, `describe_heading`, `describe_locale`, `describe_radio`, `describe_switch`, `describe_click_label`), CLI flags (`--analog`, `--red`, `--steady`, `--no-flames`, `--no-drips`, `--branches`, `--it`, `--mute`, `--menu`), headless Vulkan PNG previews (`digital-obsidian.png`, `digital-ruby.png`, `analog-flames.png`, `analog-no-flames.png`, `analog-branches.png`, `ritual-menu.png`), and updated English documentation (`README.md`, `docs/ARCHITECTURE.md`, `CONTRIBUTING.md`, `AUTHORS.md`, `assets/ART.md`).

---

## Phase 2 — GitHub Repository & Release Readiness `[In Progress]`

- [x] **2.1 Add a standalone `.gitignore` inside `BloodClock/`** (ignoring `target/`, `.blood/`, `AGENT_HANDOFF.md`, local agent directories, and editor noise).
- [x] **2.2 Add a `LICENSE` file and attribution** (MIT `LICENSE`, `AUTHORS.md`, and asset attribution in `assets/ART.md`).
- [ ] **2.3 Refresh motion and audio showcase files** (optional release `preview.mp4`, `preview.gif`, and `drop.mp3`) to match the Gothic ritual swords, demonic eye icon, `5.0 s` fireplace flames, and crypt-reverb audio.
- [x] **2.4 Push the initial clean repository history** to `https://github.com/Spe1977/BloodClock` with 6 headless Vulkan screenshots and complete English documentation.
- [ ] **2.5 (Optional) Add CI workflow** running `blood check`, `blood lint`, `blood test`, and `clang -std=c17 -Wall -Wextra -Werror -fsyntax-only audio.c` on Linux.

---

## Phase 3 — Mobile & Tablet Compatibility (Smartphones & Tablets) `[Primary Next Development Phase]`

Goal: make BloodClock fully usable and visually sharp on **smartphones and tablets** while keeping the core clock, dials, animations, and menu written in Blood.

### 3.1 Shared Core Isolation & Touch/Tablet Ergonomics
- [ ] Separate pure-Blood application modules (`clock.blood`, `dial.blood`, `blood.blood`, `ornament.blood`, `fire.blood`, `sound.blood`, `draw`/`on`) from Linux desktop host glue (`ui.Window.open`, `/proc/self/exe` asset lookup, `/usr/share/zoneinfo`, and `audio.c` SDL3).
- [ ] Define small platform adapter boundaries for:
  - Asset loading (Linux filesystem vs Android `AAssetManager` vs iOS bundle vs Web `fetch`/embedded bytes).
  - Audio playback with per-drop pitch/gain variation (SDL3 vs AAudio/Oboe/`SoundPool` vs `AVAudioEngine` vs Web Audio API).
  - Timezone lookup (system `zoneinfo` vs platform timezone APIs / JS `Intl` / bundled rules).
- [ ] Support **safe-area insets** (notches, rounded corners, status bar, gesture bar) so the Gothic thorn frame and header/footer controls never clip under system chrome.
- [ ] Tune **portrait and landscape layouts** for both **smartphones** (`~360–430 × 780–930 pt`) and **tablets** (`~768–1024+ pt`, e.g., side-by-side or larger scaled dial with balanced negative space).
- [ ] Ensure comfortable touch hit targets (`>= 44 pt` on interactive controls) and smooth touch gestures (optional swipe left/right to change city, tap dial or menu cleanly).
- [ ] Add optional **keep-screen-awake** toggle for bedside / desk clock use.

### 3.2 Native Android (`ui.android` + Vulkan 1.1 + `BloodView` / `NativeActivity`)
Blood `0.0.28` already ships a native Android Vulkan 1.1 renderer (`pkg/ui/android`) supporting quads, triangles, images, strokes, icons, and Android text (`android.graphics`, API 28+, compile SDK 34+).
- [ ] Set up Android SDK/NDK build tooling targeting `aarch64-linux-android` `cdylib` (`NativeActivity` zero-Java or minimal `BloodView` Activity wrapper via Gradle).
- [ ] Port the runtime loop to `ui.android.Surface<Msg>`, wiring predictive Back (`REQ_BACK`) to close the `Ritual` modal before exiting.
- [ ] Trim procedural fire texture memory below `image_store.h`'s **16 MiB total RGBA8 cap** (for example `64–72` frames at `144 × 144` ≈ `5–6 MiB`, leaving headroom for `skull.png` and `signal.png`).
- [ ] Implement Android audio playback via **AAudio/Oboe** or **`SoundPool`** (preserving per-drop pitch and gain variation and proper audio focus / lifecycle pause-resume).
- [ ] Replace `/proc/self/exe` loading with Android `AAssetManager` and bind Android timezone lookups.
- [ ] Test layout, touch controls, audio timing, thermal/battery behavior, and rotation on both an Android smartphone and a tablet.

### 3.3 Cross-Platform Web App / PWA (`ui.web` + `wasm32-unknown-unknown`)
Covers **both Android and iOS** from a single build, installable to the home screen without an app store or macOS build machine.
- [ ] Compile the shared BloodClock core with `pkg/ui/web` (`Surface`) to `wasm32-unknown-unknown`.
- [ ] Extend `pkg/ui/web/js/render.js` (WebGL or Canvas 2D layer) to render the already-exported **`frame.tris`** and **`frame.images`** planes used by BloodClock's digits, swords, thorns, skull, grin, and flames.
- [ ] Implement a thin browser host bridge for **Web Audio API** (unlocked on first user tap, preserving pitch/gain variation), asset loading (`fetch` + offline cache), and timezone offsets via `Intl.DateTimeFormat`.
- [ ] Add PWA manifest, Gothic app icons, viewport-fit/safe-area CSS, wake lock (`navigator.wakeLock`), and offline Service Worker.
- [ ] Verify rendering fidelity, frame pacing, audio unlocking, and touch layout on mobile Chrome (Android), Safari (iOS), and tablet browsers.

### 3.4 Native iOS / iPadOS (`ui.ios` + `BloodViewController.m`)
- [ ] Build `--emit staticlib --target ios-arm64` from a macOS host with Xcode and iOS SDK (`BLOOD_IOS_SDK`).
- [ ] Wire `ui.ios` (`BloodViewController.m`, Metal), `AVAudioEngine` (per-drop pitch/gain variation), and iOS bundle asset loading.
- [ ] Validate safe areas, Dynamic Island, iPad multitasking/split-screen sizes, and audio interruption handling.

---

## Phase 4 — Future Enhancements `[Backlog]`

- [ ] Persist user preferences across sessions (language, face, hand style, effects, mute, selected city).
- [ ] Customizable city list and editable bottom shortcut slots.
- [ ] Dimmed bedside / OLED burn-in-safe night mode (subtle clock drift + lowered crimson brightness).
- [ ] Optional haptic feedback tick on mobile drop impact (independent toggle in `Ritual`).
- [ ] Keep desktop and mobile sound packs modular so alternate ambient drop textures can be selected in the future.
