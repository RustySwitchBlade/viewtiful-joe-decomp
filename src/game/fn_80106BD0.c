#include "types.h"
#include "game_math.h"

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x2D4 - 0x93];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x2FC - 0x2F0];
    u32 value2FC;
    u8 pad300[0x796 - 0x300];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10E4 - 0x7EC];
    u8 value10E4;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    u8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0xAA4 - 0xA8C];
    u32 flagsAA4;
} GameWork;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;
extern u32 lbl_8026E954[];

void fn_800FE8C0(Player *, s32, s32);
void fn_800FF638(Player *, s32);
s32 fn_80100D68(Player *);
void fn_80101DDC(Player *);

/*
 * Pad handler, built like fn_801064D4. It sets angle2EC from two pad masks. While state92 is at most 2, it goes to
 * state 3 when pad bit 0x800 is not held or flagsAA4 lacks 0x01000000. Otherwise, unless fn_80100D68 returns nonzero,
 * it picks the next action from the pressed and held bits.
 */
void fn_80106BD0(Player *e)
{
    if (lbl_8026E954[0] & 0x10001) {
        e->angle2EC = GAME_PI;
    } else if (lbl_8026E954[0] & 0x20002) {
        e->angle2EC = 0.0f;
    }
    if (e->state92 <= 2) {
        if (!(lbl_8026E940.held & 0x800) || !(lbl_803381B0->flagsAA4 & 0x01000000)) {
            e->state92 = 3;
            return;
        }
        if (fn_80100D68(e) != 0) {
            return;
        }
        if ((lbl_8026E940.pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
            if (e->state7E7 == 0) {
                if ((lbl_8026E940.held & 0x0C040004) && (e->value2FC & 0xFF000000) == 0x7F000000) {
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
                return;
            }
        }
        if (e->state7E7 == 0) {
            if ((lbl_8026E954[0] & 0x0C040004) && e->value796 != 0) {
                fn_800FE8C0(e, 1, 5);
                return;
            }
            if ((lbl_8026E954[0] & 0x03080008) && e->value796 != 0) {
                fn_80101DDC(e);
            }
        }
    }
}
