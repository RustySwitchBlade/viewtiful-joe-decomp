#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x91 - 0x78];
    u8 state91;
    u8 state92;
    u8 pad93[0x2D4 - 0x93];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x2FC - 0x2F0];
    u32 flags2FC;
    u8 pad300[0x796 - 0x300];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10D4 - 0x7EC];
    u16 value10D4;
    u8 pad10D6[2];
    f32 value10D8;
    u8 pad10DC[0x10E4 - 0x10DC];
    u8 value10E4;
    u8 pad10E5[0x10E8 - 0x10E5];
    u8 value10E8;
    u8 pad10E9[0x10EB - 0x10E9];
    u8 value10EB;
    f32 value10EC;
} Player;

typedef struct GameWork {
    u8 pad0[0xED];
    u8 valueED;
    u8 padEE[0xF4 - 0xEE];
    u32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xA70 - 0x161];
    u32 flagsA70;
    u8 padA74[0xA88 - 0xA74];
    s32 flagsA88;
    u8 padA8C[0xAA4 - 0xA8C];
    u32 flagsAA4;
    u8 padAA8[0x5244E - 0xAA8];
    u8 value5244E;
} GameWork;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940[];
extern u32 lbl_8026E954[];

void fn_800FE8C0(Player *, int, int);
void fn_800FF638(Player *, s32);
s32 fn_800FFF8C(Player *);
void fn_80101DDC(Player *);

/*
 * Reads the pad words at lbl_8026E940 (lbl_8026E954 is its `held` word, which the original also addresses
 * directly) and picks the next state with fn_800FE8C0, fn_800FF638 or fn_80101DDC. Does nothing more than
 * set angle2EC when fn_800FFF8C returns nonzero.
 */
void fn_80102F20(Player *e)
{
    if (lbl_8026E954[0] & 0x04010001) {
        e->angle2EC = 3.1415927f;
    } else if (lbl_8026E954[0] & 0x08020002) {
        e->angle2EC = 0.0f;
    }
    if (fn_800FFF8C(e) != 0) {
        return;
    }
    if (e->state92 > 1) {
        if (lbl_8026E954[0] & 0x400) {
            e->value10E8 = 1;
        } else {
            e->value10E8 = 0;
        }
    }
    if (e->state92 == 5) {
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            fn_800FE8C0(e, 1, 0xF);
            return;
        }
        if (e->value796 == 0 && (lbl_8026E940[0].pressed & 0x400) && (lbl_8026E940[0].held & 0x0C040004) && e->state7E7 == 0 &&
            !(e->transform.position.y > e->referenceY + 20.0f)) {
            if ((lbl_803381B0->flagsF4 & 0x10) && e->value10E4 != 0) {
                fn_800FE8C0(e, 1, 0xA);
                return;
            }
            fn_800FE8C0(e, 1, 7);
            return;
        }
        if (e->state7E7 == 0 && (lbl_8026E954[0] & 0x03080008) && e->value796 != 0) {
            fn_80101DDC(e);
            return;
        }
    }
    if (lbl_803381B0->flagsA88 >= 0) {
        if ((lbl_8026E940[0].pressed & 0x800) && (lbl_8026E940[0].held & 0x0C040004) && e->state7E7 == 0 &&
            !(e->transform.position.y > e->referenceY + 20.0f)) {
            e->value10EB = 0;
            e->value10EC = 0.0f;
            fn_800FE8C0(e, 1, 9);
            return;
        }
        if ((lbl_8026E940[0].pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
            if (e->state7E7 == 0) {
                if ((lbl_8026E940[0].held & 0x0C040004) && (e->flags2FC & 0xFF000000) == 0x7F000000) {
                    e->referenceY = 0.0f;
                    fn_800FE8C0(e, 1, 0xC);
                    return;
                }
                fn_800FF638(e, 0);
                return;
            }
            if ((e->value10E4 != 0 || lbl_803381B0->value160 == 8) &&
                (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7)) {
                fn_800FF638(e, 1);
            }
        }
    }
    if (e->value796 == 0) {
        return;
    }
    if (!(lbl_8026E940[0].pressed & 0x400) && (!(lbl_803381B0->flagsAA4 & 0x08000000) || !(lbl_8026E940[0].held & 0x400))) {
        return;
    }
    if ((lbl_8026E940[0].held & 0x0C040004) && e->state7E7 == 0 && !(e->transform.position.y > e->referenceY + 20.0f)) {
        return;
    }
    if (lbl_803381B0->value5244E > 1) {
        fn_800FE8C0(e, 1, 0x18);
        return;
    }
    if ((lbl_803381B0->flagsA70 & 0x08000010) != 0x08000000 && e->value10D8 <= 0.0f) {
        e->value10D4 = 0;
    }
    if ((!(lbl_803381B0->flagsF4 & 0x200) || e->value10E4 == 0) && e->state7E7 != 0) {
        e->value10D4 = 0;
    }
    if (lbl_803381B0->valueED != 0xFF) {
        if (e->state7E7 != 0) {
            if (e->value10D4 > lbl_803381B0->valueED + 4) {
                return;
            }
        } else if (e->value10D4 > lbl_803381B0->valueED) {
            return;
        }
    }
    if ((((lbl_803381B0->flagsF4 & 0x200) && e->value10E4 != 0) || e->state7E7 == 0) &&
        lbl_803381B0->valueED != 0 && e->value796 != 0) {
        fn_800FE8C0(e, 1, 4);
        return;
    }
    if (e->state91 != 4) {
        if (!(lbl_8026E940[0].held & 0x800) || (lbl_8026E940[0].pressed & 0x400)) {
            fn_800FE8C0(e, 1, 4);
        }
    }
}
