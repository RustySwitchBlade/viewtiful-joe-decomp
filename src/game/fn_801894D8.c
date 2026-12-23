#include "game.h"

typedef struct Flags17C {
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 rest : 28;
} Flags17C;

s32 fn_80192A6C(void);

void fn_801894D8(s32 on) {
    GameEntity *player = &lbl_802C6280;
    Flags17C *flags;

    if (fn_80192A6C() != 0 || player->state94 == 4) {
        lbl_803381B0->flagsA8C &= ~0x800;
        return;
    }
    flags = (Flags17C *)&player->flags17C;
    if (on) {
        flags->b29 = 0;
        flags->b30 = 1;
        flags->b28 = 1;
        lbl_803381B0->flagsA8C |= 0x800;
    } else {
        flags->b28 = 0;
        flags->b29 = 1;
        flags->b30 = 0;
        lbl_803381B0->flagsA8C &= ~0x800;
    }
}
