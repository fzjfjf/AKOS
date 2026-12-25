#pragma once

#include <stddef.h>
#include <stdint.h>

#define ARROW_UP		0x80
#define ARROW_DOWN		0x81
#define ARROW_RIGHT		0x82
#define ARROW_LEFT		0x83

void keyboard_handler();
void keyboard_init();

__attribute__((deprecated)) size_t kinput_b(char *s);
char kgetchar_nb();
