#include "arena.h"

ptrdiff_t arena_avail(arena_t *a)
{
    return a->end - a->start;
}

void *arena_alloc(arena_t *a, size_t objsize, size_t align, size_t count)
{
    ptrdiff_t avail = arena_avail(a);
    ptrdiff_t padding = -(uintptr_t)a->start & (align - 1);
    if (count > (avail - padding) / objsize) {
        trap("oom");
    }
    size_t total = objsize * count;
    uint8_t *r = __builtin_memset(&a->start[padding], 0, total);
    a->start += padding + total;
    return r;
}
