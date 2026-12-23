#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x2D4 - 0x78];
    f32 referenceY;
    u8 pad2D8[0x2FC - 0x2D8];
    u32 state2FC;
    u8 pad300[0x796 - 0x300];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10E4 - 0x7EC];
    u8 value10E4;
    u8 pad10E5[0x10EB - 0x10E5];
    u8 value10EB;
    f32 value10EC;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0xAA4 - 0xA8C];
    u32 flagsAA4;
} GameWork;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800FE8C0(Player *, int, int);
void fn_800FF638(Player *, s32);
s32 fn_800FFF8C(Player *);
s32 fn_80100D68(Player *);
s32 fn_80105D04(Player *);
s32 fn_8010AF28(Player *);

/*
 * Handles the pad words. Button 0x100 goes to fn_800FF638 or fn_800FE8C0. Once value796 is set, button 0x800 with one
 * of 0x0C040004 held can set rotation.y, if value10EC is above 0, state7E7 is 0, the height is at most 20 above
 * referenceY and bit 0x80 of value10EB is clear. If value10EB then has the bit for the side faced, sets bit 0x80 and
 * calls fn_800FE8C0 with 9.
 */
void fn_801029F8(Player *e)
{
    if (!(lbl_803381B0->flagsAA4 & 0x08000000)) {
        if (fn_80100D68(e) != 0) {
            return;
        }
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
            }
        }
    }
    if (e->value796 != 0) {
        if (fn_80100D68(e) != 0) {
            return;
        }
        if ((lbl_8026E940.held & 0x800) && e->value10EC > 0.0f && (lbl_8026E940.held & 0x0C040004)
            && e->state7E7 == 0 && !(e->transform.position.y > e->referenceY + 20.0f) && !(e->value10EB & 0x80)) {
            if (lbl_8026E940.held & 0x04010000) {
                e->transform.rotation.y = 3.1415927f;
            } else if (lbl_8026E940.held & 0x08020000) {
                e->transform.rotation.y = 0.0f;
            }
            if (e->transform.rotation.y < 1.5707964f) {
                if (e->value10EB & 2) {
                    e->value10EB |= 0x80;
                    fn_800FE8C0(e, 1, 9);
                    return;
                }
            } else {
                if (e->value10EB & 1) {
                    e->value10EB |= 0x80;
                    fn_800FE8C0(e, 1, 9);
                    return;
                }
            }
        }
        if (fn_800FFF8C(e) != 0) {
            return;
        }
        if (fn_80105D04(e) != 0) {
            return;
        }
        fn_8010AF28(e);
    }
}
