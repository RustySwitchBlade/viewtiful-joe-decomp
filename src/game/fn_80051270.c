/* Two state functions of one source file: the first one's constants end 4 mod 8 (0x801FA534), right where the
   second's start. */
#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

typedef struct {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

void fn_800F947C(s32, GameVec3 *, u8);
void fn_800A1198(GameEntity *);
int fn_80129E1C(GameEntity *, int, int);
f32 fn_8019D6A4(void);
s32 fn_8019D630(void);
f32 fn_8019D704(void);
ModelNode *fn_8019D610(u32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
f32 fn_800E9F74(f32, int);
int fn_8004D6F4(GameEntity *, int, int);

/* Moves z back and forth by 5 every call until timer7E0 runs out; the timer is held at 30 while
   flagsAA4 & 0x01000000 is set. */
void fn_80051270(GameEntity *e) {
    f32 step = GAME->value52484;

    e->valueA4 += step;
    e->timer7E0 -= step;
    switch (e->state92) {
    case 0:
        e->valueA4 = 0.0f;
        e->index9C = 0;
        e->timer7E0 = 30.0f;
        /* fall through */
    case 1:
        if (GAME->flagsAA4 & 0x01000000) {
            e->state92 = 1;
            e->timer7E0 = 30.0f;
        }
        e->index9C ^= 1;
        if (e->index9C != 0) {
            e->transform.position.z += 5.0f;
        } else {
            e->transform.position.z -= 5.0f;
        }
        if (e->timer7E0 <= 0.0f) {
            fn_8004D6F4(e, 1, 0);
        }
        break;
    }
}

/* Spawns an object at each of six model nodes (0), counts valueA4 down from 10 in each of the states
   1 to 5 (the first starts at zero), then clears two flags8C bits and sets the top flags7A8 bit (6). */
void fn_80051368(GameEntity *e) {
    GameVec3 v;
    f32 step = GAME->value52484;
    GameWorldObject *o;
    s32 i;

    switch (e->state92) {
    case 0:
        fn_800F947C(0, &e->transform.position, e->value831);
        fn_800A1198(e);
        e->flags8C &= ~0x9004;
        e->flags7A8 |= 0x10;
        fn_80129E1C(e, 0xA, 0);
        fn_80129E1C(e, 0x11, 0);
        e->valueA4 = 0.0f;
        for (i = 0; i < 6; i++) {
            o = 0;
            switch (i) {
            case 0:
                v.x = fn_8019D6A4() * 10.0f + 5.0f;
                v.y = i * (fn_8019D630() & 3) + 10.0f; /* i is 0: the mask doesn't show in the code */
                v.z = fn_8019D704() * 10.0f;
                o = fn_800C513C(0x3BE, 2, &fn_8019D610(e->value84, 1)->positionA0);
                break;
            case 1:
                v.x = fn_8019D6A4() * 20.0f + 5.0f;
                v.y = i * (fn_8019D630() & 3) + 17.0f;
                v.z = fn_8019D704() * 7.0f;
                o = fn_800C513C(0x3BD, 2, &fn_8019D610(e->value84, 3)->positionA0);
                break;
            case 2:
                v.x = fn_8019D6A4() * 8.0f;
                v.y = i * (fn_8019D630() & 7) + 8.0f;
                v.z = -4.0f - i * (fn_8019D630() & 3);
                o = fn_800C513C(0x3BF, 2, &fn_8019D610(e->value84, 8)->positionA0);
                break;
            case 3:
                v.x = fn_8019D6A4() * 12.0f;
                v.y = i * (fn_8019D630() & 7) + 8.0f;
                v.z = i * (fn_8019D630() & 3) + 4.0f;
                o = fn_800C513C(0x3BF, 2, &fn_8019D610(e->value84, 0xB)->positionA0);
                if (o != 0) {
                    o->flagsD0 |= 4;
                }
                break;
            case 4:
                /* This product is overwritten and its store is gone from the code: only the call shows.
                   15.0f is loaded before the loop but used there only for v.y, so this factor is inferred. */
                v.x = fn_8019D6A4() * 15.0f;
                v.x = 10.0f;
                v.y = i * (fn_8019D630() & 3) + 15.0f;
                v.z = fn_8019D704() * i;
                o = fn_800C513C(0x3C0, 2, &fn_8019D610(e->value84, 0xF)->positionA0);
                break;
            case 5:
                fn_8019D6A4();
                v.x = 10.0f;
                v.y = 10.0f - i * (fn_8019D630() & 3);
                v.z = fn_8019D704() * 5.0f;
                o = fn_800C513C(0x3C0, 2, &fn_8019D610(e->value84, 0x12)->positionA0);
                if (o != 0) {
                    o->flagsD0 |= 4;
                }
                break;
            }
            if (o != 0) {
                o->valueC4 = 0.97f;
                o->vector58.x = -v.x;
                o->vector58.y = v.y;
                o->vector58.z = v.z * 1.7f;
                o->value70 = -1.3f;
                o->value88 = (i + 2) * 360.0f / 4096.0f;
            }
        }
        e->state92++;
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        e->valueA4 = fn_800E9F74(e->valueA4 - step, 2);
        if (e->valueA4 <= 0.0f) {
            e->valueA4 = 10.0f;
            e->state92++;
        }
        break;
    case 6:
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x80000000;
        break;
    }
}
