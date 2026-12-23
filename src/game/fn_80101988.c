#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x2D4 - 0x78];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x2FC - 0x2F0];
    u32 flags2FC;
    u8 pad300[0x7E7 - 0x300];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10E4 - 0x7EC];
    u8 value10E4;
    u8 pad10E5[0x10EB - 0x10E5];
    u8 value10EB;
    f32 value10EC;
} Player;

typedef struct GameWork {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xA88 - 0x161];
    s32 flagsA88;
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

/*
 * Sets angle2EC from the held bits, then picks the next state with fn_800FE8C0 or fn_800FF638 from the height
 * above referenceY, the pressed bits 0x800, 0x400 and 0x100, and whether any of the held bits 0x0C040004 is set.
 */
void fn_80101988(Player *e)
{
    if (lbl_803381B0->flagsA88 < 0) {
        if (lbl_8026E940.held & 0x10001) {
            e->angle2EC = 3.1415927f;
        } else if (lbl_8026E940.held & 0x20002) {
            e->angle2EC = 0.0f;
        }
    }
    if (lbl_8026E940.held & 0x04000000) {
        e->angle2EC = 3.1415927f;
    } else if (lbl_8026E940.held & 0x08000000) {
        e->angle2EC = 0.0f;
    }
    if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
        fn_800FE8C0(e, 1, 0xF);
        return;
    }
    if ((lbl_8026E940.pressed & 0x800) && e->state7E7 == 0 && !(e->transform.position.y > e->referenceY + 20.0f)) {
        e->value10EB = 0;
        e->value10EC = 0.0f;
        fn_800FE8C0(e, 1, 9);
        return;
    }
    if ((lbl_8026E940.pressed & 0x400) && e->state7E7 == 0 && !(e->transform.position.y > e->referenceY + 20.0f)) {
        if ((lbl_803381B0->flagsF4 & 0x10) && e->value10E4 != 0) {
            fn_800FE8C0(e, 1, 0xA);
            return;
        }
        fn_800FE8C0(e, 1, 7);
        return;
    }
    if (lbl_803381B0->flagsA88 >= 0) {
        if ((lbl_8026E940.pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
            if (e->state7E7 == 0) {
                if ((lbl_8026E940.held & 0x0C040004) && (e->flags2FC & 0xFF000000) == 0x7F000000) {
                    e->referenceY = 0.0f;
                    fn_800FE8C0(e, 1, 0xC);
                    return;
                }
                fn_800FF638(e, 0);
                return;
            }
            if ((e->value10E4 != 0 || lbl_803381B0->value160 == 8)
                && (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7)) {
                fn_800FF638(e, 1);
                return;
            }
        }
        if (!(lbl_8026E940.held & 0x0C040004)) {
            fn_800FE8C0(e, 1, 0);
        }
    }
}
