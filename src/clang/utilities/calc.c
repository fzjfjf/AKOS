#include "calc.h"
#include <exceptions.h>
#include <kstdlib.h>
#define DEFINE_STD_VECTORS
#include <vector.h>
#undef DEFINE_STD_VECTORS

enum : uint8_t { PLUS, MINUS, TIMES, DIVIDE, SQRT, EQUALS, NUM };

#define start 1

uint8_t get_sign(char *s)
{
	if (kstrcmp(s, "+"))
		return PLUS;
	if (kstrcmp(s, "-"))
		return MINUS;
	if (kstrcmp(s, "*"))
		return TIMES;
	if (kstrcmp(s, "/"))
		return DIVIDE;
	if (kstrcmp(s, "="))
		return EQUALS;
	if (kstrcmp(s, "sqrt"))
		return SQRT;
	return NUM;
}

void calc(int argc, char *argv[])
{
	vec_cstr vec;
	vec_cstr_init(&vec);

	kprintf("CALCULATOR\n");

	TRY
		for (int i = 0; i < argc; i++) {
			kprintf("%sEND\n", argv[i]);
			vec_cstr_push(&vec, argv[i]);
		}
	CATCH(e)
		kprintf("\n%e\n", &e);
	END_TRY





	vec_cstr_free(&vec);
}
