//
// Created by abdurrahman on 11/29/26.
//

#include <kstdlib.h>
#include <exceptions.h>
#include <string.h>


#define STRING_ALLOC_SIZE 16
#define STRING_GROWTH_FACTOR 1.5f


// typedef struct STRING_T {
// 	char *s;
// 	size_t len;
// 	size_t capacity;
// } string_t;

string_t str_init_with_capacity(size_t starting_capacity)
{
	string_t s;

	if (starting_capacity == 0)
		s.s = kmalloc_s(STRING_ALLOC_SIZE);
	else
		s.s = kmalloc_s(starting_capacity);


	if (!s.s) THROW(STR_FAILED_INIT);

	s.size = 0;
	s.capacity = (starting_capacity) == 0 ? STRING_ALLOC_SIZE : starting_capacity ;

	return s;
}

string_t str_init_from_charp(const char *cs)
{
	string_t self;

	if (!cs) THROW(STR_INVALID_REFERENCE);

	size_t len = kstrlen_s(cs, 4096);

	self.s = kmalloc_s(len * STRING_GROWTH_FACTOR);

	kmemcpy((address8)self.s, (address8)cs, len);

	self.size = len;
	self.capacity = len * STRING_GROWTH_FACTOR;

	return self;
}

string_t str_init_from_other_str(const string_t *self)
{
	return str_init_from_charp(self->s);
}

void _str_append_c(string_t *s, const char c)		// NOLINT
{
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (!s->s) THROW(STR_INVALID_STRING);

	if (s->size == s->capacity) {
		// need to expand string
		void *tmp = krealloc_s(s->s, s->capacity * STRING_GROWTH_FACTOR); // if allocating fails it will propagate up NOLINT

		s->s = tmp;
		s->capacity *= STRING_GROWTH_FACTOR;		// NOLINT
	}

	s->s[s->size++] = c;
}

void _str_append_cs(string_t *s, const char *cs)		// NOLINT
{
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (s->s == NULL) THROW(STR_INVALID_STRING);
	if (!cs) THROW(STR_INVALID_REFERENCE);

	size_t len = kstrlen_s(cs, 4096);

	if (s->size + len >= s->capacity) {
		void *tmp = krealloc_s(s->s, (s->capacity + len) * STRING_GROWTH_FACTOR);		// NOLINT

		s->s = tmp;
		s->capacity = (s->capacity + len) * STRING_GROWTH_FACTOR;						// NOLINT
	}

	kmemcpy((address8)s->s + s->size, (address8)cs, len);

	s->size += len;
}

void _str_append_str(string_t *self, const string_t *s2)		// NOLINT
{
	_str_append_cs(self, s2->s);
}

size_t str_size(string_t *s) { if (!s) THROW(STR_INVALID_REFERENCE); return s->size; }

void _str_insert_c_at(string_t *self, size_t index, const char c)		// NOLINT
{
	if (!self) THROW(STR_INVALID_REFERENCE);
	if (!self->s) THROW(STR_INVALID_STRING);
	if (index > self->size) THROW(STR_INVALID_INDEX);

	if (self->capacity == self->size) str_resize(self, self->capacity * STRING_GROWTH_FACTOR);

	kmemmove((address8)self->s + index + 1, (address8)self->s + index, self->size - index);

	self->s[index] = c;
	self->size++;
}

void _str_insert_cs_at(string_t *self, size_t index, const char* cs)		// NOLINT
{
	if (!self) THROW(STR_INVALID_REFERENCE);
	if (!self->s) THROW(STR_INVALID_STRING);
	if (!cs) THROW(STR_INVALID_REFERENCE);
	if (index > self->size) THROW(STR_INVALID_INDEX);

	size_t cs_len = kstrlen(cs);

	if (self->capacity <= (self->size + cs_len)) {
		str_resize(
			self,
			(self->capacity + cs_len) * STRING_GROWTH_FACTOR		// NOLINT
		);
	}

	kmemmove((address8)self->s + index + cs_len, (address8)self->s + index, self->size - index + 1);

	kmemcpy((address8)self->s + index, (address8)cs, cs_len);
	self->size += cs_len;
}

void _str_insert_str_at(string_t *self, size_t index, const string_t *other)		// NOLINT
{
	_str_insert_cs_at(self, index, other->s);
}

void str_resize(string_t *self, size_t new_capacity)
{
	if (!self) THROW(STR_INVALID_REFERENCE);
	if (new_capacity < self->capacity) THROW(STR_RESIZE_TOO_SMALL);
	if (!self->s) THROW(STR_INVALID_STRING);
	if (new_capacity == self->capacity) return;

	void *tmp = krealloc_s(self->s, (new_capacity));		// NOLINT

	self->s = tmp;
	self->capacity = (new_capacity);						// NOLINT
}

char str_at(string_t *s, size_t i) {
	if (!s) THROW(STR_INVALID_REFERENCE);
	if (i < s->size) return s->s[i];
	THROW(STR_INVALID_INDEX);
}

void str_destroy(string_t *s)
{
	kfree(s->s);
	s->s = NULL;
	s->size = 0;
	s->capacity = 0;
}
