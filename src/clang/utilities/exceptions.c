
#include <exceptions.h>
#include <kstdlib.h>

#ifdef __CLION_IDE__
void __builtin_longjmp(void **buf, int val);
#endif

__attribute__((noreturn)) extern void kpanic();

ExcFrame *exc_top = NULL;

void reg_clean(void (*destroy)(void *), void *arg)
{
	if (!exc_top || !destroy)
		kpanic();

	Cleanup *c = kmalloc_s(sizeof(Cleanup));
	if (!c)
		kpanic();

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

void throw_(ErrorInfo code)
{
	if (!exc_top)
		kpanic();

	exc_top->code = code;
	cleanup_run(exc_top);

	__builtin_longjmp(exc_top->buf, 1);
}
