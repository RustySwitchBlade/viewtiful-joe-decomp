#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8009F844(s32);
void fn_8018B2E8(s32, s32);
s32 fn_800A42C4(void *, s32, s32, s32, s32);

void fn_8012DC84(u8 *script)
{
    void *actor;

    switch (AT(u8, script, 0xCC)) {
    case 0:
        if (fn_8009F844(6) != NULL) {
            fn_8018B2E8(0x400, 0x1A4);
            AT(s16, script, 0xA0) = 0x1A4;
            AT(u8, script, 0xCC)++;
        }
        break;
    case 1:
        if (--AT(s16, script, 0xA0) < 0 && AT(u8, script, 0x92) == 6) {
            fn_8018B2E8(0x401, 0xF0);
            AT(s16, script, 0xA0) = 0xF0;
            AT(u8, script, 0xCC)++;
        }
        break;
    case 2:
        AT(u8, script, 0xCC)++;
        break;
    case 3:
        if (--AT(s16, script, 0xA0) < 0) {
            fn_8018B2E8(0x42C, 0xF0);
            actor = fn_8009F844(6);
            if (actor != NULL) {
                fn_800A42C4(actor, 0x2D, 0, 0x100, 0xF);
            }
            AT(s16, script, 0xA0) = 0x5A;
            AT(u8, script, 0xCC)++;
        }
        break;
    case 4:
        if (--AT(s16, script, 0xA0) < 0) {
            actor = fn_8009F844(6);
            if (actor != NULL) {
                fn_800A42C4(actor, 0x80000002, 0, 0x101, 0xF);
            }
            AT(u32, lbl_803381B0, 0xC5C) |= 0x20000000;
            AT(u8, script, 0xCC)++;
        }
        break;
    }
}
