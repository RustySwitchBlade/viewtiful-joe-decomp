#include "game.h"

int fn_80123F70(void* p) {
    s8 v = *(s8*)((u8*)p + 0xE);
    if (v >= 0) return v;
    return 0x7F;
}
