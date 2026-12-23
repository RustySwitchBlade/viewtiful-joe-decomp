#include "movie_memory.h"

void qsort(void* base, u32 count, u32 size, int (*compare)(const void*, const void*));
void OSPanic(const char* file, int line, const char* format, ...);
extern const char lbl_80202104[];

void fn_800E8F20(MovieHeap* heap, void* pointer) {
    u32 i;
    MovieHeapRange* range = (MovieHeapRange*)((u32)heap->end - heap->allocationCount * 8);
    for (i = 0; i < heap->allocationCount; i++, range++) {
        if (range->start == pointer) break;
    }
    if (i == heap->allocationCount) {
        OSPanic(lbl_80202104, 0xB4, "MmFree() : error!\n");
    }
    heap->usedBytes = heap->usedBytes - (range->end - range->start) - 8;
    range->start = 0;
    range->end = 0;
    qsort((MovieHeapRange*)((u32)heap->end - heap->allocationCount * 8), heap->allocationCount, 8, fn_800E900C);
    heap->allocationCount--;
}
