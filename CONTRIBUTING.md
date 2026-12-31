# Contributing to BloodClock

BloodClock targets Blood `0.0.28` (pre-alpha). Keep changes small, idiomatic, effect-minimal, and verified against the full finish gate before opening a pull request.

## Prerequisites

- **Blood toolchain:** `0.0.28` (`blood --version`).
- **C compiler:** Clang 16+ (or Clang 19+ for `pkg/ui` on Linux). If your distribution ships Clang `23.1.0` through `23.1.6`, set `BLOOD_CC` to Clang 22 (for example `/usr/lib/llvm22/bin/clang`) to avoid Blood's known `-O2/-O3` loop-vectorization miscompile warning.
- **Native Linux UI dependencies:** `pkg-config`, SDL3 headers and shared library (tested with `3.4.22`), Vulkan driver, `wgpu-native` v29 in `/usr/local`, Wayland or X11, XKB, FreeType, HarfBuzz, Fontconfig, and system `tzdata`.
- **Optional font:** `Liberation Serif` for display titles and city names (falls back automatically to `ui.FACE_SEMIBOLD`).

## Blood Conventions

Follow `blood guide style` and `blood guide naming` alongside the rules below:

- **Explicit visibility:** mark every top-level item `pub` or `priv`.
- **No trailing semicolons;** use `//` and `///` comments only (Blood rejects `/* */`).
- **Zero-RC ownership:** borrow by default (`view T`, `[T]`, `get_view`), move into sinks (`move x`), and avoid cloning inside frame loops.
- **Narrow effects:** keep pure simulation and geometry functions free of `needs { ... }`. Wire `WindowHost`, `SystemFs`, `Clock.Live`, `SystemEnv`, and `DropAudio` only in `main()`.
- **No `unsafe` in `.blood` files.** Keep any C glue minimal, isolated in `audio.c`, and free of borrowed Blood slices that outlive the call.
- **No unsolicited widening of `package.blood`:** justify any new `caps`, `deps`, `allow_ffi`, `allow_callbacks`, or `ffi.symbols` entry in the PR description.
- **Warm frame budget:** never regress `warm_frames` (`@budget(max_heap_allocs: 0)`).

## Finish Gate

Run all checks with the locked manifest before submitting changes:

```sh
export PATH="$HOME/.blood/bin:$PATH"
# Optional when system Clang is 23.1.0..=23.1.6:
export BLOOD_CC=/usr/lib/llvm22/bin/clang

clang -std=c17 -Wall -Wextra -Werror -fsyntax-only audio.c
blood --frozen check
blood --frozen lint
blood --frozen lint --dead --entry bloodclock.main
blood --frozen test
blood --frozen build bloodclock.main -o target/bloodclock
```

Inspect `blood lint --fix --dry-run` before running `blood lint --fix`.

## Updating Screenshots

If a change affects rendering, layout, colors, hands, fire, or modal chrome, regenerate the headless Vulkan screenshots from the deterministic sample instant (`2026-12-31T09:08:37.660Z`) and visually inspect every modified PNG:

```sh
mkdir -p docs/screenshots
./target/bloodclock --headless-render docs/screenshots/digital-obsidian.png --frames 4 --sample
./target/bloodclock --headless-render docs/screenshots/digital-ruby.png --frames 4 --sample --red
./target/bloodclock --headless-render docs/screenshots/analog-flames.png --frames 4 --sample --analog
./target/bloodclock --headless-render docs/screenshots/analog-no-flames.png --frames 4 --sample --analog --no-flames
./target/bloodclock --headless-render docs/screenshots/analog-branches.png --frames 4 --sample --analog --branches
./target/bloodclock --headless-render docs/screenshots/ritual-menu.png --frames 4 --sample --menu
```

## Pull Request Checklist

- [ ] `clang -std=c17 -Wall -Wextra -Werror -fsyntax-only audio.c` passes with zero warnings.
- [ ] `blood --frozen check`, `blood --frozen lint`, and `blood --frozen lint --dead --entry bloodclock.main` pass with zero findings.
- [ ] `blood --frozen test` passes all tests with zero skipped or refused.
- [ ] `target/bloodclock` builds cleanly.
- [ ] New CLI flags, controls, or visual changes include tests and updated English documentation.
- [ ] `docs/screenshots/*.png` are refreshed when visuals change; `target/` and local session files remain untracked.
