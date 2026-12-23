#include "game.h"
u32 fn_80009080(u32* data, int len) {
    u32 check = 0x20030528;
    int i;
    for (i = 0; i < len / 4; i++) check ^= data[i];
    return check;
}
