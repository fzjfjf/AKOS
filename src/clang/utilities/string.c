//
// Created by abdurrahman on 11/29/26.
//

#include <kstdlib.h>
#include <exceptions.h>

#define STRING_ALLOC_SIZE 16
#define STRING_GROWTH_FACTOR 1.5f


typedef struct STRING_T {
	char *s;
	size_t len;
	size_t capacity;
} string_t;

string_t str_init()
{
	string_t s;
	s.s = kmalloc(STRING_ALLOC_SIZE);

	if (!s.s) THROW(STR_FAILED_INIT);

	s.len = 0;
	s.capacity = STRING_ALLOC_SIZE;

	return s;
}

void str_append_c(string_t *s, char c)
{
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (!s->s) THROW(STR_INVALID_STRING);

	if (s->len == s->capacity) {
		// need to expand string
		void *tmp = krealloc_s(s->s, s->capacity * STRING_GROWTH_FACTOR); // if allocating fails it will propagate up NOLINT

		s->s = tmp;
		s->capacity *= STRING_GROWTH_FACTOR;		// NOLINT
	}

	s->s[s->len++] = c;
}

void str_append_cs(string_t *s, char *cs)
{
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (s->s == NULL) THROW(STR_INVALID_STRING);
	if (!cs) THROW(STR_INVALID_REFERENCE);

	size_t len = kstrlen_s(cs, 4096);

	if (s->len + len >= s->capacity) {
		void *tmp = krealloc_s(s->s, (s->capacity + len) * STRING_GROWTH_FACTOR);		// NOLINT

		s->s = tmp;
		s->capacity = (s->capacity + len) * STRING_GROWTH_FACTOR;						// NOLINT
	}

	kmemcpy((address8)s->s + s->len, (address8)cs, len);

	s->len += len;
}

void str_append_str(string_t *s, string_t *s2)
{
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (!s2) THROW(STR_INVALID_REFERENCE);
	if (!s->s) THROW(STR_INVALID_STRING);
	if (!s2->s) THROW(STR_INVALID_STRING);

	char *temp_s = kmalloc(s2->len + 1);

	kmemcpy((address8)temp_s, (address8)s2->s, s2->len);
	temp_s[s2->len] = '\0';

	str_append_cs(s, temp_s);

	kfree(temp_s);
}

size_t str_size(string_t *s) { if (!s) THROW(STR_INVALID_REFERENCE); return s->len; }

char str_at(string_t *s, size_t i) {
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (i < s->len) return s->s[i];
	THROW(STR_INVALID_INDEX);
}

void str_destroy(string_t *s)
{
	kfree(s->s);
	s->s = NULL;
	s->len = 0;
	s->capacity = 0;
}
