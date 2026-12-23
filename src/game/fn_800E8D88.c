#include "movie_memory.h"

void OSPanic(const char* file, int line, const char* format, ...);
extern const char lbl_80202104[];

void fn_800E8D88(MovieHeap* heap, void* end) {
    if ((u32)heap & 31) {
        OSPanic(lbl_80202104, 0x63, "MmAllocInit() : heap top error!\n");
    }
    if ((u32)end & 31) {
        OSPanic(lbl_80202104, 0x64, "MmAllocInit() : heap end error!\n");
    }
    heap->allocationCount = 0;
    heap->begin = (u8*)heap + 0x20;
    heap->end = end;
    heap->usedBytes = 0x20;
}
