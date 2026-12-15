#include <vector_test.h>

#include <kstdlib.h>
#include <exceptions.h>

#define DEFINE_STD_VECTORS
#include <vector.h>

#include "vga_colors.h"

extern VGA_t vga_args;

static bool abs_equal(const int *a, const int *b)
{
	int x = *a < 0 ? -*a : *a;
	int y = *b < 0 ? -*b : *b;
	return x == y;
}

void run_vector_test()
{
	char *reason_for_fail = NULL;

	TRY
		vec_int v;
		vec_int_init(&v);
		reg_clean(vec_int_cleanup, &v);

		// Initialization
		if (v.data != NULL || v.size != 0 || v.cap != 0 || !vec_int_is_empty(&v))
		{
			reason_for_fail = "Failed to initialize empty vector";
			goto non_exception_fail;
		}

		// Push (first push allocates VECTOR_INITIAL_CAP)
		vec_int_push(&v, 1);

		if (v.size != 1 || v.cap != VECTOR_INITIAL_CAP || vec_int_at(&v, 0) != 1)
		{
			kprintf("\nsize: %u, cap: %u", v.size, v.cap);
			reason_for_fail = "Failed to push first element";
			goto non_exception_fail;
		}

		// Push past initial capacity (forces growth 8 -> 16 -> 32)
		for (int i = 2; i <= 20; i++)
			vec_int_push(&v, i);

		if (v.size != 20 || v.cap < 20)
		{
			kprintf("\nsize: %u, cap: %u", v.size, v.cap);
			reason_for_fail = "Incorrect size/capacity after automatic reallocation";
			goto non_exception_fail;
		}

		for (int i = 0; i < 20; i++)
		{
			if (vec_int_at(&v, i) != i + 1)
			{
				kprintf("\nAt index %d expected %d, got %d", i, i + 1, vec_int_at(&v, i));
				reason_for_fail = "Content corrupted after reallocation";
				goto non_exception_fail;
			}
		}

		// Pop with out
		int popped = 0;
		vec_int_pop(&v, &popped);

		if (popped != 20 || v.size != 19)
		{
			reason_for_fail = "Failed to pop with output";
			goto non_exception_fail;
		}

		// Pop without out (NULL)
		vec_int_pop(&v, NULL);

		if (v.size != 18 || vec_int_at(&v, 17) != 18)
		{
			reason_for_fail = "Failed to pop with NULL output";
			goto non_exception_fail;
		}

		// atp (pointer access + modify)
		int *p = vec_int_atp(&v, 5);
		*p = 999;

		if (vec_int_at(&v, 5) != 999)
		{
			reason_for_fail = "atp did not return a valid pointer to the element";
			goto non_exception_fail;
		}

		*p = 6; // restore

		// idx_of
		if (vec_int_idx_of(&v, 10) != 9)
		{
			reason_for_fail = "idx_of returned incorrect index";
			goto non_exception_fail;
		}

		// idx_of_comp (compare by absolute value)
		vec_int_push(&v, -42);

		if (vec_int_idx_of_comp(&v, 42, abs_equal) != 18)
		{
			reason_for_fail = "idx_of_comp returned incorrect index";
			goto non_exception_fail;
		}

		vec_int_pop(&v, NULL); // back to size 18

		// Insert at beginning
		vec_int_insert(&v, 0, 100);

		if (v.size != 19 || vec_int_at(&v, 0) != 100 || vec_int_at(&v, 1) != 1)
		{
			reason_for_fail = "Failed to insert at beginning";
			goto non_exception_fail;
		}

		// Insert in the middle
		vec_int_insert(&v, 10, 200);

		if (v.size != 20 || vec_int_at(&v, 10) != 200 || vec_int_at(&v, 9) != 9 || vec_int_at(&v, 11) != 10)
		{
			reason_for_fail = "Failed to insert in the middle";
			goto non_exception_fail;
		}

		// Insert at end (idx == size is valid)
		vec_int_insert(&v, v.size, 300);

		if (v.size != 21 || vec_int_at(&v, 20) != 300)
		{
			reason_for_fail = "Failed to insert at end";
			goto non_exception_fail;
		}

		// Remove from the middle
		int removed = 0;
		vec_int_remove(&v, 10, &removed);

		if (removed != 200 || v.size != 20 || vec_int_at(&v, 10) != 10)
		{
			reason_for_fail = "Failed to remove from the middle";
			goto non_exception_fail;
		}

		// Remove first (without out)
		vec_int_remove(&v, 0, NULL);

		if (v.size != 19 || vec_int_at(&v, 0) != 1)
		{
			reason_for_fail = "Failed to remove first element";
			goto non_exception_fail;
		}

		// Remove last
		vec_int_remove(&v, v.size - 1, &removed);

		if (removed != 300 || v.size != 18)
		{
			reason_for_fail = "Failed to remove last element";
			goto non_exception_fail;
		}

		// Reserve
		vec_int_reserve(&v, 128);

		if (v.cap < 128)
		{
			reason_for_fail = "Failed to increase vector capacity";
			goto non_exception_fail;
		}

		if (v.size != 18 || vec_int_at(&v, 0) != 1 || vec_int_at(&v, 17) != 18)
		{
			reason_for_fail = "Content corrupted after reserve";
			goto non_exception_fail;
		}

		// Reserve smaller than current cap must do nothing
		size_t old_cap = v.cap;
		vec_int_reserve(&v, 4);

		if (v.cap != old_cap)
		{
			reason_for_fail = "Reserve with smaller value changed capacity";
			goto non_exception_fail;
		}

		// Clear (size = 0, capacity stays)
		vec_int_clear(&v);

		if (v.size != 0 || !vec_int_is_empty(&v) || v.cap != old_cap)
		{
			reason_for_fail = "Failed to clear vector";
			goto non_exception_fail;
		}

		// Vector is still usable after clear
		vec_int_push(&v, 7);

		if (v.size != 1 || vec_int_at(&v, 0) != 7)
		{
			reason_for_fail = "Vector unusable after clear";
			goto non_exception_fail;
		}

		// Expected exceptions
		bool caught = false;

		TRY
			vec_int_at(&v, 5);
		CATCH(e2)
			caught = true;
		END_TRY

		if (!caught)
		{
			reason_for_fail = "at() did not throw on invalid index";
			goto non_exception_fail;
		}

		vec_int_clear(&v);
		caught = false;

		TRY
			vec_int_pop(&v, NULL);
		CATCH(e3)
			caught = true;
		END_TRY

		if (!caught)
		{
			reason_for_fail = "pop() did not throw on empty vector";
			goto non_exception_fail;
		}

		caught = false;

		TRY
			vec_int_idx_of(&v, 12345);
		CATCH(e4)
			caught = true;
		END_TRY

		if (!caught)
		{
			reason_for_fail = "idx_of() did not throw when element not found";
			goto non_exception_fail;
		}

	CATCH(e)
		kputc('[');
		vga_args.color = VGA_RED_ON_WHITE;
		kprint("FAILED");
		vga_args.color = VGA_WHITE_ON_BLACK;
		kprint("] vector test");
		kprintf("\nException: %e\n", &e);
		return;
	END_TRY

	kputc('[');
	vga_args.color = VGA_LIGHT_GREEN_ON_BLACK;
	kprint("OK");
	vga_args.color = VGA_WHITE_ON_BLACK;
	kprint("] vector test\n");
	return;

	non_exception_fail:
	kputc('[');
	vga_args.color = VGA_YELLOW_ON_BLACK;
	kprint("FAILED");
	vga_args.color = VGA_WHITE_ON_BLACK;
	kprint("] vector test");
	kprintf("\nReason: %s\n", reason_for_fail);
}