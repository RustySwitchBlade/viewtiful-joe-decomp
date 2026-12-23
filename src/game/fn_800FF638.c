#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x2EC - 0x78];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x10D2 - 0x7F4];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[0x10E4 - 0x10D6];
    u8 value10E4;
    u8 pad10E5[0x10FE - 0x10E5];
    s16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0x5244E - 0xA8C];
    u8 value5244E;
    u8 pad5244F[0x52484 - 0x5244F];
    f32 value52484;
} GameWork;

/* Controller input words. */
typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800F9D48(Player *);
void fn_800FE8C0(Player *, s32, s32);
s32 fn_800FFF8C(Player *);
s32 fn_80100D68(Player *);
s32 fn_80105D04(Player *);
s32 fn_8010AF28(Player *);

/*
 * Sets state 1 through fn_800FE8C0: sub-state 2 with value7EC and speed7F0 worked out from value10FE, sub-state 0x20
 * with both at zero, or, on one combination of flags, sub-state 0xD. set200 scales value7EC by 0.98 and sets flag 0x200.
 */
void fn_800FF638(Player *e, s32 set200)
{
    u32 flags = e->flags7E8;

    if (lbl_803381B0->value5244E > 2 && (lbl_803381B0->flagsF4 & 0x20)
        && (!(flags & 0x200) || lbl_803381B0->value160 != 7)) {
        e->flags7E8 = flags | 0x300;
        fn_800F9D48(e);
        fn_800FE8C0(e, 1, 0xD);
        return;
    }
    e->value10D2 = 0;
    e->value10D4 = 0;
    e->value7EC = 17.0f;
    e->value7EC += e->value10FE * 1.2f;
    if (e->flags7A8 & 2) {
        e->value7EC *= 1.2f;
    }
    if (lbl_803381B0->value160 == 7 && e->value10E4 != 0) {
        e->value7EC *= 1.35f;
    }
    if (e->state7E7 != 2) {
        e->state7E7 = 1;
    }
    if (e->value10FE != 0) {
        e->speed7F0 = e->value10FE * 1.5f + 6.6f;
    }
    e->flags7E8 = 0x80000100;
    if (flags & 0x200) {
        e->flags7E8 = 0x80000300;
    }
    if (lbl_8026E940.held & 0x03030003) {
        e->flags7E8 |= 1;
    }
    if (e->angle2EC <= 0.00000011920929f) {
        e->flags7E8 |= 0x02000000;
    } else {
        e->flags7E8 |= 0x01000000;
    }
    if (set200) {
        e->value7EC *= 0.98f;
        e->flags7E8 |= 0x200;
    }
    if ((e->flags7E8 & 0x200) && lbl_803381B0->value160 == 7) {
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        fn_800FE8C0(e, 1, 0x20);
        return;
    }
    fn_800FE8C0(e, 1, 2);
}

/*
 * Adjusts speed7F0 (and angle2EC while value10FE is zero) from held input, then input 0x100 may leave through
 * fn_800FF638; otherwise four checks, each of which may set a state itself.
 */
void fn_800FF894(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    if (e->value10FE == 0) {
        if (lbl_8026E940.held & 0x01010001) {
            e->angle2EC = 3.1415927f;
            e->speed7F0 = step * 0.8f;
            if (e->flags7E8 & 0x01000000) {
                if (e->flags7E8 & 1) {
                    e->speed7F0 = step * 5.5f;
                }
            }
        } else if (lbl_8026E940.held & 0x02020002) {
            e->angle2EC = 0.0f;
            e->speed7F0 = step * 0.8f;
            if (e->flags7E8 & 0x02000000) {
                if (e->flags7E8 & 1) {
                    e->speed7F0 = step * 5.5f;
                }
            }
        }
    } else {
        if (lbl_8026E940.held & 0x01010001) {
            if (e->flags7E8 & 0x02000000) {
                e->speed7F0 -= 0.2f;
            }
        } else if (lbl_8026E940.held & 0x02020002) {
            if (e->flags7E8 & 0x01000000) {
                e->speed7F0 -= step * 0.2f;
            }
        }
        if (e->speed7F0 < 0.0f) {
            e->speed7F0 = 0.0f;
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
                return;
            }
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
