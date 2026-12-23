#include "movie_memory.h"

void OSPanic(const char* file, int line, const char* format, ...);
extern const char lbl_80202104[];

int fn_800E900C(const void* first, const void* second) {
    const MovieHeapRange* a = first;
    const MovieHeapRange* b = second;
    int result;
    if (a->start > b->start) { result = 1; goto done; }
    if (a->start >= b->start) { OSPanic(lbl_80202104, 0xD4, "MmAllocCmp() : error!\n"); result = 0; goto done; }
    result = -1;
done:
    return result;
}
