#ifndef GAME_MOVIE_MEMORY_H
#define GAME_MOVIE_MEMORY_H
#include "types.h"

typedef struct MovieHeapRange {
    u8* start;
    u8* end;
} MovieHeapRange;

typedef struct MovieHeap {
    u32 allocationCount;
    u32 usedBytes;
    u8* begin;
    u8* end;
} MovieHeap;
extern MovieHeap* lbl_803381E4;
void fn_800E8CF0(MovieHeap* heap, void* end);
void fn_800E8D88(MovieHeap* heap, void* end);
void* fn_800E8E18(MovieHeap* heap, u32 size);
void fn_800E8F20(MovieHeap* heap, void* pointer);
int fn_800E900C(const void* first, const void* second);
void* fn_800E8D38(u32 size);
void fn_800E8D60(void* pointer);
#endif
