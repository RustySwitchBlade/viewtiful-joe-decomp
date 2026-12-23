#include "game.h"
extern void* lbl_80338100;
void fn_80009384(int a);
int fn_800092BC(int a, int b) {
    fn_80009384(5);
    if (b == 1) {
        u8* p = lbl_80338100;
        s32 n = *(s32*)(p + 0x10) + 1;
        *(u32*)(p + 0x10) = n;
        if (n <= 0x1D) return 1;
    }
    return 0;
}
