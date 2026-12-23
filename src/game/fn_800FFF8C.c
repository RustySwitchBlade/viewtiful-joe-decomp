#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x90 - 0x78];
    union {
        u32 word;
        u8 bytes[4];
    } state90;
    u8 pad94[0x2D4 - 0x94];
    f32 referenceY;
    u8 pad2D8[0x2FC - 0x2D8];
    u32 state2FC;
    u8 pad300[0x796 - 0x300];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10D2 - 0x7EC];
    u16 value10D2;
    u8 pad10D4[0x10D8 - 0x10D4];
    f32 value10D8;
    u8 pad10DC[0x10E4 - 0x10DC];
    u8 value10E4;
    u8 pad10E5[0x10EB - 0x10E5];
    u8 value10EB;
    f32 value10EC;
} Player;

typedef struct GameWork {
    u8 pad0[0xEC];
    u8 valueEC;
    u8 padED[0xF4 - 0xED];
    u32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xA70 - 0x161];
    u32 flagsA70;
    u8 padA74[0xA88 - 0xA74];
    u32 flagsA88;
    u8 padA8C[0xAA4 - 0xA8C];
    u32 flagsAA4;
    u8 padAA8[0x5244E - 0xAA8];
    u8 value5244E;
} GameWork;

/* Controller input words. */
typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800FE8C0(Player *, s32, s32);
void fn_800FF638(Player *, s32);
s32 fn_80100D68(Player *);
void fn_80101DDC(Player *);
s32 fn_80105D04(Player *);
s32 fn_8010AF28(Player *);

/*
 * Input 0x800, pressed, or held with flag 0x08000000 in flagsAA4 or with value5244E above 1: sets state 1 with
 * sub-state 3, 9 or 0x13 through fn_800FE8C0. Returns 1 if it did, otherwise 0.
 */
s32 fn_800FFF8C(Player *e)
{
    if ((lbl_8026E940.pressed & 0x800)
        || ((lbl_803381B0->flagsAA4 & 0x08000000) && (lbl_8026E940.held & 0x800))) {
        if ((lbl_8026E940.held & 0x0C040004) && e->state7E7 == 0) {
            if ((e->state90.word & 0xFFFF0000) == 0x01090000) {
                return 0;
            }
            if (!(e->transform.position.y > e->referenceY + 20.0f)) {
                e->value10EB = 0;
                e->value10EC = 0.0f;
                fn_800FE8C0(e, 1, 9);
                return 1;
            }
        }
        if (lbl_803381B0->value5244E > 1) {
            fn_800FE8C0(e, 1, 0x13);
            return 1;
        }
        if ((lbl_803381B0->flagsA70 & 0x08000010) != 0x08000000 && e->value10D8 <= 0.0f) {
            e->value10D2 = 0;
        }
        if (!((lbl_803381B0->flagsF4 & 0x200) && e->value10E4 != 0) && e->state7E7 != 0) {
            e->value10D2 = 0;
        }
        if (lbl_803381B0->valueEC != 0xFF) {
            if (e->state7E7 != 0) {
                if (e->value10D2 > lbl_803381B0->valueEC + 4) {
                    return 0;
                }
            } else if (e->value10D2 > lbl_803381B0->valueEC) {
                return 0;
            }
        }
        if (((lbl_803381B0->flagsF4 & 0x200) && e->value10E4 != 0) || e->state7E7 == 0) {
            if (lbl_803381B0->valueEC != 0 && e->value796 != 0) {
                fn_800FE8C0(e, 1, 3);
                return 1;
            }
        }
        if (e->state90.bytes[1] != 3) {
            if (!(lbl_8026E940.held & 0x400) || (lbl_8026E940.pressed & 0x800)) {
                fn_800FE8C0(e, 1, 3);
                return 1;
            }
        }
    }
    if ((lbl_8026E940.held & 0x800)
        || ((lbl_803381B0->flagsAA4 & 0x08000000) && (lbl_8026E940.held & 0x800))) {
        if (lbl_803381B0->value5244E > 1) {
            if ((lbl_8026E940.held & 0x0C040004) && e->state7E7 == 0
                && !(e->transform.position.y > e->referenceY + 20.0f)) {
                e->value10EB = 0;
                e->value10EC = 0.0f;
                fn_800FE8C0(e, 1, 9);
                return 1;
            }
            fn_800FE8C0(e, 1, 0x13);
            return 1;
        }
    }
    return 0;
}

/*
 * Runs four checks, each of which may set a new state. If none did, input 0x100 leads to sub-state 0xC or to
 * fn_800FF638; otherwise, with state7E7 at 0, held input leads to sub-state 5 or to fn_80101DDC.
 */
void fn_80100254(Player *e)
{
    if (fn_800FFF8C(e) != 0) {
        return;
    }
    if (fn_80100D68(e) != 0) {
        return;
    }
    if (fn_80105D04(e) != 0) {
        return;
    }
    if (fn_8010AF28(e) != 0) {
        return;
    }
    if ((lbl_8026E940.pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
        if (e->state7E7 == 0) {
            if ((lbl_8026E940.held & 0x0C040004) && (e->state2FC & 0xFF000000) == 0x7F000000) {
                e->referenceY = 0.0f;
                fn_800FE8C0(e, 1, 0xC);
                return;
            }
            fn_800FF638(e, 0);
            return;
        }
        if (e->value10E4 != 0 || lbl_803381B0->value160 == 8) {
            if (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7) {
                fn_800FF638(e, 1);
                return;
            }
        }
    }
    if (e->state7E7 == 0) {
        if ((lbl_8026E940.held & 0x0C040004) && e->value796 != 0) {
            fn_800FE8C0(e, 1, 5);
            return;
        }
        if ((lbl_8026E940.held & 0x03080008) && e->value796 != 0) {
            fn_80101DDC(e);
        }
    }
}
