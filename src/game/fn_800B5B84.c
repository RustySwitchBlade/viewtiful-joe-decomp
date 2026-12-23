#include "game.h"

s32 fn_800B5B84(void *e) {
    u32 type = *(u32 *)((u8 *)e + 0x90) & 0xFFFF0000;
    register u8 *node asm("r10") = *(u8 **)((u8 *)lbl_803381B0 + 0xC78);
    if (type == 0x01040000 || type == 0x01090000) return 1;
    while (node != 0) {
        u8 state = node[0x94];
        if (state == 0xA0) {
            u8 subtype = node[0x95];
            if ((u32)(subtype - 4) <= 3 && (*(u32 *)(node + 0x8C) & 1)) return 1;
        }
        node = *(u8 **)(node + 0x784);
    }
    return 0;
}
