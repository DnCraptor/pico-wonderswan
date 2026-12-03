#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define WONDERSWAN_QSPI_PSRAM_BASE ((uintptr_t)0x11000000u)
#define WONDERSWAN_QSPI_PSRAM_UNCACHED_BASE ((uintptr_t)0x15000000u)
#define WONDERSWAN_QSPI_PSRAM_MAX_SIZE (16u * 1024u * 1024u)

#ifdef __cplusplus
extern "C" {
#endif

bool wonderswan_qspi_psram_init(void);
bool wonderswan_qspi_psram_available(void);
bool wonderswan_is_rp2350a(void);
size_t wonderswan_qspi_psram_size(void);
size_t wonderswan_qspi_rom_capacity(void);
uintptr_t wonderswan_qspi_aux_base(void);
bool wonderswan_qspi_set_aux_region(size_t offset, size_t size);
void wonderswan_qspi_psram_reclock(uint32_t sys_hz);
void wonderswan_qspi_psram_set_max_mhz(uint32_t mhz);
uint32_t wonderswan_qspi_psram_clock_hz(void);

#ifdef __cplusplus
}
#endif
