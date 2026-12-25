CF = -Wall -Werror -O3 -m32 -c -fno-delete-null-pointer-checks -fno-stack-protector -fcf-protection=none -ffreestanding -fno-pic -nostdlib -Isrc/clangh -Isrc/clangh/stdlib -Isrc/clangh/keyboard -Isrc/clangh/shell -Isrc/clangh/pong -Isrc/clangh/utilities -Isrc/clangh/tests -Isrc/clangh/storage_driver
O = compiled/obj

OBJS = $(O)/initializer.o $(O)/bd.o $(O)/fat32.o $(O)/kernel.o  $(O)/kpanic.o $(O)/idt.o $(O)/kstdlib.o $(O)/keyboard.o $(O)/inout.o $(O)/shell.o $(O)/pong.o $(O)/idtc.o  $(O)/utilities.o $(O)/calc.o $(O)/abort.o $(O)/string.o $(O)/string_test.o $(O)/vector_test.o $(O)/signature.o

all: disk.img

compiled/obj/bd.o: src/clang/storage_driver/block_device.c
	@echo "Building block device..."
	@gcc $(CF) src/clang/storage_driver/block_device.c -o compiled/obj/bd.o

$(O)/fat32.o: src/clang/storage_driver/fat32.c
	@echo "Building FAT32 driver..."
	@gcc $(CF) src/clang/storage_driver/fat32.c -o $(O)/fat32.o

compiled/obj/string_test.o: src/clang/tests/string_test.c 
	@echo "Building string test..."
	@gcc $(CF) src/clang/tests/string_test.c -o compiled/obj/string_test.o

compiled/obj/vector_test.o: src/clang/tests/vector_test.c
	@echo "Building vector test..."
	@gcc $(CF) src/clang/tests/vector_test.c -o compiled/obj/vector_test.o

compiled/obj/string.o: src/clang/utilities/string.c src/clangh/utilities/string.h
	@echo "Building string..."
	@gcc $(CF) src/clang/utilities/string.c -o compiled/obj/string.o

compiled/obj/abort.o: src/clang/utilities/exceptions.c
	@echo "Building EXCEPTIONS..."
	@gcc $(CF) src/clang/utilities/exceptions.c -o compiled/obj/abort.o

compiled/obj/calc.o: src/clang/utilities/calc.c
	@echo "Building calculator..."
	@gcc $(CF) src/clang/utilities/calc.c -o compiled/obj/calc.o

compiled/obj/utilities.o: src/clang/utilities/utilities.c
	@echo "Building utilities..."
	@gcc $(CF) src/clang/utilities/utilities.c -o compiled/obj/utilities.o

compiled/obj/kpanic.o: src/asm/kpanic.asm
	@echo "Building KPANIC..."
	@nasm -f elf32 src/asm/kpanic.asm -o compiled/obj/kpanic.o

compiled/obj/idtc.o: src/clang/idt.c
	@echo "Building IDT (C part)..."
	@gcc $(CF) src/clang/idt.c -o compiled/obj/idtc.o

compiled/obj/idt.o: src/asm/idt.asm
	@echo "Building IDT..."
	@nasm -f elf32 src/asm/idt.asm -o compiled/obj/idt.o

compiled/bin/bootloader.bin: src/asm/bootloader.asm
	@echo "Building bootloader..."
	@nasm -f bin src/asm/bootloader.asm -o compiled/bin/bootloader.bin

$(O)/initializer.o: src/asm/initializer.asm
	@echo "Building initializer..."
	@nasm -f elf32 src/asm/initializer.asm -o compiled/obj/initializer.o

$(O)/pong.o: src/clang/pong/pong.c
	@echo "Building pong..."
	@gcc $(CF) src/clang/pong/pong.c -o $(O)/pong.o

$(O)/kstdlib.o: src/clang/stdlib/kstdlib.c src/clangh/stdlib/kstdlib.h src/clangh/keyboard/keyboard.h
	@echo "Building standard library..."
	@gcc $(CF) src/clang/stdlib/kstdlib.c -o compiled/obj/kstdlib.o

$(O)/keyboard.o: src/clang/keyboard/keyboard.c src/clangh/keyboard/keyboard.h src/clangh/utilities/ring_buffer.h
	@echo "Building keyboard driver..."
	@gcc $(CF) src/clang/keyboard/keyboard.c -o compiled/obj/keyboard.o

$(O)/kernel.o: src/clang/kernel.c src/clangh/stdlib/kstdlib.h src/clangh/pong/pong.h 
	@echo "Building kernel..."
	@gcc $(CF) src/clang/kernel.c -o compiled/obj/kernel.o

$(O)/signature.o: src/asm/kernel_signature.asm 
	@echo "Building signature..."
	@nasm -f elf32 src/asm/kernel_signature.asm -o compiled/obj/signature.o

$(O)/inout.o: src/asm/in-out-functions.asm 
	@echo "Building inb and outb functions..."
	@nasm -f elf32 src/asm/in-out-functions.asm -o compiled/obj/inout.o

$(O)/shell.o: src/clang/shell/shell.c src/clangh/keyboard/keyboard.h src/clangh/stdlib/kstdlib.h
	@echo "Building shell..."
	@gcc $(CF) src/clang/shell/shell.c -o $(O)/shell.o

compiled/bin/combined.bin: $(OBJS)
	@echo "Linking everything..."
	@ld -m elf_i386 -T linker.ld --oformat binary $(OBJS) -o compiled/bin/combined.bin
 
disk.img: compiled/bin/bootloader.bin compiled/bin/combined.bin
	@echo "Making disk image..."
	@cat compiled/bin/bootloader.bin compiled/bin/combined.bin > disk.img
	@dd if=/dev/null of=disk.img bs=512 seek=121

run: disk.img
	@echo "Running image in QEMU..."
	@qemu-system-i386 -m 4096 -drive format=raw,file=disk.img 	

debug: disk.img
	@echo "Running image in QEMU (SLOWED)..."
	@qemu-system-i386 -m 4096 -drive format=raw,file=disk.img -icount shift=10

clean:
	@echo "Cleaning compiled/"
	@rm -rf compiled/bin/*
	@rm -rf compiled/obj/*

clena:
	@echo "Konje kaže se clean"
