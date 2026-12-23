#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 state93;
    u8 pad94[0xA4 - 0x94];
    f32 timerA4;
    u8 padA8[0x268 - 0xA8];
    GameVec3 vector268;
    u8 pad274[0x2AC - 0x274];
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
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    u8 pad7F0[0x820 - 0x7F0];
    GameVec3 position820;
    u8 pad82C[0x830 - 0x82C];
    u8 state830;
    u8 pad831[0x10E4 - 0x831];
    u8 value10E4;
    u8 pad10E5[0x10FC - 0x10E5];
    s16 value10FC;
    s16 value10FE;
    f32 value1100;
    u8 pad1104[0x111A - 0x1104];
    s16 value111A;
    s16 value111C;
    s16 value111E;
    u8 pad1120[0x112A - 0x1120];
    s16 value112A;
    u8 pad112C[0x28FA - 0x112C];
    u8 value28FA;
    u8 pad28FB[0x293C - 0x28FB];
    s16 value293C;
    s16 value293E;
    u8 pad2940[0x2960 - 0x2940];
    s16 value2960;
} Player;

typedef struct GameWork {
    u8 pad0[0xE0];
    s16 valueE0;
    u8 padE2[0xF4 - 0xE2];
    u32 flagsF4;
    u8 padF8[0x52484 - 0xF8];
    f32 value52484;
    u8 pad52488[0x524AC - 0x52488];
    u32 value524AC;
    u32 flags524B0;
} GameWork;

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct Entry {
    u8 pad0[0x16];
    u8 value16;
    u8 pad17[0x1A - 0x17];
    u8 value1A;
    u8 pad1B[0x38 - 0x1B];
} Entry;

extern GameWork *lbl_803381B0;
extern Entry lbl_802230B8[];

void fn_800D73B8(s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E91BC(const GameVec3 *a, const GameVec3 *b);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800FC564(s32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F614(Player *, s32, s32, s32);
void fn_8010F73C(Player *, int, int);
s32 fn_80129D10(s32, s32);
s32 fn_80192A6C(void);
u32 fn_8019D630(void);

/*
 * State handler on state92. State 0 starts animation 0x4D if state93 is set, else 0x44 or 0x4C by whether the angle
 * from position to position820 is within a quarter turn of rotation.y, then sets rotation.y to 0 if it is below a
 * quarter turn and to GAME_PI otherwise. State 1 leaves through fn_800FE8C0 or fn_800FE8D8 once fn_800E36CC returns
 * nonzero.
 */
void fn_80107A2C(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;
    f32 angle;

    switch (e->state92) {
    case 0:
        if (e->state93 != 0) {
            fn_800E348C(e, 0x4D, 0, 0x10, 1);
        } else {
            angle = fn_800E91BC(&e->transform.position, &e->position820) - e->transform.rotation.y;
            while (angle >= GAME_PI) {
                angle -= GAME_TAU;
            }
            while (angle <= -GAME_PI) {
                angle += GAME_TAU;
            }
            if (angle < -1.5707964f || angle > 1.5707964f) {
                fn_800E348C(e, 0x4C, 0, 0x10, 1);
            } else {
                fn_800E348C(e, 0x44, 0, 0x10, 1);
            }
        }
        e->value2BF = 1;
        e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
        e->value2B4 = lbl_802230B8[fn_80192A6C()].value1A;
        lbl_803381B0->value524AC = (u8)(fn_8019D630() % 10) + 5;
        lbl_803381B0->flags524B0 |= 2;
        if (e->transform.rotation.y < 1.5707964f) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = GAME_PI;
        }
        e->transform.rotation.y = e->angle2EC;
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x02000000;
        fn_80129D10(0, 0xB2);
        e->value10FC = 0;
        e->value10FE = 0;
        e->value796 = 0;
        fn_8010F614(e, 0, 1, 1);
        fn_800D73B8(2);
        e->value2960 = lbl_803381B0->valueE0 + e->value112A;
        if (!(lbl_803381B0->flagsF4 & 0x80000000)) {
            e->value293C = lbl_803381B0->valueE0;
            fn_800FC564(500);
            e->value293E = lbl_803381B0->valueE0;
            e->value111E = 90;
        }
        e->timerA4 = 0.0f;
        e->state92 = 1;
    case 1:
        e->value7EC = step * 0.9f;
        if (fn_800E36CC(e) != 0) {
            if (e->value28FA != 0) {
                fn_800FE8C0(e, 1, 0x1E);
            } else {
                e->flags7A8 |= 0x10000000;
                e->value111A = 120;
                if (lbl_803381B0->valueE0 <= 0) {
                    e->value111C = 0;
                    e->flags8C |= 0x10;
                    e->flags8C &= ~0x700;
                } else {
                    e->value111C = 190;
                }
                e->value2BF = 1;
                e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
                e->value2B4 = lbl_802230B8[fn_80192A6C()].value16;
                lbl_803381B0->value524AC = 0;
                e->flags7A8 |= 0x10;
                fn_8010F614(e, 0, 0, 0);
                if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                    fn_800FE8C0(e, 1, 0xF);
                } else if (e->state7E7 != 0) {
                    fn_800FE8D8(e, 1, 0xF, 0, 1);
                } else {
                    fn_800FE8C0(e, 1, 0);
                }
            }
        }
        fn_800E9668(&e->transform, &e->vector268);
        break;
    }
}

void fn_80107E1C(void)
{
}

/*
 * State handler on state92. State 0 starts animation 0x4E or 0x39, by value10E4. State 1 clears state830 and leaves
 * through fn_800FE8C0 or fn_800FE8D8 once fn_800E36CC returns nonzero.
 */
void fn_80107E20(Player *e)
{
    switch (e->state92) {
    case 0:
        if (e->value10E4 != 0) {
            fn_800E348C(e, 0x4E, 0, 0, 2);
        } else {
            fn_800E348C(e, 0x39, 0, 0, 2);
        }
        fn_8010F73C(e, 0xB, 8);
        fn_80129D10(0, 0x23);
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state830 = 0;
            fn_8010F73C(e, 0xA, 7);
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}
