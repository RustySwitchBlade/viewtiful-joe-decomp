#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x2D4 - 0x78];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7E7 - 0x2F0];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x7F0 - 0x7EC];
    f32 speed7F0;
    u8 pad7F4[0x10E4 - 0x7F4];
    u8 value10E4;
    u8 pad10E5[0x1100 - 0x10E5];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    u8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0x52484 - 0xA8C];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[]; /* held buttons */
extern u32 lbl_8026E958[]; /* pressed buttons */

void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_800FF638(Player *, s32);
s32 fn_800FFF8C(Player *);
s32 fn_80100D68(Player *);
s32 fn_80105D04(Player *);
s32 fn_8010AF28(Player *);

/*
 * Leaves the state through fn_800FE8C0/fn_800FE8D8 when button 0x100 is released or value10E4 is 0. Otherwise the
 * direction buttons set angle2EC and raise speed7F0 up to 8, it falls back towards 0, and a new press of 0x100 calls
 * fn_800FF638. If nothing did, the four handlers at the end run until one returns nonzero.
 */
void fn_8010B58C(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    if (!(lbl_8026E954[0] & 0x100) || e->value10E4 == 0) {
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            fn_800FE8C0(e, 1, 0xF);
        } else if (e->state7E7 != 0) {
            fn_800FE8D8(e, 1, 0xF, 0, 1);
        } else {
            fn_800FE8C0(e, 1, 0);
        }
        return;
    }
    if (lbl_8026E954[0] & 0x01010001) {
        e->angle2EC = 3.1415927f;
        e->speed7F0 += step * 0.8f;
        if (e->speed7F0 >= 8.0f) {
            e->speed7F0 = 8.0f;
        }
    } else if (lbl_8026E954[0] & 0x02020002) {
        e->angle2EC = 0.0f;
        e->speed7F0 += step * 0.8f;
        if (e->speed7F0 >= 8.0f) {
            e->speed7F0 = 8.0f;
        }
    }
    e->speed7F0 -= step * 0.2f;
    if (e->speed7F0 < 0.0f) {
        e->speed7F0 = 0.0f;
    }
    if ((lbl_8026E958[0] & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
        if (e->state7E7 == 0) {
            fn_800FF638(e, 0);
            return;
        }
        if ((e->value10E4 != 0 || lbl_803381B0->value160 == 8) &&
            (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7)) {
            fn_800FF638(e, 1);
            return;
        }
    }
    if (fn_800FFF8C(e) != 0) {
        return;
    }
    if (fn_80100D68(e) != 0) {
        return;
    }
    if (fn_80105D04(e) != 0) {
        return;
    }
    fn_8010AF28(e);
}
