#include "game.h"
#include "game_entity.h"

int abs(int x);
u32 fn_8019D630(void);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80185454(void);
void fn_8003CAD8(GameEntity* entity);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
extern void (*lbl_80216910[])(GameEntity* entity);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

void fn_80034004(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    int direction = entity->flags98 & 7;
    int distance;
    int voice;

    switch (entity->state92) {
    case 0:
        entity->timerAC = (int)((u8)(fn_8019D630() % 60) + 10);
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x80000002, direction, 1, 3);
        } else {
            fn_800A42C4(entity, 0x80000000, direction, 1, 3);
            if (!(fn_8019D630() & 3)) {
                voice = fn_8019D630() & 1;
                if (voice == 0) {
                    fn_80129E1C(entity, 0x13, 1);
                } else if (voice == 1) {
                    fn_80129E1C(entity, 0x14, 1);
                }
            }
        }
        entity->state92++;
        break;
    case 1:
        distance = (s32)(entity->transform.position.z - player->transform.position.z);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.10471976f);
        distance = abs(distance);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->timerAC = fn_800E9F74(entity->timerAC - step, 2);
        entity->value9DC += step;
        if (entity->timerAC <= 0.0f || player->kind90 == 2) {
            fn_800FE8C0(entity, 1, 1);
            entity->valueA8 = (int)((u8)(fn_8019D630() % 30) + 30);
        }
        if (entity->state94 == 6 && entity->state95 != 0 && entity->value9DC > 120.0f) {
            if (entity->state95 == 3 && !(entity->flagsA14 & 0x8000)) {
                if (fn_8019D630() & 1) {
                    entity->value9DC = 0.0f;
                    fn_800FE8C0(entity, 1, 0x11);
                } else if (fn_80185454() == 0) {
                    entity->value9DC = 0.0f;
                    fn_800FE8C0(entity, 1, 0x13);
                }
            }
            if (entity->value9DC != 0.0f) {
                fn_800FE8C0(entity, 1, 5);
                entity->mode9BA = 0;
                if (entity->handle800 == NULL) {
                    entity->handle800 = (void*)fn_80129E1C(entity, 0x3A, 1);
                }
            }
        }
        fn_8003CAD8(entity);
        if ((f32)distance > 480.00003f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        }
        fn_800E36CC(entity);
        break;
    }
}

void fn_800343E4(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;

    lbl_80216910[entity->state92](entity);
    entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2);
}

void fn_80034458(GameEntity* entity) {
    int voice;
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    int distance = (s32)(entity->transform.position.z - player->transform.position.z);

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, step * 0.10471976f);
    distance = abs(distance);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (entity->state93) {
    case 0:
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x80000004, 0, 1, 6);
            if (!(fn_8019D630() & 3)) {
                fn_80129E1C(entity, 0, 1);
            }
        } else {
            fn_800A42C4(entity, 0x80000001, 0, 1, 6);
            if (!(fn_8019D630() & 3)) {
                voice = fn_8019D630() & 1;
                if (voice == 0) {
                    fn_80129E1C(entity, 0x13, 1);
                } else if (voice == 1) {
                    fn_80129E1C(entity, 0x14, 1);
                }
            }
        }
        entity->state93 = 1;
    case 1:
        entity->valueA8 -= step;
        if ((f32)distance <= 130.0f || entity->valueA8 < 0.0f) {
            fn_800FE8D8(entity, 1, 1, 2, 0);
            break;
        }
        fn_800FE808(entity, step * 4.0f, entity->transform.rotation.y);
        if (entity->transform.position.y < entity->referenceY + 20.0f) {
            entity->value7EC += step * 2.3f;
        } else {
            entity->value7EC = step * 1.8f;
        }
        fn_800E36CC(entity);
        break;
    }
}
