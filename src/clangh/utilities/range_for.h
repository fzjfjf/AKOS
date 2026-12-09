#pragma once

#include <stddef.h>

// --------------------------------------------------
// Helpers
// --------------------------------------------------

#define SIZE(x) (sizeof(x) / sizeof((x)[0]))

// --------------------------------------------------
// RANGE_FOR overloads
// --------------------------------------------------

// RANGE_FOR(container, i)
#define RANGE_FOR_2(cont, it) \
    for (size_t it = 0; it < (cont).size; it++)

// RANGE_FOR(from, to, i)
#define RANGE_FOR_3(from, to, it) \
    for (int it = (from); it < (to); it++)

// RANGE_FOR(from, to, step, i)
#define RANGE_FOR_4(from, to, step, it) \
    for (int it = (from); it < (to); it += (step))

// Argument-count dispatch
#define RANGE_FOR_GET(_1, _2, _3, _4, NAME, ...) NAME

#define RANGE_FOR(...) \
    RANGE_FOR_GET(__VA_ARGS__, RANGE_FOR_4, RANGE_FOR_3, RANGE_FOR_2)(__VA_ARGS__)

// --------------------------------------------------
// Reverse iteration
// --------------------------------------------------

// RANGE_FOR_REVERSE(container, i)
#define RANGE_FOR_REVERSE(cont, it) \
    for (size_t it = (cont).size; it-- > 0;)

// RANGE_FOR_REVERSE_ARRAY(array, i)
#define RANGE_FOR_REVERSE_ARRAY(arr, it) \
    for (size_t it = SIZE(arr); it-- > 0;)

// --------------------------------------------------
// Array iteration
// --------------------------------------------------

// RANGE_FOR_ARRAY(array, i)
#define RANGE_FOR_ARRAY(arr, it) \
    for (size_t it = 0; it < SIZE(arr); it++)

// --------------------------------------------------
// Iteration from index
// --------------------------------------------------

// RANGE_FOR_FROM(container, from, i)
#define RANGE_FOR_FROM(cont, from, it) \
    for (size_t it = (from); it < (cont).size; it++)

// RANGE_FOR_ARRAY_FROM(array, from, i)
#define RANGE_FOR_ARRAY_FROM(arr, from, it) \
    for (size_t it = (from); it < SIZE(arr); it++)

