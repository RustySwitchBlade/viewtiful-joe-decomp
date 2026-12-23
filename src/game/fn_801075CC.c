#include "types.h"
#include "game_math.h"

/* The 0x38-byte hit definition fn_800DD9A0 takes; fn_80106DB4.c uses the same layout */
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

/* What fn_800DD9A0 returns */
typedef struct Hit {
    u8 pad0[0x38];
    u32 flags38;
} Hit;

typedef struct WorldObject {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    f32 value9C;
    u8 padA0[0xD0 - 0xA0];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 value10C;
    u8 pad110[0x230 - 0x110];
    GameVec3 vector230;
} WorldObject;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    s32 value84;
    u8 pad88[0x92 - 0x88];
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 timerA4;
    u8 padA8[0x174 - 0xA8];
    u32 flags174;
    u8 pad178[0x2D4 - 0x178];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x10D2 - 0x7F4];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[0x1100 - 0x10D6];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xA88];
    u32 flagsA88;
    u8 padA8C[0x52484 - 0xA8C];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern HitDef lbl_80226E88;

WorldObject *fn_800C503C(s32, s32, s32, s32);
Hit *fn_800DD9A0(Player *, HitDef *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
void *fn_80129D10(int, int);

/*
 * State handler on state92. Every call turns rotation.y towards angle2EC, wrapped to +-GAME_PI, and moves the entity
 * along it by value7F0, which doubles on each call up to 12. State 0 starts the first animation, picks angle2EC from
 * lbl_8026E954 and creates an object with fn_800C503C; state 1 waits for the animation to end; state 2 starts the
 * second. States 3 and 4 leave through fn_800FE8C0 once position.y is at or below referenceY, if state7E7 is 0 and
 * value7EC is not positive. State 3 also passes lbl_80226E88 to fn_800DD9A0 while value796 is 0, and clears a nonzero
 * value796 when timerA4 reaches 10.
 */
void fn_801075CC(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;
    WorldObject *obj;
    Hit *hit;

    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
    while (e->transform.rotation.y >= GAME_PI) {
        e->transform.rotation.y -= GAME_TAU;
    }
    while (e->transform.rotation.y <= -GAME_PI) {
        e->transform.rotation.y += GAME_TAU;
    }
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x29, 0, 1, 3);
        if (lbl_8026E954[0] & 0x4000000) {
            e->angle2EC = GAME_PI;
        } else if (lbl_8026E954[0] & 0x8000000) {
            e->angle2EC = 0.0f;
        }
        e->transform.rotation.y = e->angle2EC;
        e->value7F0 = 1.0f;
        e->value796 = 0;
        e->value10D2 = 0;
        e->value10D4 = 0;
        if (!(e->flags174 & 0x80)) {
            obj = fn_800C503C(0x112, 1, e->value84, 0x13);
            if (obj != NULL) {
                obj->value10C = 0x1040100;
                obj->value98 = 4.0f;
                obj->value9C = 0.02f;
                if (e->angle2EC == GAME_PI) {
                    obj->value7C = 0.7853982f;
                    obj->vector230.x = 20.0f;
                    obj->flagsD0 |= 4;
                } else {
                    obj->value7C = -0.7853982f;
                    obj->vector230.x = -20.0f;
                }
                obj->vector230.y = 20.0f;
                obj->vector230.z = 10.0f;
                obj->valueD4 = -1;
            }
        }
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x2A, 0, 5, 2);
        e->timerA4 = 0.0f;
        e->state92++;
    case 3:
    case 4:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(e, 1, 5);
            return;
        }
        if (e->state92 == 3) {
            if (e->value796 == 0) {
                hit = fn_800DD9A0(e, &lbl_80226E88);
                if (hit != NULL && !(e->flags174 & 0x80)) {
                    hit->flags38 |= 0x2000000;
                }
                e->timerA4 = 0.0f;
            } else {
                e->timerA4 += step;
                if (e->timerA4 >= 10.0f) {
                    e->value796 = 0;
                }
            }
        }
        break;
    }
    e->value7F0 *= 2.0f;
    if (e->value7F0 > 12.0f) {
        e->value7F0 = 12.0f;
    }
    if (e->flags174 & 0x20) {
        e->value7F0 = 1.0f;
    }
    if (lbl_803381B0->flagsA88 & 0xC000000) {
        fn_800FE808(e, e->value7F0 * 0.5f * step, e->transform.rotation.y);
    } else {
        fn_800FE808(e, e->value7F0 * step, e->transform.rotation.y);
    }
    if (e->flags174 & 0x20) {
        e->value7EC = -14.4f;
    } else {
        e->value7EC = -9.0f;
    }
}
