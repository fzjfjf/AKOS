#define INCLUDE_COLORS_AUTO
#include <kstdlib.h>
#undef INCLUDE_COLORS_AUTO

#include <block_device.h>
#include <calc.h>
#include <exceptions.h>
#include <idt.h>
#include <keyboard.h>
#include <pong.h>
#include <range_for.h>
#include <shell.h>
#include <utilities.h>

#include "string_test.h"
#include "vector_test.h"

extern VGA_t vga_args;

// #define VEC_CHECK
// #define STR_CHECK

// #ifdef VEC_CHECK
// DEFINE_VECTOR(int, VecInt);
// #endif

char *err_name = "UNEXPECTED EXITING OF SHELL";

void print_OK(char *s, bool r)
{
	vga_args.color = VGA_WHITE_ON_BLACK;
	if (r)
		kprint("\r[");
	else
		kprint("[");
	vga_args.color = VGA_LIGHT_GREEN_ON_BLACK;
	kprint("OK");
	vga_args.color = VGA_WHITE_ON_BLACK;
	kprint("] ");
	kprint(s);
}

void kmain(block_device_info bd_info/*, fat32_info fat32*/)
{
	// ========== INITIALIZATIONS ==========
	keyboard_init();
	print_OK("Subscribed to Kernel\n", false);
	load_idt();
	print_OK("IDT Loaded\n", false);

	{
		// THIS PART HAS TO BE LIKE THIS, DO NOT CHANGE OR QUESTION
		// explanation: this is to change the first [OK] to green
		// initializer.asm should NOT BE changed EXCEPT in case of error
		*(address8) (VGA_ADDRESS + 3) = VGA_LIGHT_GREEN_ON_BLACK;
		*(address8) (VGA_ADDRESS + 5) = VGA_LIGHT_GREEN_ON_BLACK;
	}

	// Initialize heap to zero
	kprint("[  ] Zeroing heap memory...");
	kmem_zero(HEAP_START, HEAP_END);
	// print confirmation message
	print_OK("Zeroed heap memory        \n", true);

	// ========== TESTS ==========
	// test kmalloc
	kprint("[TEST] Testing kmalloc...");

	char *test = kmalloc(128);
	if (test == NULL)
		goto kmalloc_error;

	*test = 'A';
	kfree(test);
	test = kmalloc(128);
	if (test == NULL || *test == 'A')
		goto kmalloc_error;
	kfree(test);
	print_OK("kmalloc WORKS              \n", true);

	// if (bd_info.read_sector == bd_info_test.read_sector &&
	// 	bd_info.write_sector == bd_info_test.write_sector) {
	// 	print_OK("bd_info_test works\n", false);
	// } else {
	// 	kpanic();
	// }

	// // TEST bd
	// void *buf = kmalloc(512);
	// if (buf == NULL)
	// 	goto kmalloc_error;
	//
	// int err = bd_info.read_sector(0, buf);
	//
	// if (err != 0)
	// 	goto stop;
	//
	// uint32_t *buffer = buf;
	// for (int i = 0; i < 128; i++) {
	// 	kprintf("%x ", buffer[i]);
	// }

	// test for cursor
	// kmem_zero((address8)VGA_ADDRESS, VGA_ADDRESS + (address8)2000);
	// *((address8)0xb8001) = 0x0f;
	// kupdate_cursor(0);
	// goto stop;

	// test kprintf
	// kprintf("Testing kprintf: %c, %b, %s, %i, %i, %i, %p, %x\n", 'A', 1, "test", 100, -100, 0, test, 0x0f);
	// // test itoa
	// char *test_itoa = kmalloc(12);
	// itoa(-100, test_itoa);
	// char *test_itoa2 = kmalloc(12);
	// itoa(100, test_itoa2);
	// kprintf("100: %s\n-100: %s\n", test_itoa2, test_itoa);
	// kfree(test_itoa);
	// kfree(test_itoa2);

	// #ifdef VEC_CHECK
	// 	TRY
	// 		VecInt v;
	// 		VecInt_init(&v);
	// 		reg_clean(VecInt_cleanup, &v);
	//
	// 		for (int i = 0; i < 10; i++) {
	// 			VecInt_push(&v, i);
	// 		}
	//
	// 		RANGE_FOR (v, i) {
	// 			kprintf("%i\n", VecInt_at(&v, i));
	// 		}
	// 		kprintf("%i\n", VecInt_at(&v, 0));
	// 		kprintf("%i\n", v.data[0]);
	//
	// 	CATCH(e)
	// 		kprintf("Vector e: %e", &e);
	// 	END_TRY
	// #endif
	//
	// #ifdef STR_CHECK
	// 	TRY
	// 		string_t s = str_init("Hello, !");
	// 		reg_clean(str_cleanup, &s); // make string (reg_clean will destroy s automatically on end of TRY)
	// 		string_t s2 = str_init("World");
	// 		reg_clean(str_cleanup, &s2);
	//
	// 		str_insert_at(&s, 7, &s2);
	//
	// 		kprintf("s: [%S], s2: [%S]\n", &s, &s2);
	//
	// 	CATCH(e)
	// 		kprintf("Exception: %e\n", &e);
	// 		panic_or_continue(e.msg);
	// 	END_TRY;
	// #endif

	// ========== SHELL ==========
	// start shell
	program_t programs[] = {
		pong, sl, calc, echo, salgija_simulator,
	};
	char *program_names[] = {
		"pong", "sl", "calc", "echo", "salgija_simulator",
	};

	run_string_test();
	run_vector_test();

	TRY
		shell(programs, program_names, SIZE(programs));
	CATCH(e)

		kprintf("Uncaught exception happened in SHELL or in running program, with exception %e\n", &e);
		kprintf("Unexpected state, waiting and panicing...");

		pauses(25);

		POKE_PTR(err_name);
		kpanic();

	END_TRY

	goto stop;

	// ========== ERROR LABELS ==========
kmalloc_error:
	vga_args.color = VGA_RED_ON_WHITE;
	kprint("\r[FAILED] kmalloc DOESN'T WORK, HALTING\n");
	goto stop;


// end
stop:
	while (1) { // NOLINT
		__asm__ volatile("hlt");
	}
}
