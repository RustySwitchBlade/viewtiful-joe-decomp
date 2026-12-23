#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x2AC - 0x93];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0x2D4 - 0x2C0];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7EC - 0x797];
    f32 value7EC;
    u8 pad7F0[0x10FC - 0x7F0];
    s16 value10FC;
    s16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xAA4];
    u32 flagsAA4;
    u8 padAA8[0x52484 - 0xAA8];
    f32 value52484;
    u8 pad52488[0x524AC - 0x52488];
    u32 value524AC;
    u32 flags524B0;
} GameWork;

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct Entry {
    u8 pad0[0x16];
    u8 value16;
    u8 pad17;
    u8 value18;
    u8 pad19;
    u8 value1A;
    u8 pad1B[0x38 - 0x1B];
} Entry;

extern GameWork *lbl_803381B0;
extern Entry lbl_802230B8[];
extern u32 lbl_8026E954[];

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800F9D48(Player *);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F614(Player *, s32, s32, s32);
s32 fn_80129D10(s32, s32);
s32 fn_80192A6C(void);
u32 fn_8019D630(void);

/*
 * Turns the entity towards angle2EC, then runs a state machine on state92: animations 7, 8 and 9 in turn. States 0
 * and 4 also pick value2AC/value2B4 from lbl_802230B8 and set value524AC. State 3 holds until its animation ends or
 * none of the bits 0x03080008 of lbl_8026E954 is set. State 5 leaves through fn_800FE8D8 or fn_800FE8C0.
 */
void fn_80101F30(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    switch (e->state92) {
    case 0:
        fn_80129D10(0, 0x18);
        fn_8010F614(e, 0, 2, 2);
        e->value2BF = 1;
        e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
        e->value2B4 = lbl_802230B8[fn_80192A6C()].value1A;
        lbl_803381B0->value524AC = (u8)(fn_8019D630() % 10) + 5;
        lbl_803381B0->flags524B0 |= 2;
        fn_800E348C(e, 7, 0, 4, 1);
        e->value10FC = 0;
        e->value10FE = 0;
        fn_800F9D48(e);
        e->value796 = 0;
        e->state92 = 1;
    case 1:
        e->value7EC += step * (e->value7EC > 0.0f ? 1.6f : 0.8f);
        if (fn_800E36CC(e) != 0) {
            e->value7EC = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 8, 0, 0, 2);
        e->state92++;
    case 3:
        e->value7EC = step * 1.8f;
        if (fn_800E36CC(e) != 0 || !(lbl_8026E954[0] & 0x03080008)) {
            e->state92++;
        }
        break;
    case 4:
        fn_800E348C(e, 9, 0, 4, 2);
        if (!(lbl_803381B0->flagsAA4 & 0x01000000)) {
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value16;
            lbl_803381B0->value524AC = 0;
        } else {
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value18;
            lbl_803381B0->value524AC = (u8)(fn_8019D630() % 10) + 5;
            lbl_803381B0->flags524B0 |= 2;
        }
        e->state92++;
    case 5:
        e->value7EC += step * 0.8f;
        if (fn_800E36CC(e) != 0) {
            if (e->transform.position.y > e->referenceY + 50.0f) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}
