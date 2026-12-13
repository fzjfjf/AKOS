#pragma once

#include <kstdlib.h>

void sl(int argc, char *argv[]);
void zemo(int argc, char *argv[]);
void pause(uint64_t ms);
void pauses(int s);
void stack_breaker();

#define POKE_PTR(val)                                                                                                  \
	do {                                                                                                               \
		_Pragma("GCC diagnostic push") _Pragma("GCC diagnostic ignored \"-Warray-bounds\"") *                          \
				(volatile char **) (uintptr_t) (0x800) = (val);                                                        \
		_Pragma("GCC diagnostic pop")                                                                                  \
	} while (0)

[[noreturn]] extern void kpanic();
