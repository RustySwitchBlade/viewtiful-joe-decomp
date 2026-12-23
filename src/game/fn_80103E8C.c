#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x2EC - 0x93];
    f32 angle2EC;
    u8 pad2F0[0x7E7 - 0x2F0];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x10E4 - 0x7F4];
    u8 value10E4;
    u8 pad10E5[0x1100 - 0x10E5];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0x52484 - 0xA8C];
    f32 value52484;
} GameWork;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800FF638(Player *, s32);
s32 fn_800FFF8C(Player *);
s32 fn_80100D68(Player *);
s32 fn_80105D04(Player *);
s32 fn_8010AF28(Player *);

/*
 * Runs once state92 is past 1 and none of four checks takes over: sets angle2EC and speed7F0 from the held buttons and
 * passes button 0x100 to fn_800FF638.
 */
void fn_80103E8C(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    if (e->state92 <= 1) {
        return;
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
    if (fn_8010AF28(e) != 0) {
        return;
    }
    if (lbl_8026E940.held & 0x10001) {
        e->angle2EC = 3.1415927f;
        e->speed7F0 = step * 0.8f;
        if (e->flags7E8 & 0x01000000) {
            if (e->flags7E8 & 1) {
                e->speed7F0 = step * 5.0f;
            }
        }
    } else if (lbl_8026E940.held & 0x20002) {
        e->angle2EC = 0.0f;
        e->speed7F0 = step * 0.8f;
        if (e->flags7E8 & 0x02000000) {
            if (e->flags7E8 & 1) {
                e->speed7F0 = step * 5.0f;
            }
        }
    }
    if ((lbl_8026E940.pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
        if (e->state7E7 == 0) {
            fn_800FF638(e, 0);
            return;
        }
        if (e->value10E4 != 0 || lbl_803381B0->value160 == 8) {
            if (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7) {
                fn_800FF638(e, 1);
            }
        }
    }
}
