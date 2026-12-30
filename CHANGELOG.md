# v1.1.9

First release since v1.0.6, for wide testing: builds for every supported board, video and sound output (README, "Builds").

- fix: no picture / hang at the browser (HDMI) with the launcher on demand: the core 0 stack ran into the HDMI handler's pointers in SCRATCH_Y. `main()` kept 1.2 KB of buffers of functions inlined into it (game palette, replay, config); with the browser of the launcher under it 12 bytes of the stack were left, and the new message took them. These functions are not inlined now: 1 KB of the stack is free at the browser (measured in picoem)
- The launcher is no longer written to the top flash when the emulator starts: it stays inside the firmware and is copied there only to flash another `.uf2` chosen in the browser (as pico-nes; pico-launcher ce9395a)
- The top flash is checked first: Murmulator OS / MOS2 is kept, unknown data is overwritten only after a "Yes"
- "Return to launcher" only when a launcher started the firmware (a `/.firmware` left on the card is ignored after flashing by BOOTSEL)

# v1.1.8

- USB gamepads (XInput, DualShock 4 / DualSense, HID pads) act as an SNES pad
- Murmulator I2C joysticks on the NES connector: Wii, PCF8574 / PCF8575 and MCP23017 button boards, NES and SEGA pads through them

# v1.1.7

- Activity LED: on only while the SD card is accessed or the flash is erased or programmed

# v1.1.6

- fix: the start of Demo
- Flash clock: 100 MHz by default; fix of the flash speed setting
- Built with Pico SDK 2.2.0 again

# v1.1.5

- pico-launcher inside the firmware: its file browser and its SD, keyboard and gamepad services (the `launcher` submodule); a `.uf2` chosen in the browser is flashed by the launcher
- The settings menu in the order of the other murmHandheld emulators
- Recording and playback of the input (`R` / `P` in the browser, "Start recording game" / "Play recording game")
- Quick save / load (`START+DOWN` / `START+UP`), "Unlink all sticky game palettes", "Hard Reset"

# v1.1.0 .. v1.1.4

- RP2350: the flash is configured by the firmware (`drivers/flash-config`: QE, quad XIP and its timing), RXDELAY adjusted
- Stability fixes (HDMI, PSRAM, clocks)

# v1.0.7 .. v1.0.9

- Waveshare RP2350-PiZero (`z0p2`): HDMI, I2S module (PCM5102A), USB keyboard
- `F10`: game / browser / settings; `Ctrl+Home`: reboot and reset only the clock overrides
- "Clocks" in the settings: CPU, flash, VREG and QSPI PSRAM; lower default clocks
- I2S: the DMA interrupt starts the next block at once, the clocks never stop between blocks
- TV-SOFT on Murmulator 2.0: the output is on GP12..19 (it was on GP6, the pins of the SD card, the PSRAM and the I2S)

# v1.0.6

- Added RP2350 support and release targets for m1p2, m2p2, PCp2 and z0p2.
- Added HDMI and software-composite (SOFTTV) video outputs alongside VGA, with output-specific backplanes and OSD support.
- Added PWM, I2S and hardware AY-3-8910/PCM DAC (HWAY) audio backends.
- Reworked video buffering and timing for the WonderSwan 75.47 Hz refresh rate, including triple buffering and improved frame pacing.
- Added configurable frame skipping with Auto mode, including automatic fallback down to 9 fps for demanding games.
- Added WonderSwan ROM prefetching, faster internal-RAM access and cached QSPI-PSRAM ROM access for substantially improved emulation performance.
- Added support for 8 MiB ROMs in QSPI PSRAM and improved operation without external PSRAM.
- Added a dedicated 32 KiB internal cartridge-SRAM buffer; cartridges requiring up to 32 KiB SRAM now use RP2350 SRAM before external/file-backed storage.
- Fixed QSPI-PSRAM selection on m1p2 RP2350A (GP19) versus RP2350B (GP47), avoiding the legacy-PSRAM GPIO conflict.
- Added save states and eight quick-save/quick-load slots.
- Added Demo mode, Demo autostart support, configurable countdown, start-from-selected-file behavior and F10 return to the current ROM in the file browser.
- Added FPS OSD and Demo title/countdown overlays for HDMI, VGA and SOFTTV.
- Added PageUp/PageDown navigation and multiple file-browser usability fixes.
- Added monochrome palette presets, custom palette editing, per-game palette storage, random/shuffle modes and fast palette hotkeys.
- Added configurable sprite/background Z-index handling and palette inspection tools.
- Added optional WonderSwan-style backplanes for HDMI, VGA and SOFTTV, including portrait/rotated variants and runtime toggle.
- Expanded HDMI palette handling to keep WonderSwan colour indices separate from HDMI-private control indices.
- Added Hyper Voice emulation and improved WonderSwan audio timing/mixing.
- Reworked audio DMA, I2S streaming and HWAY queues; added dynamic peak limiting, soft clipping, volume and mute handling.
- Improved NEC V30 cycle accounting, timers and interrupt timing.
- Added USB keyboard/HID support improvements, including support for more keyboard devices, plus PS/2 keyboard mapping updates.
- Fixed sprite blinking, OPKL handling, menu access, reboot behavior, VGA scanout/OSD cleanup, SOFTTV PAL line sizing and multiple Demo/audio/palette edge cases.
- Moved persistent save data under `/.config` and improved PSRAM/EEPROM cleanup when switching games.
- Updated flash-size detection and z0p2 flash timing; repaired m2p2 builds with Pico SDK 2.3.1.

# v1.0.0

Initial
