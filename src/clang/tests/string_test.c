#include <string_test.h>

#include <kstdlib.h>
#include <string.h>
#include <exceptions.h>

#include "vga_colors.h"

extern VGA_t vga_args;

void run_string_test()
{
	char *reason_for_fail = NULL;

	TRY
		string_t s = str_init(0);
		reg_clean(str_cleanup, &s);

		// Initialization
		if (s._s == NULL || str_size(&s) != 0)
		{
			reason_for_fail = "Failed to initialize empty string";
			goto non_exception_fail;
		}

		// Append C string
		str_append(&s, "Hello");

		if (str_size(&s) != 5 || !kstrncmp(s._s, "Hello", 5))
		{
			reason_for_fail = "Failed to append C string";
			goto non_exception_fail;
		}

		// Append character
		str_append(&s, '!');

		if (str_size(&s) != 6 || !kstrncmp(s._s, "Hello!", 6))
		{
			reason_for_fail = "Failed to append character";
			goto non_exception_fail;
		}

		// Append another string_t
		string_t other = str_init(" World");
		reg_clean(str_cleanup, &other);

		str_append(&s, &other);

		if (str_size(&s) != 12 || !kstrncmp(s._s, "Hello! World", 12))
		{
			reason_for_fail = "Failed to append string_t";
			goto non_exception_fail;
		}

		// str_at
		if (str_at(&s, 0) != 'H' ||
			str_at(&s, 5) != '!' ||
			str_at(&s, 11) != 'd')
		{
			reason_for_fail = "str_at returned incorrect character";
			goto non_exception_fail;
		}



		// Insert C string
		str_insert_at(&s, 7, "Beautiful ");

		if (str_size(&s) != 22)
		{
			kprintf("\nExpected size: 22, actual: %u", str_size(&s));
			reason_for_fail = "Incorrect size after inserting C string";
			goto non_exception_fail;
		}

		if (!kstrncmp(s._s, "Hello! Beautiful World", 22))
		{
			kprintf("Expected: [Hello! Beautiful World] got: [%S]", &s);
			reason_for_fail = "Incorrect content after inserting C string";
			goto non_exception_fail;
		}

		if (str_size(&s) != 22 || !kstrncmp(s._s, "Hello! Beautiful World", 22))
		{
			reason_for_fail = "Failed to insert C string";
			goto non_exception_fail;
		}

		// Insert character
		str_insert_at(&s, 6, '-');

		if (str_size(&s) != 23 || !kstrncmp(s._s, "Hello!- Beautiful World", 23))
		{
			kprintf("[%S]\n", &s);
			reason_for_fail = "Failed to insert character";
			goto non_exception_fail;
		}

		// Insert string_t
		string_t insert = str_init("Test");
		reg_clean(str_cleanup, &insert);

		str_insert_at(&s, 0, &insert);

		if (str_size(&s) != 27 || !kstrncmp(s._s, "TestHello!- Beautiful World", 27))
		{
			kprintf("[%S]\n", &s);

			reason_for_fail = "Failed to insert string_t";
			goto non_exception_fail;
		}

		// Copy initialization
		string_t copy = str_init(&s);
		reg_clean(str_cleanup, &copy);

		if (str_size(&copy) != str_size(&s) ||
			!kstrcmp(copy._s, s._s))
		{
			reason_for_fail = "Failed to initialize from another string";
			goto non_exception_fail;
		}

		// Test copy independence
		str_append(&copy, '!');

		if (str_size(&copy) != 28 || str_size(&s) != 27)
		{
			reason_for_fail = "Copied string is not independent";
			goto non_exception_fail;
		}

		// Test resize
		str_resize(&s, 128);

		if (s._capacity < 128)
		{
			reason_for_fail = "Failed to increase string capacity";
			goto non_exception_fail;
		}

		if (str_size(&s) != 27 ||
			!kstrncmp(s._s, "TestHello!- Beautiful World", 27))
		{
			reason_for_fail = "String content corrupted after resize";
			goto non_exception_fail;
		}

		// Test automatic reallocation
		for (size_t i = 0; i < 256; i++)
			str_append(&s, 'x');

		if (str_size(&s) != 283)
		{
			reason_for_fail = "Incorrect size after automatic reallocation";
			goto non_exception_fail;
		}

		if (s._s[282] != 'x')
		{
			reason_for_fail = "Incorrect content after automatic reallocation";
			goto non_exception_fail;
		}

	CATCH(e)
		kputc('[');
		vga_args.color = VGA_RED_ON_WHITE;
		kprint("FAILED");
		vga_args.color = VGA_WHITE_ON_BLACK;
		kprint("] string test");
		kprintf("\nException: %e\n", &e);
		return;
	END_TRY

	kputc('[');
	vga_args.color = VGA_LIGHT_GREEN_ON_BLACK;
	kprint("OK");
	vga_args.color = VGA_WHITE_ON_BLACK;
	kprint("] string test\n");
	return;

	non_exception_fail:
	kputc('[');
	vga_args.color = VGA_YELLOW_ON_BLACK;
	kprint("FAILED");
	vga_args.color = VGA_WHITE_ON_BLACK;
	kprint("] string test");
	kprintf("\nReason: %s\n", reason_for_fail);
}