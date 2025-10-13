#pragma once

#include <stdint.h>
#include <stddef.h>
#include "std.h"

typedef struct arena_t {
    uint8_t *start;
    uint8_t *end;
} arena_t;

void *arena_alloc(arena_t *a, size_t objsize, size_t align, size_t count);

#ifndef alloc
    #define alloc(a, t, n) arena_alloc((a), sizeof(t), _Alignof(t), (n))
#endif

ptrdiff_t arena_avail(arena_t *a);
