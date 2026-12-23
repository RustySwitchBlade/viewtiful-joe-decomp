#include "game.h"
extern void* lbl_80338100;
int fn_80009050(void) {
    u8* p = *(u8**)((u8*)lbl_80338100 + 0x60);
    if (*(s32*)(p + 0x30) == -1 || *(s32*)(p + 0x38) == -1) return 0;
    return 1;
}
