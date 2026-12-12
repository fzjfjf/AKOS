#pragma once

#include <stddef.h>
#include <stdint.h>

void keyboard_handler();
void keyboard_init();

__attribute__((deprecated)) size_t kinput_b(char *s);
char kgetchar_nb();
