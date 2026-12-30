# pico-wonderswan v1.1.9

First release since v.1.0.6, for wide testing: there is a build for every supported board, video and sound output. Most of them have not been on real hardware yet, so a report "works" helps as much as a bug.

**По-русски — ниже.**

## What is new since v.1.0.6

- **File browser of pico-launcher** is inside the firmware: another `.uf2` can be flashed from the SD card by it. Murmulator OS / MOS2 in the top of the flash is kept.
- **Input**: USB gamepads (XInput, DualShock 4, DualSense, HID) and murmulator I2C joysticks (Wii, PCF8574 / PCF8575 and MCP23017 button boards, NES and SEGA pads through them).
- **Menu**: the order of the other murmHandheld emulators. `F10` goes game / browser / settings. Recording and replay of the input (`R` / `P` in the browser), quick save / load (`START+DOWN` / `START+UP`), "Unlink all sticky game palettes", "Hard Reset".
- **Clocks**: a page of the settings with the CPU, flash, VREG and PSRAM clocks; the menu shows the clocks in use. `Ctrl+Home` resets only the clock settings.
- **Sound**: I2S plays without a break between its blocks.
- **TV-SOFT on Murmulator 2.0**: the picture is on the video connector (GP12..19).
- **Activity LED**: on only while the SD card is accessed or the flash is written.
- Fixes: the start of Demo, the flash set-up of the RP2350 boards.

All changes by version: [CHANGELOG](https://github.com/DnCraptor/pico-wonderswan/blob/v.1.1.9/CHANGELOG.md). Keys and menu: [README](https://github.com/DnCraptor/pico-wonderswan/blob/v.1.1.9/README.md).

## Which file

| Prefix | Board and chip |
|---|---|
| `m1p2` | Murmulator 1.x, RP2350 (Pico 2) |
| `m2p2` | Murmulator 2.0, RP2350 (Pico 2) |
| `PCp2` | Olimex RP2040-PICO-PC, RP2350 |
| `z0p2` | Waveshare RP2350-PiZero |

The name of a file is `<board>-wonderswan-<video>-<sound>-1.1.9.uf2`:

- **video**: `HDMI`, `VGA`, `TV-SOFT` (composite);
- **sound**: `I2S` for TDA1387 (PCM5102 on the PiZero), `PWM` without a DAC, `AY-3-8910` for a hardware AY-3-8910 with a PCM DAC.

The Olimex board has HDMI with PWM, the PiZero has HDMI with I2S.

## In a report, please give

1. The full name of the file.
2. The board, the chip, the DAC, the monitor or TV, and whether there is a PSRAM.
3. The game and what happens; a photo or a video helps.

## По-русски

Первый релиз после v.1.0.6, для широкого тестирования: собраны все поддерживаемые платы, видео- и звуковые выходы. Большинство сборок ещё не запускали на железе, поэтому отзыв «работает» полезен не меньше, чем найденная ошибка.

**Что нового**

- **Файловый браузер pico-launcher** внутри прошивки: из него можно прошить другой `.uf2` с SD-карты. Murmulator OS / MOS2 в конце флеша не затирается.
- **Управление**: USB-геймпады (XInput, DualShock 4, DualSense, HID) и I2C-джойстики murmulator (Wii, платы кнопок на PCF8574 / PCF8575 и MCP23017, через них джойстики NES и SEGA).
- **Меню**: порядок пунктов как в остальных эмуляторах murmHandheld. `F10` переключает игру, браузер и настройки. Запись и повтор ввода (`R` / `P` в браузере), быстрые сохранение и загрузка (`START+DOWN` / `START+UP`), «Unlink all sticky game palettes», «Hard Reset».
- **Частоты**: страница настроек с частотами CPU, флеша, VREG и PSRAM; в меню видны текущие частоты. `Ctrl+Home` сбрасывает только настройки частот.
- **Звук**: I2S играет без разрыва между блоками.
- **TV-SOFT на Murmulator 2.0**: картинка выводится на видеоразъём (GP12..19).
- **Индикатор активности**: светится только при обращении к SD-карте и записи во флеш.
- Исправления: запуск демо, настройка флеша на платах с RP2350.

**Какой файл брать**: префикс платы — в таблице выше, дальше видео и звук. `I2S` — для TDA1387 (на PiZero — PCM5102), `PWM` — без ЦАП, `AY-3-8910` — для аппаратного AY-3-8910 с ЦАП. Для платы Olimex — HDMI с PWM, для PiZero — HDMI с I2S.

**В отзыве укажите**

1. Полное имя файла.
2. Плату, чип, ЦАП, монитор или телевизор, есть ли PSRAM.
3. Игру и что происходит; фото или видео очень помогут.
