/* Adapted from zeldaret/tww (src/dolphin/os/OSArena.c). OSAllocFromArenaLo is
   omitted: this game never calls it, so its linker dropped it from the DOL. */
#include "types.h"

static void* __OSArenaHi;

void* OSGetArenaHi(void) {
    return __OSArenaHi;
}

static void* __OSArenaLo = (void*)0xFFFFFFFF;

void* OSGetArenaLo(void) {
    return __OSArenaLo;
}

void OSSetArenaHi(void* hi) {
    __OSArenaHi = hi;
}

void OSSetArenaLo(void* lo) {
    __OSArenaLo = lo;
}
