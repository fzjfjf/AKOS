
#pragma once
#include "kstdlib.h"

typedef struct Cleanup {
	void (*destroy)(void *);
	void *arg;
	struct Cleanup *prev;
} Cleanup;


typedef struct ErrorInfo {
	exception_codes_e code;
	const char *msg;
	const char *fn;
	int line;
} ErrorInfo;

typedef struct ExcFrame {
	void *buf[5];
	struct ExcFrame *prev;
	Cleanup *cleanup_top;
	ErrorInfo code;
} ExcFrame;


extern ExcFrame *exc_top;

void reg_clean(void (*destroy)(void *), void *arg);
void cleanup_run(ExcFrame *frame);

__attribute__((noreturn, noinline)) void THROW(ErrorInfo code);

// DON'T MAKE ANOTHER SCOPE AFTER TRY, reg_clean WILL NOT WORK!
// TRY/CATCH rules (for now):
//  - never use return, break or goto to leave a TRY block, exc_top would dangle
//  - never THROW from an IRQ handler (no iret/EOI)
#define TRY                                                                                                            \
	{                                                                                                                  \
		ExcFrame _f;                                                                                                   \
		_f.prev = exc_top;                                                                                             \
		_f.cleanup_top = NULL;                                                                                         \
		exc_top = &_f;                                                                                                 \
		if (__builtin_setjmp(_f.buf) == 0) {

// DON'T MAKE ANOTHER SCOPE AFTER CATCH, reg_clean WILL NOT WORK!
// TRY/CATCH rules (for now):
//  - never use return, break or goto to leave a TRY block, exc_top would dangle
//  - never THROW from an IRQ handler (no iret/EOI)
#define CATCH(var)                                                                                                     \
	cleanup_run(&_f);                                                                                                  \
	exc_top = _f.prev;                                                                                                 \
	}                                                                                                                  \
	else                                                                                                               \
	{                                                                                                                  \
		cleanup_run(&_f);                                                                                              \
		exc_top = _f.prev;                                                                                             \
		__attribute__((unused)) ErrorInfo var = _f.code;

#define END_TRY                                                                                                        \
	}                                                                                                                  \
	}

#define NO_THROW __attribute__((nothrow))
