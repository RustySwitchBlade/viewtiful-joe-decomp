#include "game.h"
#include "game_entity.h"

int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_8003984C(GameEntity* entity);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_8019D630(void);
f32 fn_8019D6A4(void);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80185454(void);
void fn_801208B0(void* handle);

void fn_80039164(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;

    switch (entity->state93) {
    case 0:
        fn_800A42C4(entity, 4, 0, 0x10, 0xA);
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7EC = 12.0f;
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 3, 1);
        } else {
            fn_80129E1C(entity, 8, 1);
        }
        fn_80129E1C(entity, 0x29, 1);
        entity->flags7A8 |= 0x10;
        entity->timer9D8 = 0.0f;
        entity->state93++;
    case 1:
        entity->flags7A8 |= 0x10;
        fn_800E36CC(entity);
        if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.4f;
        } else {
            entity->flagsA14 |= 0x80000;
            entity->flags7A8 &= ~0x10;
            fn_800FE8D8(entity, 1, 5, 1, 0);
        }
        break;
    }
}

void fn_8003931C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    f32 r;

    fn_8003984C(entity);
    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, step * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (entity->state93) {
    case 0:
        fn_800A42C4(entity, 0x80000004, 0, 0x11, 0xA);
        if (!(fn_8019D630() & 3) && entity->state94 == 6) {
            fn_80129E1C(entity, 1, 1);
        }
        entity->timerAC = 30.0f;
        entity->value7EC = 0.0f;
        entity->state93++;
        break;
    case 1:
        entity->transform.position.z += (player->transform.position.z + 300.0f - entity->transform.position.z) / 40.0f * step;
        entity->timerAC -= step;
        if (entity->timerAC < 0.0f) {
            r = fn_8019D6A4();
            if (r < 0.6f) {
                fn_800FE8D8(entity, 1, 5, 2, 0);
            } else if (r < 0.8f) {
                fn_800FE8D8(entity, 1, 6, 2, 0);
            } else if (r <= 1.0) {
                fn_800FE8D8(entity, 1, 0xA, 0, 0);
            }
            if (entity->state95 == 3 && fn_8019D6A4() < 0.5) {
                if (!(entity->flagsA14 & 0x8000)) {
                    fn_800FE8C0(entity, 1, 0x11);
                } else if (fn_80185454() == 0) {
                    fn_800FE8C0(entity, 1, 0x13);
                }
            }
            entity->value9DC = 0.0f;
        }
        fn_800E36CC(entity);
        break;
    }
    entity->value7EC += step * 1.8f;
}

void fn_800395D4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    f32 target;
    f32 distance = 0.0f;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, step * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    fn_800E36CC(entity);
    fn_8003984C(entity);
    switch (entity->state93) {
    case 0:
        entity->timerAC = 50.0f;
        entity->state93 = (fn_8019D630() & 1) + 1;
    case 1:
    case 2:
        if (entity->state93 == 1) {
            entity->transform.position.z = (player->transform.position.z + 300.0f - entity->transform.position.z) / 40.0f * step + entity->transform.position.z;
        } else {
            entity->transform.position.z = (player->transform.position.z - 300.0f - entity->transform.position.z) / 40.0f * step + entity->transform.position.z;
        }
    case 3:
        distance = entity->transform.position.z - player->transform.position.z;
        if (distance < 0.0f) {
            distance = -distance;
        }
        if ((entity->timerAC -= step) <= 0.0f) {
            if (fn_8019D630() & 1) {
                if (entity->state93 == 1) {
                    entity->state93 = 2;
                } else {
                    entity->state93 = 2;
                }
                entity->timerAC = 25.0f;
            } else {
                if (distance < 185.0f) {
                    fn_800FE8D8(entity, 1, 6, 2, 0);
                } else {
                    fn_800FE8D8(entity, 1, 0xA, 0, 0);
                }
                if (entity->handle800 != NULL) {
                    fn_801208B0(entity->handle800);
                    entity->handle800 = NULL;
                }
                entity->flagsA14 &= ~0x80000;
            }
        }
        break;
    }
    entity->value7EC += step * 1.8f;
}
