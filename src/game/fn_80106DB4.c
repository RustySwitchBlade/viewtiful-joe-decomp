#include "types.h"
#include "game_math.h"

/* The 0x38-byte hit definition fn_800DD9A0 takes; fn_80101148.c uses the same layout */
typedef struct HitDef {
    s32 id;
    GameVec3 position;
    GameVec3 vector10;
    GameVec3 size;
    u32 flags;
    u16 value2C;
    u8 value2E;
    u8 value2F;
    s8 power;
    u8 pad31[3];
    u32 value34;
} HitDef;

typedef struct Motion {
    u8 pad0[0x28];
    f32 frame;
} Motion;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0xCC - 0x93];
    Motion motion;
    u8 padF8[0x2D4 - 0xF8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    u8 pad7F0[0x10E4 - 0x7F0];
    u8 value10E4;
    u8 pad10E5[0x1100 - 0x10E5];
    f32 value1100;
    u8 pad1104[0x1114 - 0x1104];
    u8 value1114;
} Player;

typedef struct GameWork {
    u8 pad0[0xAA4];
    u32 flagsAA4;
    u8 padAA8[0x52484 - 0xAA8];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern HitDef lbl_80226C20;
extern HitDef lbl_80226C58;

void fn_800DD9A0(Player *, HitDef *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
int fn_800FE750(Player *, u32, u32);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F73C(Player *, int, int);
void *fn_80129D10(int, int);

/*
 * State handler on state92. Every call turns rotation.y towards angle2EC, wrapped to +-GAME_PI. State 0 starts the
 * first animation. States 1 and 3 move the entity along rotation.y and, inside a frame range of the animation, pass a
 * scaled copy of a hit definition to fn_800DD9A0; value1114 (0 to 3) picks the definition and the range. After frame 6
 * state 1 steps value1114 and goes to state 2, which starts the animation for the new value and returns to state 1.
 * State 3, which fn_80106BD0 sets, leaves through fn_800FE8C0/fn_800FE8D8 when the animation ends.
 */
void fn_80106DB4(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;
    Motion *motion = &e->motion;
    HitDef hit;

    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
    while (e->transform.rotation.y >= GAME_PI) {
        e->transform.rotation.y -= GAME_TAU;
    }
    while (e->transform.rotation.y <= -GAME_PI) {
        e->transform.rotation.y += GAME_TAU;
    }
    e->value7EC = step * 0.9f;
    switch (e->state92) {
    case 0:
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            fn_80129D10(0, 0x1C);
            fn_80129D10(0, 0x1D);
        } else {
            fn_80129D10(0, 0);
            fn_80129D10(0, 0x31);
        }
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (e->state7E7 != 0) {
            fn_800E348C(e, 0x40, 0, 0, 3);
        } else {
            fn_800E348C(e, 0x3C, 0, 0, 3);
        }
        if (lbl_8026E954[0] & 0x10001) {
            e->transform.rotation.y = e->angle2EC = GAME_PI;
        } else if (lbl_8026E954[0] & 0x20002) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        }
        e->value796 = 0;
        e->value1114 = 0;
        e->state92++;
    case 1:
    case 3:
        fn_800FE808(e, step * 0.5f, e->transform.rotation.y);
        if (e->value1114 != 0) {
            if (fn_800FE750(e, 2, 5) != 0) {
                switch (e->value1114) {
                case 1:
                    hit = lbl_80226C58;
                    fn_8010F73C(e, 0xA, 9);
                    break;
                case 2:
                    hit = lbl_80226C20;
                    fn_8010F73C(e, 0xA, 7);
                    break;
                case 3:
                    hit = lbl_80226C58;
                    fn_8010F73C(e, 0xA, 8);
                    break;
                }
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    hit.size.x *= 2.8f;
                    hit.size.y *= 2.8f;
                    hit.size.z *= 2.8f;
                } else {
                    hit.size.x *= 1.8f;
                    hit.size.y *= 1.8f;
                    hit.size.z *= 1.8f;
                }
                if (e->value10E4 != 0 && !(lbl_803381B0->flagsAA4 & 0x08000000)) {
                    hit.flags |= 0x400;
                }
                hit.power *= 1.5f;
                fn_800DD9A0(e, &hit);
            }
        } else {
            if (fn_800FE750(e, 4, 7) != 0) {
                hit = lbl_80226C20;
                fn_8010F73C(e, 0xA, 7);
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    hit.size.x *= 2.8f;
                    hit.size.y *= 2.8f;
                    hit.size.z *= 2.8f;
                } else {
                    hit.size.x *= 1.8f;
                    hit.size.y *= 1.8f;
                    hit.size.z *= 1.8f;
                }
                if (e->value10E4 != 0 && !(lbl_803381B0->flagsAA4 & 0x08000000)) {
                    hit.flags |= 0x400;
                }
                hit.power *= 1.5f;
                fn_800DD9A0(e, &hit);
            }
        }
        if (e->state92 == 3) {
            if (fn_800E36CC(e) != 0) {
                fn_8010F73C(e, 0xA, 7);
                if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                    fn_800FE8C0(e, 1, 0xF);
                } else if (e->state7E7 != 0) {
                    fn_800FE8D8(e, 1, 0xF, 0, 1);
                } else {
                    fn_800FE8C0(e, 1, 0);
                }
            }
        } else {
            fn_800E36CC(e);
            if ((u32)motion->frame > 6) {
                if (++e->value1114 > 3) {
                    e->value1114 = 0;
                }
                e->state92++;
            }
        }
        break;
    case 2:
        if ((lbl_803381B0->flagsAA4 & 0x09000000) == 0x09000000) {
            if (e->value1114 == 3) {
                fn_80129D10(0, 0x1C);
            }
            if (!(e->value1114 & 1)) {
                fn_80129D10(0, 0x1D);
            }
        } else {
            fn_80129D10(0, 0);
            fn_80129D10(0, 0x31);
        }
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (e->state7E7 != 0) {
            fn_800E348C(e, e->value1114 + 0x40, 0, 0x80000000, 1);
        } else {
            fn_800E348C(e, e->value1114 + 0x3C, 0, 0x80000000, 1);
        }
        e->value796 = 0;
        e->state92 = 1;
        break;
    }
}
