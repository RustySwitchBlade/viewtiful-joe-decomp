#include "game.h"

/* The controller object this function steps; only the fields it touches are named. */
typedef struct Scene {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    u16 timer9C;
    u8 pad9E[0xD8 - 0x9E];
    GameEntity *objectD8;
    u8 padDC[0x1C0 - 0xDC];
    s32 handle1C0;
    s32 handle1C4;
} Scene;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
GameEntity *fn_800F49B4(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_801208B0(s32);
s32 fn_80129D10(s32, s32);
s32 fn_8012A0C4(s32, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
GameEntity *fn_8019D610(u32, s32);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);

/* Steps state91 from 0 to 4, then sets state90 to 2. State 0 goes straight to 4 when fn_800F49B4 finds no object.
   Does no step when fn_8018AC50 returns nonzero. */
void fn_8013B6C4(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 pos = {0.0f, -2200.0f, 500.0f};

    if (fn_8018AC50(e, &pos, NULL)) {
        if (fn_8012A0C4(1, 6)) {
            fn_801208B0(e->handle1C0);
        }
        if (fn_8012A0C4(1, 8)) {
            fn_801208B0(e->handle1C0);
        }
        fn_800FE8C0(e, 2, 0);
        return;
    }
    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(3027.0f, -2050.0f, 10040.65f, -0.27f, 5.45f, 560.0f);
        e->objectD8 = fn_800F49B4(0xBA);
        if (e->objectD8 != NULL) {
            e->objectD8->timerB0 = -2200.0f;
            e->state91++;
        } else {
            e->state91 = 4;
        }
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(2941.25f, -2000.0f, 10253.67f, 0.15f, 4.71f, 560.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 2.0f;
        lbl_803381B0->value1C00 = 2.0f;
        player->position184.y = -2200.0f;
        player->position184.z += 4.5f;
        if (player->position184.z > 500.0f) {
            fn_800F93A4(player, 0, 0, 1, 10);
            e->state91++;
            e->handle1C0 = fn_80129D10(1, 6);
        }
        break;
    case 2:
        if (e->objectD8->position184.y > -2200.0f) {
            e->objectD8->position184.y -= 10.0f;
        } else {
            GameVec3 v;
            GameEntity *node;
            GameWorldObject *object;

            e->handle1C4 = fn_80129D10(1, 8);
            node = fn_8019D610(e->objectD8->value84, 0);
            v.x = node->transform.position.x;
            v.y = node->transform.position.y;
            v.z = node->transform.position.z;
            PSMTXMultVec(node, &v, &v);
            object = fn_800C513C(0x204, 1, &v);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.1f;
            }
            e->timer9C = 40;
            e->state91++;
        }
        break;
    case 3:
        if (--e->timer9C & 0x8000) {
            e->state91 = 4;
        }
        break;
    case 4:
        e->state90 = 2;
        break;
    }
}
