#pragma once
#include <stdint.h>

// address je lba
// upiši JEDAN sektor
// buf mora biti bar 512 bajtova
// 0  : success
// 1  : null ptr
// -1 : neuspjelo pisanje
int ata_write_sector(uint32_t address, const void *buffer);

// address je lba
// pročitaj JEDAN sektor
// buf mora biti bar 512 bajtova
// 0  : success
// 1  : null ptr
// -1 : neuspjelo pisanje
int ata_read_sector(uint32_t address, void *buffer);

typedef struct block_device_info {
	int (*write_sector)(uint32_t address, const void *buffer);
	int (*read_sector)(uint32_t address, void *buffer);
} block_device_info;
