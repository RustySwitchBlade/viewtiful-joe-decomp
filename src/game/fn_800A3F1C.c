#include "game.h"
int fn_800A3F1C(void* e, f32 value, int limit) {
    *(f32*)((u8*)e + 0x1268) = value;
    *(u16*)((u8*)e + 0x126C) += 1;
    return (s16)*(u16*)((u8*)e + 0x126C) >= limit;
}
