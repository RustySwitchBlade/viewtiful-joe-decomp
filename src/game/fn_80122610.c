#include "game.h"
extern u8 lbl_802D95C0[];
extern volatile s32 __OSCurrHeap;
void* OSAllocFromHeap(s32 heap, u32 size);
void* fn_80122610(u32 size) {
    u8* p = lbl_802D95C0;
    *(u32*)(p + 0x5C) += size;
    return OSAllocFromHeap(__OSCurrHeap, size);
}
