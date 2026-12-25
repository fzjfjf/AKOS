#include <block_device.h>

#include <stdint.h>

extern uint8_t inb(uint16_t port);
extern uint16_t inw(uint16_t port);
extern void outb(uint16_t port, uint8_t data);
extern void outw(uint16_t port, uint16_t data);

#define ATA_DATA 0x1F0
#define ATA_SECCOUNT 0x1F2
#define ATA_LBA_LOW 0x1F3
#define ATA_LBA_MID 0x1F4
#define ATA_LBA_HIGH 0x1F5
#define ATA_DRIVE_HEAD 0x1F6
#define ATA_STATUS 0x1F7
#define ATA_CMD 0x1F7
#define ATA_ALT_STATUS 0x3F6

#define ATA_SR_BSY 0x80 // busy
#define ATA_SR_DRQ 0x08 // data ready
#define ATA_SR_ERR 0x01 // error

#define ATA_CMD_READ 0x20
#define ATA_CMD_WRITE 0x30
#define ATA_CMD_FLUSH 0xE7

// 400 ns pauza: 4 čitanja alt status porta
static void ata_delay(void)
{
	inb(ATA_ALT_STATUS);
	inb(ATA_ALT_STATUS);
	inb(ATA_ALT_STATUS);
	inb(ATA_ALT_STATUS);
}

// čekaj dok je zauzet
static void ata_wait_while_busy()
{
	while (inb(ATA_STATUS) & ATA_SR_BSY) {
	}
}

// čekaj podatke
static int ata_wait_for_data()
{
	while (1) {
		uint8_t status = inb(ATA_STATUS);

		if (status & ATA_SR_ERR)
			return -1; // ako je error
		if (!(status & ATA_SR_BSY) && (status & ATA_SR_DRQ))
			return 0; // ako nije busy i ako su podatci spremni
	}
}

// address je lba
// pročitaj JEDAN sektor
// buf mora biti bar 512 bajtova
int ata_read_sector(uint32_t address, void *buffer)
{
	outb(0x3F6, 0x02); // nIEN bit = bez interrupta sa diska

	if (!buffer)
		return 1;

	uint16_t *buf = buffer;

	ata_wait_while_busy(); // čekaj ako je busy

	// pošalji zahtjev na drive
	// šalji: master drive, da je lba mod (ne chs), i gornja 4 bita lba adrese
	outb(ATA_DRIVE_HEAD, 0xE0 | ((address >> 24) & 0x0F));

	outb(ATA_SECCOUNT, 1); // čitamo jedan sektor

	// pošalji tri ostala dijela lba (3 bajta)
	outb(ATA_LBA_LOW, address & 0xFF);
	outb(ATA_LBA_MID, address >> 8 & 0xFF);
	outb(ATA_LBA_HIGH, address >> 16 & 0xFF);

	outb(ATA_CMD, ATA_CMD_READ); // pošalji: komanda, read

	ata_delay(); // čekaj obradu


	if (ata_wait_for_data())
		return -1; // ako je greška izadji

	for (int i = 0; i < 256; i++) { // pročitaj podatke
		buf[i] = inw(ATA_DATA);
	}

	return 0;
}

int ata_write_sector(uint32_t address, const void *buffer)
{
	outb(0x3F6, 0x02); // nIEN bit = bez interrupta sa diska

	if (!buffer)
		return 1; // null check

	const uint16_t *buf = buffer;

	ata_wait_while_busy(); // čekaj ako je zauzet

	// šalji isto ko prije i čekaj
	outb(ATA_DRIVE_HEAD, 0xE0 | ((address >> 24) & 0x0F));
	ata_delay();

	// isto ko prije
	outb(ATA_SECCOUNT, 1);

	outb(ATA_LBA_LOW, address & 0xFF);
	outb(ATA_LBA_MID, address >> 8 & 0xFF);
	outb(ATA_LBA_HIGH, address >> 16 & 0xFF);

	outb(ATA_CMD, ATA_CMD_WRITE);

	ata_delay();

	if ((ata_wait_for_data()))
		return -1;

	// sad pošalji podatke disku
	for (int i = 0; i < 256; i++) {
		outw(ATA_DATA, buf[i]);
	}

	outb(ATA_CMD, ATA_CMD_FLUSH); // forsiraj upis
	ata_wait_while_busy();
	return 0;
}

block_device_info bd_info = {
	.write_sector = ata_write_sector,
	.read_sector = ata_read_sector,
};
