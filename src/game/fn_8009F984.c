#include "game.h"

extern u8 lbl_8021CFC8[];
s32 fn_8018AFE0(void *);
s32 fn_8018B868(void *);
void fn_8009FBC0(void *);
s32 fn_8009FCA0(void *, s32);

void fn_8009F984(void) {
    u8 *game = (u8 *)lbl_803381B0;
    u8 *dispatch0;
    register u8 *dispatch4 asm("r29");
    u8 *entry = (u8 *)*(u32 *)((u8 *)lbl_803381B0 + 4);

    if ((u32)entry < *(u32 *)((u8 *)lbl_803381B0 + 4) +
        *(u32 *)((u8 *)lbl_803381B0 + 0x38) * 0x1270) {
        dispatch0 = lbl_8021CFC8;
        dispatch4 = lbl_8021CFC8 + 4;
        do {
        if ((*(u32 *)(entry + 0x8c) & 3) == 3 &&
            fn_8009FCA0(entry, 2) == 0 &&
            fn_8018AFE0(entry) == 0) {
            fn_8018B868(entry);
            fn_8009FBC0(entry);
            if (entry[0x90] != 6 || (*(u32 *)(entry + 0x178) & 0x10000) != 0) {
                ((void (*)(void *))*(u32 *)(dispatch4 + entry[0x9a] * 8))(entry);
            }
            ((void (*)(void *))*(u32 *)(dispatch0 + entry[0x9a] * 8))(entry);
            if (*(u32 *)(entry + 0x8c) & 1) {
                entry[0xfa8] = entry[0x90];
                entry[0xfa9] = entry[0x91];
                entry[0xfaa] = entry[0x92];
                entry[0xfab] = entry[0x93];
                if (*(u32 *)(entry + 0x8c) & 0x40000000) {
                    *(u32 *)(entry + 0x2c4) |= 0x00020000;
                }
                if ((s32)*(u32 *)(entry + 0x8c) < 0) {
                    *(u32 *)(entry + 0x2c4) |= 0x00040000;
                }
            }
        }
        entry += 0x1270;
        } while ((u32)entry < *(u32 *)((u8 *)lbl_803381B0 + 4) +
                 *(u32 *)((u8 *)lbl_803381B0 + 0x38) * 0x1270);
    }

    if (*(u32 *)((u8 *)lbl_803381B0 + 0xa8c) & 0x00100000) {
        *(u32 *)((u8 *)lbl_803381B0 + 0xa98) &= ~0x01000000;
    }
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xa8c) & 0x00200000) {
        *(u32 *)((u8 *)lbl_803381B0 + 0xa98) &= ~0x00400000;
    }
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xa8c) & 0x00400000) {
        *(u32 *)((u8 *)lbl_803381B0 + 0xa98) &= ~0x00800000;
    }
}
