#include "game.h"
int fn_800C3358(void* e, u32 v) {
    return *(u16*)((u8*)e + 0x222) == (v & 0x7FFF);
}
