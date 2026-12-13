
#include <exceptions.h>
#include <kstdlib.h>

#include "utilities.h"

#ifdef __CLION_IDE__
void __builtin_longjmp(void **buf, int val);
#endif

ExcFrame *exc_top = NULL;

char *name12 = "MEM_ALLOC_FAIL";
char *name13 = "INVALID CLEANUP FN OR EXC_TOP NOT EXISTING";

void reg_clean(void (*destroy)(void *), void *arg)
{
	if (!exc_top || !destroy) {
		POKE_PTR(name13);
		kpanic();
	}

	Cleanup *c = kmalloc_s(sizeof(Cleanup));
	if (!c) {
		POKE_PTR(name12);
		kpanic();
	}
	c->destroy = destroy;
	c->arg = arg;
	c->prev = exc_top->cleanup_top;

	exc_top->cleanup_top = c;
}

void cleanup_run(ExcFrame *frame)
{
	while (frame->cleanup_top) {
		Cleanup *c = frame->cleanup_top;
		frame->cleanup_top = c->prev;

		c->destroy(c->arg);
		kfree(c);
	}
}

char *name10 = "THROW HAS NO EXCEPTION STACK";
void throw_(ErrorInfo code)
{
	if (!exc_top) {
		POKE_PTR(name10);
		kpanic();
	}

	exc_top->code = code;
	cleanup_run(exc_top);

	__builtin_longjmp(exc_top->buf, 1);
}
