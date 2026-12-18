#pragma once

#include <kstdlib.h>

void sl(int argc, char *argv[]);
void zemo(int argc, char *argv[]);
void pause(uint64_t ms); // pause in milliseconds
void pauses(int s); // pause in seconds
void stack_breaker();

#define POKE_PTR(val)                                                                                                  \
	do {                                                                                                               \
		_Pragma("GCC diagnostic push") _Pragma("GCC diagnostic ignored \"-Warray-bounds\"") *                          \
				(volatile const char **) (uintptr_t) (0x800) = (val);                                                  \
		_Pragma("GCC diagnostic pop")                                                                                  \
	} while (0)

[[noreturn]] extern void kpanic(); // Use POKE_PTR to put ptr to str for kpanic to print

void panic_or_continue(const char *msg);

void echo(int argc, char *argv[]);
void salgija_simulator(int argc, char **argv);
