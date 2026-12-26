# Raspberry Pi Pico WonderSwan / WonderSwan Color emulator

WonderSwan and WonderSwan Color emulator for RP2350-based MURMULATOR-compatible boards.

The project is based on the Oswan WonderSwan emulator core and targets small standalone systems with SD/USB storage, keyboard/gamepad input and VGA, HDMI or software composite-video output.

## Release targets

The RP2350 release is built for four board families:

| Prefix | Board |
| --- | --- |
| `m1p2` | MURMULATOR 1.x / RP2350 |
| `m2p2` | MURMULATOR 2.0 / RP2350 |
| `PCp2` | Olimex RP2350-PICO-PC |
| `z0p2` | Waveshare RP2350-PiZero |

Each board is released with three video backends:

- `HDMI` - digital HDMI output;
- `VGA` - analog VGA output;
- `TV-SOFT` - software-generated composite TV output.

And three audio backends:

- `I2S` - digital I2S audio;
- `PWM` - PWM audio;
- `AY-3-8910` / HWAY - external hardware AY-3-8910-compatible PSG plus PCM DAC output.

This gives 36 standard RP2350 release combinations.

Firmware names follow the form:

```text
<board>-wonderswan-<video>-<audio>-<version>.uf2
```

For example:

```text
m1p2-wonderswan-HDMI-I2S-1.0.6.uf2
m2p2-wonderswan-VGA-PWM-1.0.6.uf2
z0p2-wonderswan-TV-SOFT-AY-3-8910-1.0.6.uf2
```

## Storage and ROMs

ROM images use the normal `.ws` and `.wsc` formats and are selected with the built-in file browser.

The emulator supports SD-card storage and USB mass-storage devices. QSPI PSRAM is used as fast cartridge-ROM storage where available. On supported RP2350 boards the implementation can use the RP2350 XIP/QSPI path directly, including cached XIP reads for substantially lower ROM-access overhead.

Cartridge save memory is handled separately from ROM storage. Small cartridge SRAM images (up to 32 KiB) use dedicated internal SRAM first; larger save memories fall back to the available external/backing-storage paths.

## Video

### HDMI

Digital HDMI output with the WonderSwan image composited into the selected backplane. HDMI builds support the same runtime palette, OSD and Demo features as the other video backends.

### VGA

Analog VGA output for MURMULATOR-compatible VGA hardware. The VGA renderer includes dedicated OSD scanline templates so overlays do not modify the emulated framebuffer.

### Software composite TV

`TV-SOFT` generates the composite signal in software. It has its own scanout path and supports the normal game image, backplane and OSD overlays.

## Audio

The emulator can be built for I2S, PWM or HWAY output. HWAY sends WonderSwan PSG register activity to an external AY-3-8910-compatible device and uses the hardware PCM DAC path for sampled audio.

## Input

USB HID keyboard and USB gamepads are supported. MURMULATOR-compatible PS/2 keyboard and gamepad inputs are also supported where provided by the board.

The normal keyboard mapping includes cursor/WASD-style direction controls, `Z`/`X` for B/A, Enter for Start and Backspace/Escape for the auxiliary Select/menu action used by the frontend.

## File browser and controls

The file browser and the SD, keyboard and gamepad services come from the
`launcher` submodule (pico-launcher Common), as in the Game Boy emulator. On
a fresh clone or after pulling an update, initialize its pinned revision
before configuring the build:

```sh
git submodule update --init --recursive
```

Configure then checks out the current pico-launcher `main` in `launcher/`
(CMake option `LAUNCHER_FOLLOW_MAIN`, ON by default), so a launcher change
needs no new submodule revision here. Without network or with local changes
in `launcher/` the build uses what is checked out; `-DLAUNCHER_FOLLOW_MAIN=OFF`
builds the recorded revision (release builds).

The emulator keeps its own graphics, audio, cartridge and settings code. The
browser registers `.ws`/`.wsc` cartridges, R/P recording and playback, the
settings (F10, SELECT, START+SELECT) and Demo (B). A `.uf2` chosen in the browser is
flashed by the launcher. When the launcher started this firmware, it gets
control at once (the settings are saved, a one-shot request is written, SD is
unmounted and the board resets). Otherwise (flashed by BOOTSEL) the copy of
the launcher inside this firmware is used: it stays in the lower flash and is
copied to the top 256 KB only when a `.uf2` is chosen, where it flashes the
file; starting the emulator writes nothing there (as pico-nes). The top flash
is identified first: Murmulator OS / MOS2 is kept (run the `.uf2` from the OS
or by BOOTSEL), unknown data is overwritten only after a "Yes". "Return to
launcher" is offered only when a launcher started this firmware. USB keyboards and USB gamepads (XInput, DualShock 4 /
DualSense, HID pads) are read by Common; a USB pad acts as an SNES pad.
Murmulator I2C joysticks on the NES connector (Wii, PCF8574/PCF8575 and MCP23017 button boards, NES and SEGA pads through them) are found at power-on and read the same way.

The browser loads `.ws` and `.wsc` images from the available storage devices. `F10` cycles game -> browser -> settings -> game without resetting the live core unless a new cartridge or Demo is selected. With no game loaded, it switches between browser and settings.

Useful runtime hotkeys:

