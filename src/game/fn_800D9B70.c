#include "game.h"

s32 memset();

void fn_800D9B70(void) {
    s32 size = 0x51BA0;
    memset(&lbl_803381B0->flagsA70, 0, size);
    memset((u32 *) ((u8 *)&lbl_802C6280), 0, 0x2964);
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x0)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x68)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x4)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x6C)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x8)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x70)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0xC)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x74)));
    memset((u32 *) lbl_803381B0->worldObjects, 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x78)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x14)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x7C)));
    memset((u32 *) lbl_803381B0->records18, 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x80)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x1C)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x84)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x20)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x88)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x24)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x8C)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x28)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x90)));
    memset((u32 *) &lbl_803381B0->pad1DD0[0x4A510], 0, 0xA);
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x2C)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x94)));
    memset((*(s32 *)((u8 *)lbl_803381B0 + 0x30)), 0, (*(s32 *)((u8 *)lbl_803381B0 + 0x98)));
}
