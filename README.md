# q2-atari2600

**Storage update:** On-device ROMs now live in `.emuhub/ROMs/atari2600` and persistent data in `.emuhub/atari2600/`, even when launched standalone. Run the updated EmuHub first to migrate the earlier root-level ROMs and data folders; retain backups and resolve conflicting files manually. No additional stable release is implied by this source change.

An Atari 2600 (VCS) emulator for the Shanling Q2 running Q2-Pod, built on the
**StellaDS** core — the Stella 2.8.4-era core tuned for handhelds weaker than
the Q2. It appears as **Atari 2600** in **Library → Games**.

> Status: beta. Playable in the Q2 Pod 1.9.0 emulator; not yet verified on
> a real Q2. See "Known gaps".

## What it is

- **Core:** StellaDS 8.4a (Stella 2.8.4-era 6507/TIA/RIOT emulation, 40
  bankswitch schemes, joysticks, paddles, driving controller, save states).
  The DS frontend is discarded; the Q2 frontend below drives the core.
- **Frontend:** a small native Q2 program modeled on
  [q2-boy](https://github.com/lampsonlnguyen/q2-boy)'s platform layer —
  375×320 framebuffer output, ALSA audio, wheel/buttons/touch input, and a
  Cover Flow ROM picker based on q2-n64. One game at a time.
- **Package:** a card app — a hidden `.atari2600` folder on the SD card root,
  launched from Library → Games. Nothing is flashed; Q2-Pod is untouched.

## Install on the Q2

1. Install it from **Library → App Store → Games** once it is listed, or
   download `q2-atari2600.zip` from the latest
   [release](https://github.com/lampsonlnguyen/q2-atari2600/releases/latest) (or
   the `q2-atari2600` artifact from a successful
   [build workflow run](https://github.com/lampsonlnguyen/q2-atari2600/actions/workflows/build.yml)).
   Extract it and copy the packaged `.atari2600` directory to the root of the SD
   card. Enable hidden files if your file manager hides the directory.
2. Copy your ROMs (`.a26` / `.bin`) into `.emuhub/ROMs/atari2600` on the SD card.
3. Open **Library → Games → Atari 2600**, browse the covers with the wheel,
   press Centre to launch.

The archive includes no commercial ROMs.

On the Q2, the game library is shared at `/mnt/mmc/.emuhub/ROMs/atari2600`. Covers and thumbnail cache remain under `/mnt/mmc/.emuhub/atari2600`, outside the executable installation. On first launch, the emulator copies missing ROMs and artwork from legacy standalone and EmuHub directories without replacing existing files. Originals remain as backups. Host ROM overrides remain supported; legacy EmuHub ROM overrides are migration sources on the device. Use the updated EmuHub to migrate earlier root-level data before launching this build.

## Choosing a game

Cover Flow uses the same perspective, reflections and thumbnail cache as
[q2-n64](https://github.com/lampsonlnguyen/q2-n64). Turn the wheel
(clockwise moves right), press Previous/Next, or swipe horizontally.
Press Centre or tap the middle cover to play; tap a side cover to select
it. Tap **List** in the top right to switch views, and **Covers** to
return. The last selection and view are retained while the app is open.
Play still moves to the next game, as in the previous Atari picker.

Cover Flow shows each game as a 2600 cartridge with its cover art as the label (or its name,
when it has no art). Choosing one plays Pocket Boy's cartridge insert
([q2-boy](https://github.com/lampsonlnguyen/q2-boy)) over a rendered four-switch console: the
cartridge turns all the way round, drops into the slot, and the power switch lights while the
game loads. Any press skips it. The backdrop follows the Q2 Pod theme. The scene is
`art/slot-a26.q2s` (installed beside the app), built by `tools/make-slot-scene.py` from the
render; a `slot-a26.q2s` in `/mnt/mmc/.emuhub/atari2600/` replaces it.

The picker uses Pocket Boy's frame (after Carbon-66's Q2-PSXEmu): a grey title bar with the
count, the **List**/**Covers** toggle and stripes in the console's orange and woodgrain, a dark
body, a hint bar, and Exo 2 type (`fonts/`, SIL Open Font License 1.1).

Put matching artwork beside each ROM, for example:

```text
ROMs/
  atari2600/
    Pitfall.a26
    Pitfall.jpg
    Adventure.bin
    Adventure.jpg
```

Artwork can also be stored in `.emuhub/atari2600/Covers`. The picker prefers JPG
or JPEG (up to 2048 pixels per side), then PNG (up to 1024 pixels per
side); source images are limited to 8 MB. Thumbnails are cached under
`.emuhub/atari2600/.cover-cache`. Missing, invalid or unsupported artwork falls
back to a cartridge illustration. JPEG decoding prefers the Q2 firmware's libjpeg 7 and falls back to a
bundled JPEG-only stb_image decoder if necessary. PNG uses firmware
libpng 1.2. No extra libraries need to be installed on the device.

## Controls (v1)

Learned from q2-boy (Pocket Boy v0.4.2, `lampsonlnguyen/q2-boy`) — see
"Controls: learned from q2-boy" below for the audit. In a game:

| Q2 input | Atari 2600 |
| --- | --- |
| Wheel up / down | Joystick up / down |
| Previous / Next buttons | Joystick left / right |
| Centre (hold) | Fire |
| Play (hold) | Fire |
| Play (short tap, <300 ms) | Select (console switch) |
| Touch bottom strip, left to right | Select, Reset, Color/BW, Difficulty |
| Return | Back to the ROM picker (exits the game) |

In the ROM picker, the wheel browses, Centre launches, **Play moves to
the next ROM** (q2-boy's browser), Return quits the app.

A playable 6502 test ROM is included in the repo
(`tools/make-play-rom.py`, an original 4K game: move the ship with
the wheel, fire with Centre, Select toggles the background and the
enemy speed). It is verified in the Q2 Pod 1.9.0 emulator
(`tools/test-playable.py`): wheel direction, fire, Select, animation
and a second ROM launch all pass; the emulator log shows the audio
centred with no clipping (220832 samples, min −8220, max 16320,
mean 12 for the playtest run).

Paddle, driving-controller, keypad and Genesis-controller games load, but
their special controls are not mapped yet. See "Known gaps".

## How the port works

The StellaDS core is a stripped Stella 2.8.4 core whose frontend was the
Nintendo DS. The Q2 port keeps only `arm9/source/emucore/` and replaces the
rest:

- `src/main.cpp` — ROM picker, frame loop, scaling blit, audio pump, input.
- `src/slot.c` — cartridges and the cartridge insert (Pocket Boy's); `src/ui.cpp` — the
  picker's text and shapes in Exo 2 (`src/font.h`, from `tools/font.py`).
  It drives the core through its public surface: `Console(image, size,
  filename)` + `Console::update()` once per frame, `myStellaEvent.set(...)`
  for joystick/console-switch input, the TIA's indexed framebuffer +
  palette for video, and TIASound's sample buffer for audio.
- `src/platform.c` / `src/platform.h` — Q2 platform layer: `/dev/fb0`
  framebuffer (375×320), ALSA audio (loaded at runtime with `dlopen`, so
  the binary stays static-friendly), and input: the firmware's input
  socket, with a GPIO fallback on old firmware (see Input below).
- `src/q2shim.cpp` — the handful of globals the core expects its frontend
  to provide: `mySoundFreq`, `my_filename`, the frame counters
  (`gAtariFrames`, `gTotalAtariFrames`), SaveKey state, `tv_type_requested`,
  `allConfigs` (zeroed: no saved per-cart configs, so the core falls
  through to its internal database), the sound sample slots `aptr`/`bptr`,
  the `debug` array, `dsPrintValue()` / `dsWarnIncompatibileCart()` stubs,
  the DS framebuffer buffer `q2_ds_framebuffer`, and
  `q2shim_map_ds_ram()`, which maps RAM at the DS VRAM addresses the
  TIA sound code writes to. (`myCartInfo` / `myGlobalCartInfo` are defined
  by the core itself, in `Cart.cpp`; the shim only fills them in per ROM.)
- `src/compat/nds.h` — a minimal stub for the `<nds.h>` include the core
  carries from its DS days. It provides the libnds typedefs
  (`uint8`/`uint16`/`uint32`…), `ITCM_CODE` (empty), `isDSiMode()` (false:
  DS-Lite path), and redirects the DS video hardware the TIA writes
  through — `BG_GFX` becomes the shim's `q2_ds_framebuffer` buffer and
  `dmaCopyWordsAsynch` becomes a `memcpy` — so the core never touches
  unmapped DS VRAM addresses.
- `src/compat/q2prefix.h` — forced via `-include` on every translation
  unit: `<cstdint>`, `<cstring>` and `<sys/stat.h>`, which the core relied
  on `<nds.h>` to pull in.
- `src/compat/fat.h` — an empty stub for the libfat include in
  `SaveKey.cpp` (it uses no libfat symbol).
- `src/build.sh` — local cross build (no Q2 sysroot needed; see below).
- `tools/build-mips-sysroot.sh` — the real build, used by CI and locally:
  dynamic NaN-2008 MIPS ELF against the Q2 firmware's glibc 2.28.
- `.github/workflows/build.yml` — CI: builds the firmware sysroot, runs
  `tools/build-mips-sysroot.sh`, the QEMU smoke test and the package
  check, and publishes the release when `VERSION` names a new version (or on a `v*` tag).

### Video

The TIA renders 160 colour-clock samples per line into a palette-indexed
framebuffer; these are not square pixels. The frontend converts the entire
visible frame to a conventional 4:3 television viewport, 360×270 on the
375×320 Q2 canvas. The centered image starts at (7,25), with 7/8-pixel
side margins and 25-pixel top/bottom margins for the rounded corners.
No source rows or columns are cropped. NTSC and PAL use the same nominal
4:3 display aspect, and nearest-neighbour scaling keeps the pixel-art
edges sharp. Unusual scanline layouts can differ from a calibrated CRT.
The actual physical corner clearance has not yet been measured.

### Audio

On the DS, `Tia_process()` ran as a TIMER2 interrupt at the sample rate.
The Q2 frame loop drives it instead: one call makes exactly one sample,
so a frame runs it `rate/fps` times. Non-WAVE samples are read from
`*aptr`/`*bptr` after each call; WAVE carts (some DPC+ and others) fill
the `tia_buf` ring, which the frame loop drains (and advances
`tia_out_idx` on, so the producer never sees a full ring). Samples are
converted to signed stereo and written to ALSA each frame. TIASound's
samples are unipolar (0..~30720), so the frontend centres them with a
slow DC tracker and doubles the deviation (v0.2.0; the old `^ 0x8000`
conversion left a large DC offset).

### Input

Input comes from the firmware's datagram socket
(`/tmp/q2-atari2600.input.sock`), the same protocol q2-pico8 uses. The
firmware sends:

- `k d CODE` / `k u CODE` — a key down/up, AWTK codes: Return 170,
  Centre 218, Play 171, Prev/Next side buttons 222/223 (172/173 on
  older firmware). Centre is fire (held), the side buttons are
  joystick left/right (held), Play is fire while held and pulses
  Console Select on a short tap (<300 ms), Return exits to the picker
  (on the press, before the firmware TERMs the game for holding
  Return). In the picker, Centre launches, Play moves to the next ROM,
  Return quits, the side buttons move the selection.
- `w N` — the wheel's raw travel since the last firmware UI loop pass
  (200 per turn, rising anticlockwise). One tick is 21 units, each
  event's delta is clamped to ±84, and the accumulator resets after
  300 ms idle — q2-boy's `read_wheel`. The frontend emits one
  one-frame joystick pulse per tick (up/down in a game, one row per
  tick in the picker).
- `t d X Y` / `t m X Y` / `t u X Y` — touch down/move/up in the 375×320
  landscape view. Only the down acts: in a game, the bottom strip
  (y ≥ 280) holds four console-switch zones — Select, Reset, Color/BW,
  Difficulty A/B. In the picker, a tap selects a row; tapping the
  selected row launches it.

On firmware too old to forward keys, the game grabs the `md-gpio-keys`
device itself instead, exactly like q2-boy: `main()` reads
`/tmp/q2-addon.caps` and only grabs when it lacks the word `gameview`
(q2-boy's `main.c:3588`). The grabbed device delivers `g` events with
the Linux key codes (Return 103, Centre 116, Play 108, Previous 165,
Next 163), which are translated to the matching firmware codes above,
and an `r` (EV_SYN/SYN_DROPPED) event clears all held buttons. While
GPIO is grabbed, socket `k` events are ignored, like q2-boy's
`decode_key`. An unconditional EVIOCGRAB must never be done: it stops
the firmware seeing the presses, so it never sends the datagrams
(the v0.1.0 bug).

### Controls: learned from q2-boy

The control scheme was audited against q2-boy (Pocket Boy v0.4.2,
`src/platform.c` + `src/main.c`) and aligned where it applies:

| Behaviour | q2-boy | Atari |
| --- | --- | --- |
| Key codes (socket) | Return 170, Play 171, Prev 222, Next 223, Centre 218 | Same |
| Key codes (GPIO) | Return 103, Play 108, Prev 165, Next 163, Centre 116 | Same (fallback only) |
| Centre | A / fire (held) | Fire (held) |
| Prev / Next | Left / Right (held) | Left / Right (held) |
| Wheel tick | 21 units, clamp ±84, 300 ms idle expiry | Same (was 28, no clamp, no expiry) |
| Wheel in game | Ignored | Drives Up/Down — **kept deliberately**: the wheel is the Q2's signature input and the playtest game is built around it |
| Return in game | D-pad Up (held); exit via touch Menu or Hold Return+Centre | Exits to picker — **kept deliberately**: Atari has no menu to exit through |
| Play in game | D-pad Down (held) | Fire (hold) + Select (short tap) — **kept**: what the playtest game expects |
| Picker Play | Next ROM (+1) | Same (was: launch) |
| Picker Return | Go back | Quits the app (no parent screen) |
| Console Select/Reset | Touch buttons only | Touch strip + Play-tap = Select |
| GPIO fallback | Grab `md-gpio-keys` unless `gameview` cap | Same |
| `r` (SYN_DROPPED) | Clears all held buttons | Same |

Not adopted: q2-boy's user-remappable `controls.cfg` / Physical
settings screen (Atari's mapping is hardcoded) — a future step, not
part of this change.

### Frame pacing

NTSC games run at 60 Hz, PAL at 50 Hz (from the cart's TV type). The
frontend paces `Console::update()` on the monotonic clock.

## Building

### In CI (the way releases are made)

Every push to `main` and every pull request runs the `build` workflow
(`.github/workflows/build.yml`; it can also be run manually). On Ubuntu
24.04 it builds the Q2 firmware sysroot (glibc 2.28, NaN-2008) from the
pinned V1.36 firmware, unpacks the Debian Buster GCC 8 C++ runtime,
vendors StellaDS 8.4a and runs `tools/build-mips-sysroot.sh` with
`mipsel-linux-gnu-g++-11` — the q2-pico8 recipe. It then runs the QEMU
smoke test on both generated ROMs, packs `.atari2600/q2-atari2600`,
`q2app` and the StellaDS licence into `q2-atari2600.zip`, and uploads it
as an artifact.

To release, change `VERSION` on main to the new version (`v0.3.2`) and
push: the same build runs and the `release` job publishes the zip as a
full GitHub release marked Latest (not a prerelease — the App Store reads
`releases/latest`, which skips prereleases), tagged with that version. A
push whose `VERSION` is already released publishes nothing. Pushing a
`vX.Y.Z` tag still releases too.

The stock Ubuntu mipsel C runtime is legacy-NaN and cannot link a
NaN-2008 binary on its own, which is why the build goes through the
firmware sysroot.

### Locally (sysroot build)

The Q2 firmware sysroot (`~/.cache/q2/sysroot`, glibc 2.28 NaN-2008)
plus a Debian Buster GCC 8 root for the C++ headers/static libstdc++
gives a dynamic MIPS binary that links against the libc the device
actually runs. This is the q2-pico8 recipe:

```sh
git clone --depth 1 --branch 8.4a \
  https://github.com/wavemotion-dave/StellaDS.git deps/StellaDS
STELLADS=deps/StellaDS sh tools/build-mips-sysroot.sh build/q2-atari2600
```

`tools/build-mips-sysroot.sh` needs `Q2_SYSROOT` (default
`~/.cache/q2/sysroot`) and `Q2_GCC8_ROOT` (the Buster GCC 8 root; see
the script header). It asserts the result is a nan2008 MIPS32r2 ELF
with the firmware's loader as PT_INTERP and no DT_NEEDED on ld.so
(the q2-pico8 loader-crash pattern). Run the QEMU smoke test with:

```sh
python3 tools/make-test-rom.py build/test.a26
qemu-mipsel -L "$Q2_SYSROOT" build/q2-atari2600 --smoke \
  build/test.a26 build/smoke 70
```

### Locally (static build — Ubuntu toolchain, currently unlinkable)

You need `mipsel-linux-gnu-g++` (Ubuntu/Debian
`g++-mipsel-linux-gnu`). No Q2 sysroot is needed: the binary is
statically linked, and ALSA is loaded at runtime with `dlopen` (see
`src/platform.c`). Then:

```sh
git clone --depth 1 --branch 8.4a \
  https://github.com/wavemotion-dave/StellaDS.git deps/StellaDS
sh src/build.sh dist/.atari2600/q2-atari2600
```

`src/build.sh` builds the vendored core + frontend into the given output
path. To build a distributable ZIP, copy `package/.atari2600/q2app` next to the
binary and zip the `.atari2600` folder at the archive root.

## Testing

- `python3 tools/test-cover.py build/q2-atari2600 --sysroot "$Q2_SYSROOT"` checks JPEG decoding, cache generation and missing/corrupt cover fallbacks under QEMU.

- `tools/make-test-rom.py` generates a minimal 4K homebrew ROM (solid
  colour frame, proper VSYNC/VBLANK timing) for the smoke test. It contains
  no copyrighted code.
- CI runs the MIPS binary under `qemu-mipsel` in `--smoke` mode: it loads
  the test ROM and the playable ROM, runs 70 frames each, and writes the
  finished frames as PGM. The job fails if a frame is blank.
- On-device testing happens in
  [q2-emulation](https://github.com/lampsonlnguyen/q2-emulation) with the
  card app on the emulated SD card.

## Known gaps (v1)

- **Framebuffer source is proven.** The core fills both video paths: the
  host smoke test on the generated test ROM gives max luminance 243 on
  both indexed buffers and 146 on the DS pointer buffer, so the indexed
  path is primary and the DS pointer is a working fallback. (Before the
  fix, the TIA wrote the DS path through the DS VRAM address `0x06000000`,
  which is unmapped on the Q2 — see `src/compat/nds.h`.)
- **Paddles / driving / keypad / Genesis pad** are not mapped to Q2 input.
  Paddle games will load with the paddle parked mid-range.
- **Save states** are not wired up yet (the core supports them; the Q2 UI
  for save/load slots is a follow-up).
- **SaveKey / EEPROM** games: the core's SaveKey controller is installed
  for Genesis-pad games, but EEPROM persistence to the SD card is not
  implemented.
- **No fast-forward, no per-game settings UI.** Difficulty switches and
  Color/BW are touch-only for now.
- **DPC+ / CDF ARM-assisted carts** need the core's Thumbulator (ARM
  emulator); it is compiled in, but untested on MIPS.
- **PAL timing** is implemented (50 Hz pacing) but not verified on device.

## Credits and license

- JPEG fallback: [stb_image](https://github.com/nothings/stb), vendored with its original MIT/public-domain dual license in `src/third_party/stb_image.h`.

- Cover Flow projection, decoder and cache adapted from [q2-n64](https://github.com/lampsonlnguyen/q2-n64/blob/main/src/SysQ2/cover.c), originally [Pocket Boy](https://github.com/SlayTheEarth/q2-boy/blob/main/src/cover.c) (GPL-2.0-or-later). The JPEG 7 ABI headers retain their IJG license in `src/jpeg7/README.ijg`.

- Cartridge insert (`src/slot.c`, `tools/make-slot-scene.py`) and frame from [Pocket Boy](https://github.com/lampsonlnguyen/q2-boy) (GPL-2.0-or-later). Exo 2 by Natanael Gama, SIL Open Font License 1.1 (`fonts/OFL-Exo2.txt`, `licenses/Exo2-OFL.txt` in the release).

- StellaDS core: Copyright (c) 1995–2024 Bradford W. Mott, Stephen Anthony
  and the Stella Team; modifications by Dave Bernazzani (wavemotion-dave)
  for the DS/DSi, original DS port by Alekmaul. GPL-2.0 — see
  `licenses/StellaDS-LICENSE` in the release artifact (vendored from
  upstream at build time).
- TIA sound: Copyright (c) 1997 Ron Fries, LGPL-2.0.
- Q2 frontend, build scripts and packaging in this repo: GPL-2.0-or-later.
- The q2-boy project (same author) is the model for the Q2 platform layer
  and card-app packaging.

This project is not affiliated with Atari, Shanling, StellaDS, or the
Stella team.

## Languages

The menus show the language Q2 Pod is set to, in 33 languages. The translations are part of the app; see
[lang/README.md](lang/README.md) to correct one.
