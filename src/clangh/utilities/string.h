//
// Created by abdurrahman on 11/29/26.
//

#pragma once

typedef struct {
	char *_s;
	size_t size;
	size_t _capacity;
} string_t;


void str_destroy(string_t *s); // Standard destroy
void str_cleanup(void *s); // Use with exception register mechanism
size_t str_size(string_t *s);
char str_at(string_t *s, size_t i);
void str_resize(string_t *self, size_t new_capacity);

// Should not be used, these are functions for str_append macro
void _str_append_c(string_t *s, const char); // NOLINT, Use str_append macro
void _str_append_cs(string_t *s, const char *); // NOLINT, Use str_append macro
void _str_append_str(string_t *s, const string_t *); // NOLINT, Use str_append macro

#define str_append(self, x)                                                                                            \
	_Generic((x),                                                                                                      \
			char: _str_append_c,                                                                                       \
			int: _str_append_c,                                                                                        \
			char *: _str_append_cs,                                                                                    \
			const char *: _str_append_cs,                                                                              \
			string_t *: _str_append_str,                                                                               \
			const string_t *: _str_append_str)((self), (x))

// Should not be used, these are functions for str_insert_at macro
void _str_insert_c_at(string_t *self, size_t index, const char c); // NOLINT, Use str_insert macro
void _str_insert_cs_at(string_t *self, size_t index, const char *cs); // NOLINT, Use str_insert macro
void _str_insert_str_at(string_t *self, size_t index, const string_t *other); // NOLINT, Use str_insert macro

#define str_insert_at(self, idx, x)                                                                                    \
	_Generic((x),                                                                                                      \
			char: _str_insert_c_at,                                                                                    \
			int: _str_insert_c_at,                                                                                     \
			char *: _str_insert_cs_at,                                                                                 \
			const char *: _str_insert_cs_at,                                                                           \
			string_t *: _str_insert_str_at,                                                                            \
			const string_t *: _str_insert_str_at)((self), (idx), (x))

// Should not be used, there are functions for str_init macro
string_t str_init_with_capacity(size_t starting_capacity);
string_t str_init_from_charp(const char *cs);
string_t str_init_from_other_str(const string_t *self);

#define str_init(x)                                                                                                    \
	_Generic((x),                                                                                                      \
			int: str_init_with_capacity,                                                                               \
			long: str_init_with_capacity,                                                                              \
			unsigned int: str_init_with_capacity,                                                                      \
			unsigned long: str_init_with_capacity,                                                                     \
			char *: str_init_from_charp,                                                                               \
			const char *: str_init_from_charp,                                                                         \
			string_t *: str_init_from_other_str,                                                                       \
			const string_t *: str_init_from_other_str)((x))

// uses gcc attribute cleanup
// #define auto_cleanup(name) string_t name __attribute__((cleanup(str_destroy))) = {0}