| Key | Function |
| --- | --- |
| `F1..F5` | New random colours for one layer (Back, Screen 0, Sprites 0, Screen 1, Sprites 1); not saved, not linked to the game |
| `Shift+F1..F5` | Next palette for that layer |
| `F6` | New random colours on the fly; the palette settings stay as they are, nothing is saved |
| `F7` | New random colours as Custom for every layer, saved for the current game |
| `F8` | Save colors for the current game |
| `F9` | Restore all defaults |
| `F10` | Game / browser / settings |
| `Ctrl+Home` | Reboot and reset only clock overrides |
| `F11` | Backplane on/off |
| `F12` | Custom palette editor |
| `Tab` | Change layer in the palette editor |
| `Ctrl+F1..F8` | Save state 1..8 |
| `Alt+F1..F8` | Load state 1..8 |
| Gamepad `START+DOWN` | Quick save (current slot) |
| Gamepad `START+UP` | Quick load (current slot) |

In the browser `R` starts the cartridge under the cursor recording its input,
`P` plays that recording back, `B` starts Demo from this directory.

Quick save / load: hold the direction first and then press START (START
pressed first reaches the game alone for a frame). After it START, UP and
DOWN are hidden from the game until released. The current slot is the one of
the menu's Save state / Load state items, or the last Ctrl/Alt+Fx.

## Settings menu

The same order as the other murmHandheld emulators:

| Item | Meaning |
| --- | --- |
| Return to game | |
| Save state / Load state | the slot (0..8) |
| Reset to ROM select | |
| Start recording game / Play recording game | as R / P in the browser: the cartridge under the browser cursor (the menu opened from the browser) or the running one (opened in a game) is started recording / playing its input |
| Demo game time, Start Demo | Demo plays the directory of the running cartridge (or the one the browser shows) |
| Swap AB, Screen rotation, FPS overlay, Volume, Emulate Sound, Frame skip | |
| Back / Screen 0 / Sprites 0 / Screen 1 / Sprites 1 | the palette of each layer |
| Current palettes, Save colors for this game | the palette editor; link / unlink the colours to this game |
| Backplane, TV system, Clocks | |
| Default | delete the settings and offer a reboot |
| Unlink all sticky game palettes | every `/.config/wonderswan/<ROM file>.ini` is moved to `/.config/wonderswan/unlinked/` (kept on the card) |
| Hard Reset | reset the board |

## Input recording

A recording is `/.config/wonderswan/replay/<ROM file>-<checksum>.wsr`: the
emulator state at the start (cartridge save memory included) and the keys of
every emulated frame (`REC` and the time are shown at the bottom). A new
recording replaces the previous one. A save state made while recording
remembers its place in the recording: loading it cuts the recording there and
continues along a new branch ("cancelled future"). Loading a state during
playback ends the playback. Playback starts from the recorded cartridge save
memory, so the game's own save is the one of the recording afterwards.

## Game palettes

`F7`, `F8` and "Save colors for this game" save the colours of a game as
`/.config/wonderswan/<ROM file>.ini`. They apply to that cartridge only: the
next one (in Demo mode too) starts from the palettes of the settings again,
and the settings never take a game's colours.

## Activity LED

The built-in LED is on only while the SD card is accessed or the flash is
erased or programmed (a cartridge written to the flash, the settings and
saves on the card); XIP reads of the flash and the PSRAM do not light it.

## Clocks

The settings menu shows the actual CPU and flash clocks. Open `Clocks` to
select CPU, FLASH limit (RP2350) or divider (RP2040), VREG (RP2350) and
QSPI PSRAM limit when available. A/Start applies; B/Select or F10 exits and
saves successfully applied settings. The legacy SPI PSRAM keeps its existing
initial bus rate. Clock settings are isolated by board, chip and video backend
in `/.config/wonderswan/<video>/clocks-<board>-<chip>.cfg`.

Boot defaults remain 378 MHz, or 504 MHz on RP2350 PiZero. Hold SELECT at
startup to reset UI and clock settings, or use Ctrl+Home to reset only clocks.
All overclock values require hardware-specific validation.

## Runtime options

The on-screen configuration includes, among other settings:

- FPS overlay;
- automatic or fixed frame skipping;
- backplane control;
- orientation and presentation options;
- audio/runtime settings appropriate to the selected build;
- Demo duration and Demo start;
- per-game palette controls.

Demo mode can cycle through ROMs automatically. The current game name is shown temporarily after a game starts, while a separate countdown below the FPS line shows the remaining Demo time.

## Color and backplane support

The emulator supports per-layer palette selection, random palette generation, per-game saved color files and an interactive palette editor. Backplane rendering is available on the supported video backends and can be toggled at runtime.

## Build configuration

The main CMake options are:

```text
PICO_PLATFORM=rp2350
PICO_BOARD=murmulator | murmulator2 | olimex-pico-pc | waveshare_rp2350_pizero
HDMI=ON/OFF
VGA=ON/OFF
SOFTTV=ON/OFF
I2S=ON/OFF
HWAY=ON/OFF
```

Only one release video backend and one release audio backend should be selected for a particular firmware image. PWM is selected when I2S and HWAY are disabled.

The project currently uses Raspberry Pi Pico SDK 2.2.0 and an Arm GNU 14.2 toolchain configuration.

## TODO:

- [ ] RP2040 builds (m1p1, m2p1, PCp1, z0p1): static RAM does not fit (overflow
  ~189 KB already before the launcher integration, 6eeac9a). Needs `.ws`-only
  mode without the WonderSwan Color tile caches (128 KB), one frame buffer
  instead of three (96 KB), cartridge SRAM in PSRAM (32 KB).

## Hardware projects

[MURMULATOR classical scheme](https://github.com/AlexEkb4ever/MURMULATOR_classical_scheme)

## Release history

See `CHANGELOG.md` for the concise version history and the release notes supplied with each release for a detailed description of changes.
