#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8009F844(s32);
void fn_8018B2E8(s32, s32);
s32 fn_800A42C4(void *, u32, s32, s32, s32);

void fn_80136DBC(u8 *script)
{
    void *actor;
    switch (AT(u8, script, 0xCC)) {
    case 0:
        if (fn_8009F844(6)) {
            fn_8018B2E8(0x407, 160);
            AT(s16, script, 0xA0) = 180;
            AT(u8, script, 0xCC)++;
        }
        break;
    case 1:
        if (AT(s16, script, 0xA0) == 0)
            fn_8018B2E8(0x408, 300);
        if (--AT(s16, script, 0xA0) < 0 && AT(u8, script, 0x92) == 6) {
            AT(s16, script, 0xA0) = 120;
            AT(u8, script, 0xCC)++;
        }
        break;
    case 2:
        if (--AT(s16, script, 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 45, 0, 256, 15);
            AT(s16, script, 0xA0) = 90;
            AT(u8, script, 0xCC)++;
        }
        break;
    case 3:
        if (--AT(s16, script, 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor)
                fn_800A42C4(actor, 0x80000002, 0, 257, 15);
            AT(u32, lbl_803381B0, 0xC5C) |= 0x40000000;
            AT(u8, script, 0xCC)++;
        }
        break;
    }
}
