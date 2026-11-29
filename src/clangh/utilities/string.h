//
// Created by abdurrahman on 11/29/26.
//

#pragma once

typedef struct {
	char *data;
	size_t length;
	size_t capacity;
} string_t;

string_t str_init();
void str_append_c(string_t *s, char c);
void str_append_cs(string_t *s, char *cs);
void str_append_str(string_t *s, string_t *s2);
void str_destroy(string_t *s);
size_t str_size(string_t *s);
char str_at(string_t *s, size_t i);