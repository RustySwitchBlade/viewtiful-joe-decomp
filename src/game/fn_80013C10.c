#include "game.h"
#include "game_entity.h"

f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
int fn_80013800(GameEntity* entity, int a);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_80018CF0(GameEntity* entity, int modeA, int modeB);
void fn_800133F8(GameEntity* entity, int a);
int fn_8019D630(void);

void fn_80013C10(GameEntity* entity, int mode, f32 distance) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int direction = (entity->flags98 & 3) << 2;
    f32 reach;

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
        if (entity->state94 == 0xF || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x8A, direction, 1, 6);
        } else {
            fn_800E348C(entity, 2, direction, 1, 6);
        }
        if (entity->value7C4 <= 0.0f) {
            if (entity->state94 == 0xF) {
                entity->value7C4 = 3.0f;
            } else {
                entity->value7C4 = 30.0f;
            }
        }
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, step * 4.0f, entity->transform.rotation.y);
        if (fn_80013800(entity, 0) == 0) {
            if (entity->state94 == 8 || entity->state94 == 0x81) {
                reach = 120.00001f;
                if (distance <= entity->scale80 * reach + (f32)(int)entity->value1042 * reach &&
                    (entity->valueA4 >= 180.0f || mode != 0)) {
                    fn_80129E1C(entity, 9, 0);
                    fn_800FE8D8(entity, 1, 1, 3, 0);
                }
            } else if (distance <= (f32)(int)entity->value1042 * 110.0f + 240.00002f) {
                if (entity->state94 == 0xF && (u32)(entity->state95 - 1) <= 1) {
                    fn_800FE8C0(entity, 1, 0x26);
                } else {
                    fn_800FE8D8(entity, 1, 1, 1, 0);
                }
            }
        }
        break;
    }
}

void fn_80013F14(GameEntity* entity, int mode, f32 distance) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int direction = (entity->flags98 & 3) << 2;
    f32 level;
    f32 reach;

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
        if (entity->state94 == 8 || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x48, direction, 1, 6);
        } else if (entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3) {
            if (entity->state95 == 2) {
                fn_800E348C(entity, 0x75, direction, 1, 6);
                fn_80018CF0(entity, 1, 1);
            } else {
                fn_800E348C(entity, 5, direction, 1, 6);
            }
        } else {
            fn_800E348C(entity, 5, direction, 1, 6);
        }
        entity->valueA4 = 0.0f;
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, 2.0f * step, entity->transform.rotation.y);
        entity->valueA4 += step;
        if (fn_80013800(entity, 0) == 0) {
            level = (int)entity->value1042;
            if (distance > (level * 110.0f + 240.00002f) * 1.3f) {
                fn_800FE8D8(entity, 1, 1, 0, 0);
            } else {
                reach = 120.00001f;
                if (distance <= entity->scale80 * reach + level * reach) {
                    if (mode != 0) {
                        fn_800FE8D8(entity, 1, 1, 3, 0);
                    } else if (entity->valueA4 >= 180.0f) {
                        fn_800FE8D8(entity, 1, 1, 3, 0);
                    }
                }
            }
        }
        break;
    }
}

/* Backs away from the player until far enough, or attacks when cornered */
void fn_800141F0(GameEntity* entity, int mode, f32 distance) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int direction = (entity->flags98 & 3) << 2;
    f32 level;
    f32 reach;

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
        if (entity->state94 == 8 || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x49, direction, 1, 6);
        } else if (entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3) {
            if (entity->state95 == 2) {
                fn_800E348C(entity, 0x76, direction, 1, 6);
                fn_80018CF0(entity, 1, 1);
            } else {
                fn_800E348C(entity, 6, direction, 1, 6);
            }
        } else {
            fn_800E348C(entity, 6, direction, 1, 6);
        }
        if (entity->state94 == 0xF) {
            entity->valueA4 = 20.0f;
        } else {
            entity->valueA4 = 30.0f;
        }
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        if ((*(u32*)&player->kind90 & 0xFFFF0000) == 0x01020000) {
            fn_800FE8D8(entity, 1, 1, 3, 0);
            break;
        }
        entity->valueA4 -= step;
        if ((*(u32*)((u8*)entity + 0x1040) & 0xFFFF00) == 0x10000 && mode != 0) {
            fn_800133F8(entity, 1);
            break;
        }
        if (entity->flags174 & 0x20) {
            if (entity->value7C4 <= 0.0f && entity->value1042 == 0 && mode != 0) {
                fn_800133F8(entity, 0);
                break;
            }
            if (fn_8019D630() & 1) {
                fn_800FE8C0(entity, 1, 0x17);
            } else {
                fn_800FE8C0(entity, 1, 4);
            }
        }
        fn_800FE808(entity, -(step + step), entity->transform.rotation.y);
        level = (int)entity->value1042;
        if (distance > (level * 110.0f + 240.00002f) * 2.0f) {
            fn_800FE8D8(entity, 1, 1, 0, 0);
        } else {
            reach = 120.00001f;
            if (distance >= entity->scale80 * reach + level * reach) {
                if (mode != 0) {
                    fn_800FE8D8(entity, 1, 1, 3, 0);
                } else if (entity->valueA4 >= 180.0f) {
                    fn_800FE8D8(entity, 1, 1, 3, 0);
                }
                if (fn_80013800(entity, 0) != 0) {
                    fn_800FE8D8(entity, 1, 1, 6, 0);
                }
            } else if (entity->valueA4 < 0.0f && entity->value1042 == 0 && mode != 0) {
                fn_800133F8(entity, 1);
            }
        }
        break;
    }
}
