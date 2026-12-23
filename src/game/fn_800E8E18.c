#include "game.h"

typedef struct Range {
    u32 start;
    u32 end;
} Range;

typedef struct Arena {
    u32 count;
    u32 used;
    u32 base;
    Range *top;
} Arena;

void qsort(void *base, u32 count, u32 size, int (*compare)(const void *, const void *));
int fn_800E900C(const void *, const void *);

u32 fn_800E8E18(Arena *arena, u32 size)
{
    Range *range;
    u32 address;
    u32 end;
    u32 i;

    size = (size + 31) & ~31;
    address = arena->base;
    range = arena->top - arena->count;
    end = address + size;
    for (i = 0; i < arena->count; i++, range++) {
        if (range->start >= end) {
            break;
        }
        if (address < range->end) {
            address = range->end;
        } else {
            break;
        }
        /* The do/while (0) puts loop notes around this statement, and gcc
           2.95's scheduler does not move instructions across loop notes, so
           end is computed before i++ at the loop top as in the original. */
        do {
            end = address + size;
        } while (0);
    }
    range = (Range *)((u32)arena->top - (arena->count + 1) * 8);
    if (end > (u32)range) {
        return 0;
    }
    range->end = end;
    range->start = address;
    arena->used = arena->used + size + 8;
    arena->count++;
    qsort(range, arena->count, 8, fn_800E900C);
    return address;
}
