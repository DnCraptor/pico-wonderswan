#pragma once
#include <stdbool.h>
#include <stdint.h>

extern volatile bool ws_backplane_enabled;
extern const uint8_t ws_backplane[320 * 240] __attribute__((aligned(4)));
extern const uint8_t ws_backplane_hdmi_portrait[320 * 240] __attribute__((aligned(4)));
extern const uint32_t ws_backplane_palette[144];
extern const uint32_t ws_backplane_hdmi_portrait_palette[144];
extern const uint8_t ws_backplane_vga[320 * 240];
extern const uint8_t ws_backplane_vga_portrait[320 * 240];
extern volatile bool ws_backplane_portrait;
