#include "game.h"
int fn_801A5AB4(void* object) {
    u8* p = *(u8**)((u8*)object + 0x84);
    int n = 0;
    if (!p) return 0;
    do {
        p = *(u8**)(p + 0x84);
        n = (s16)(n + 1);
    } while (p);
    return n;
}
