#pragma once

#include <pico.h>
#include <inttypes.h>
#include <stdbool.h>

#define PIO_VIDEO pio0

/* The TV DAC uses the board's 8 VGA pins (MURMULATOR 1.x: GP6..13,
   MURMULATOR 2.0 and Olimex PICO-PC: GP12..19). A fixed GP6 on M2 took over
   the SD card (SCK 6, MOSI 7), PSRAM CS 8 and the I2S pins 9..11. */
#include "pico.h"
#ifndef TV_BASE_PIN
#ifdef VGA_BASE_PIN
#define TV_BASE_PIN VGA_BASE_PIN
#else
#define TV_BASE_PIN (6)
#endif
#endif

#define TEXTMODE_COLS 60
#define TEXTMODE_ROWS 30
#define RGB888(r, g, b) ((r<<16) | (g << 8 ) | b )

typedef enum g_out_TV_t {
    g_TV_OUT_PAL,
    g_TV_OUT_NTSC
} g_out_TV_t;


typedef enum NUM_TV_LINES_t {
    _624_lines, _625_lines, _524_lines, _525_lines,
} NUM_TV_LINES_t;

typedef enum COLOR_FREQ_t {
    _3579545, _4433619
} COLOR_FREQ_t;

// TODO: Сделать настраиваемо
static const uint8_t textmode_palette[16] = {
    200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215
};
static void graphics_set_flashmode(bool flash_line, bool flash_frame) {
    // dummy
}

static void graphics_set_bgcolor(uint32_t color888) {
    // dummy
}
