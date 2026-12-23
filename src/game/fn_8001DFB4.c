#include "game.h"
#include "game_entity.h"

u32 fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800A1B68(GameEntity* entity);
int fn_800A28E8(int a);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 sqrtf(f32 x);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_8001EB18(GameEntity* entity, int mode);

/* Taunt with a linked effect; afterwards counters, rushes or retreats */
void fn_8001DFB4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* effect;

    switch (entity->state92) {
    case 0:
        switch ((int)(fn_8019D630() & 7)) {
        case 0:
            fn_80129E1C(entity, 0x2A, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x2B, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x2C, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x2D, 1);
            break;
        case 4:
            fn_80129E1C(entity, 0x2E, 1);
            break;
        }
        fn_80129E1C(entity, 0x11, 1);
        fn_800E348C(entity, 6, 0, 0, 2);
        fn_800A1B68(entity);
        entity->timer7DC = 0.0f;
        entity->flags7A8 &= ~0x100;
        entity->countFB4 += fn_800A28E8(100);
        entity->valueA4 = 0.0f;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            lbl_803381B0->value5246E -= 200;
        } else {
            lbl_803381B0->value5246E -= 100;
        }
        effect = fn_800F47C8(0.0f, -1, 7, 0xF5, 1, 0xFF, 0.0f, 0.0f, 0.0f, 2, entity->group794);
        if (effect != NULL) {
            fn_800EA618((u8*)effect + 0x250, entity, 9);
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->value7EC = frame * 1.8f;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, frame * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->valueA4 += frame) == 9.0f && (s16)lbl_803381B0->value5246E <= 0) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0:
                fn_80129E1C(entity, 0x3F, 1);
                break;
            case 1:
                fn_80129E1C(entity, 0x40, 1);
                break;
            case 2:
                fn_80129E1C(entity, 0x41, 1);
                break;
            case 3:
                fn_80129E1C(entity, 0x40, 1);
                break;
            }
            entity->flag7D0 = 0;
            entity->timerAC = 480.0f;
            entity->flags17C = (entity->flags17C & ~0x100000) | 0x80000;
        }
        if (entity->valueA4 >= 30.0f) {
            if (entity->flag7D0 != 0) {
                if (entity->countFB4 > 0x257) {
                    if (entity->flag7D5 != 0) {
                        fn_800FE8C0(entity, 1, 7);
                    } else {
                        fn_800FE8C0(entity, 1, 6);
                    }
                    entity->flag7D5 = (entity->flag7D5 + 1) & 1;
                } else if (entity->transform.position.y > entity->referenceY + 20.0f) {
                    fn_800FE8C0(entity, 1, 0xC);
                } else {
                    fn_800FE8C0(entity, 1, 0);
                }
            } else {
                fn_800FE8C0(entity, 1, 0xB);
            }
        } else if (entity->countFB4 > 0x257 &&
                   sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position)) <= 290.0f) {
            fn_8001EB18(entity, 3);
        }
        break;
    }
}
