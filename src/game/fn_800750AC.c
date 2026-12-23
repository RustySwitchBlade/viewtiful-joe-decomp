#include "game.h"
void fn_800FE8C0(void* e, int a, int b);
void fn_800750AC(void* e) {
    u8* p = (u8*)e + 0x5E8;
    if (*(u8*)((u8*)e + 0x94) == 0x35 && *(s16*)(p + 0x102) > 0)
        fn_800FE8C0(e, 3, 0);
}
