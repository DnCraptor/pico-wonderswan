//////////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////////
//
//
//
//
//
//
//////////////////////////////////////////////////////////////////////////////

#ifndef __MEMORY_H__
#define __MEMORY_H__

#if 0
extern uint8	*ws_staticRam;
extern uint8	*internalRam;
extern uint8	*externalEeprom;
#else
//extern uint8	ws_staticRam[64 << 10];
extern uint8	internalRam[64 << 10];
//extern uint8	externalEeprom[128 << 10];
#endif

uint8 cpu_readmem20(uint32 addr);
uint8 cpu_readop20(uint32 addr);
void ws_memory_rom_bank_changed(uint32 port);

int		ws_memory_init(uint8 *rom, uint32 romSize);
void	ws_memory_reset(void);
uint8	*memory_getRom(void);
uint32	memory_getRomSize(void);
uint16	memory_getRomCrc(void);
uint32 ws_memory_get_sram_size(void);
uint32 ws_memory_get_eeprom_size(void);
/* Cartridge SRAM wherever it lives (internal SRAM for small images, the
   backing store at 1 MiB otherwise): save states and input recordings. */
void ws_memory_sram_read(uint32 offset, uint8 *data, uint32 size);
void ws_memory_sram_write(uint32 offset, const uint8 *data, uint32 size);
void	ws_memory_done(void);
void memory_load(int fp);
void memory_save(int fp);

#endif
