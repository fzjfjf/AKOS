//
// Created by abdurrahman on 11/29/26.
//

#include <exceptions.h>
#include <kstdlib.h>
#include <string.h>


#define STRING_ALLOC_SIZE 16
#define STRING_GROWTH_FACTOR 1.5f


string_t str_init_with_capacity(size_t starting_capacity)
{
	string_t s;

	if (starting_capacity == 0)
		s._s = kmalloc_s(STRING_ALLOC_SIZE);
	else
		s._s = kmalloc_s(starting_capacity);

	s.size = 0;
	s._capacity = (starting_capacity) == 0 ? STRING_ALLOC_SIZE : starting_capacity;

	return s;
}

string_t str_init_from_charp(const char *cs)
{
	string_t self;

	if (!cs)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});

	size_t len = kstrlen_s(cs, 4096);

	self._s = kmalloc_s(len * STRING_GROWTH_FACTOR);

	kmemcpy((address8) self._s, (address8) cs, len);

	self.size = len;
	self._capacity = len * STRING_GROWTH_FACTOR;

	return self;
}

string_t str_init_from_other_str(const string_t *self) { return str_init_from_charp(self->_s); }

void _str_append_c(string_t *s, const char c) // NOLINT
{
	if (!s)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (!s->_s)
		THROW((ErrorInfo) {
				.code = STR_INVALID_STRING, .msg = get_err_msg(STR_INVALID_STRING), .fn = __func__, .line = __LINE__});

	if (s->size == s->_capacity) {
		// need to expand string
		void *tmp = krealloc_s(s->_s,
							   s->_capacity * STRING_GROWTH_FACTOR); // if allocating fails it will propagate up NOLINT

		s->_s = tmp;
		s->_capacity *= STRING_GROWTH_FACTOR; // NOLINT
	}

	s->_s[s->size++] = c;
}

void _str_append_cs(string_t *s, const char *cs) // NOLINT
{
	if (!s)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (s->_s == NULL)
		THROW((ErrorInfo) {
				.code = STR_INVALID_STRING, .msg = get_err_msg(STR_INVALID_STRING), .fn = __func__, .line = __LINE__});
	if (!cs)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});

	size_t len = kstrlen_s(cs, 4096);

	if (s->size + len >= s->_capacity) {
		void *tmp = krealloc_s(s->_s, (s->_capacity + len) * STRING_GROWTH_FACTOR); // NOLINT

		s->_s = tmp;
		s->_capacity = (s->_capacity + len) * STRING_GROWTH_FACTOR; // NOLINT
	}

	kmemcpy((address8) s->_s + s->size, (address8) cs, len);

	s->size += len;
}

void _str_append_str(string_t *self, const string_t *s2) // NOLINT
{
	_str_append_cs(self, s2->_s);
}

size_t str_size(string_t *s)
{
	if (!s)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	return s->size;
}

void _str_insert_c_at(string_t *self, size_t index, const char c) // NOLINT
{
	if (!self)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (!self->_s)
		THROW((ErrorInfo) {
				.code = STR_INVALID_STRING, .msg = get_err_msg(STR_INVALID_STRING), .fn = __func__, .line = __LINE__});
	if (index > self->size)
		THROW(((ErrorInfo) {
				.code = STR_INVALID_INDEX, .msg = get_err_msg(STR_INVALID_INDEX), .fn = __func__, .line = __LINE__}));

	if (self->_capacity == self->size)
		str_resize(self, self->_capacity * STRING_GROWTH_FACTOR);

	kmemmove((address8) self->_s + index + 1, (address8) self->_s + index, self->size - index);

	self->_s[index] = c;
	self->size++;
}

void _str_insert_cs_at(string_t *self, size_t index, const char *cs) // NOLINT
{
	if (!self)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (!self->_s)
		THROW((ErrorInfo) {
				.code = STR_INVALID_STRING, .msg = get_err_msg(STR_INVALID_STRING), .fn = __func__, .line = __LINE__});
	if (!cs)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (index > self->size)
		THROW((ErrorInfo) {
				.code = STR_INVALID_INDEX, .msg = get_err_msg(STR_INVALID_INDEX), .fn = __func__, .line = __LINE__});

	size_t cs_len = kstrlen(cs);

	if (self->_capacity <= (self->size + cs_len)) {
		str_resize(self,
				   (self->_capacity + cs_len) * STRING_GROWTH_FACTOR // NOLINT
		);
	}

	kmemmove((address8) self->_s + index + cs_len, (address8) self->_s + index, self->size - index + 1);

	kmemcpy((address8) self->_s + index, (address8) cs, cs_len);
	self->size += cs_len;
}

void _str_insert_str_at(string_t *self, size_t index, const string_t *other) // NOLINT
{
	_str_insert_cs_at(self, index, other->_s);
}

void str_resize(string_t *self, size_t new_capacity)
{
	if (!self)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (new_capacity < self->_capacity)
		THROW((ErrorInfo) {.code = STR_RESIZE_TOO_SMALL,
						   .msg = get_err_msg(STR_RESIZE_TOO_SMALL),
						   .fn = __func__,
						   .line = __LINE__});
	if (!self->_s)
		THROW((ErrorInfo) {
				.code = STR_INVALID_STRING, .msg = get_err_msg(STR_INVALID_STRING), .fn = __func__, .line = __LINE__});
	if (new_capacity == self->_capacity)
		return;

	void *tmp = krealloc_s(self->_s, (new_capacity)); // NOLINT

	self->_s = tmp;
	self->_capacity = (new_capacity); // NOLINT
}

char str_at(string_t *s, size_t i)
{
	if (!s)
		THROW((ErrorInfo) {.code = STR_INVALID_REFERENCE,
						   .msg = get_err_msg(STR_INVALID_REFERENCE),
						   .fn = __func__,
						   .line = __LINE__});
	if (i < s->size)
		return s->_s[i];
	THROW((((ErrorInfo) {
			.code = STR_INVALID_INDEX, .msg = get_err_msg(STR_INVALID_INDEX), .fn = __func__, .line = __LINE__})));
}

void str_destroy(string_t *self)
{
	string_t *s = self;
	kfree(s->_s);
	s->_s = NULL;
	s->size = 0;
	s->_capacity = 0;
}

void str_cleanup(void *s) { str_destroy((string_t *) s); }
