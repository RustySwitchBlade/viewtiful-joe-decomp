#include "game.h"
#include "game_entity.h"

int fn_80027DD4(GameEntity* entity);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E9124(GameVec3* a, GameVec3* b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3* in, GameVec3* out);

extern s16 lbl_802153D8[];
extern u8 lbl_80215218[];
extern u8 lbl_802152C0[];

/*
 * 1.8f, the last constant of this function's pool (0x801F81C8..0x801F8244), read from the assembly data.
 * The pool holds the int-to-float double, so this unit's .rodata is 8-aligned and padded to a multiple
 * of 8. Owning all 0x7C bytes it would pad over the next word, which is the first constant of
 * fn_80025894 (game/fn_80025894.c, its own unit). Without this one constant the pool is
 * 0x801F81C8..0x801F8240 and fits; every other constant is a literal.
 * Pools back to back mean the two functions were one source file, so this is a matching aid for the
 * unit split, not the original spelling: when they share a unit, write the literal 1.8f here.
 */
extern const f32 lbl_801F8240[];
#define POOL_1_8F lbl_801F8240[0]

/*
 * Turn-and-charge attack. States 0-1 pick a target point (the player, or a fixed point when the two
 * stand in different areas) and turn toward it; 2-3 pick an animation from the angle to the target,
 * snap the facing to 0 or pi and move along the target direction; 4-5 turn back toward the player's side.
 */
void fn_80024EAC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    int playerArea;
    int area;
    GameMatrix m;
    GameVec3 move;
    GameWorldObject* obj;
    f32 angle;
    f32 delta;

    switch (entity->state92) {
    case 0:
        playerArea = fn_80027DD4(player);
        area = fn_80027DD4(entity);
        if (area == playerArea) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (area != 3) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else {
            entity->value7AC = 0.0f;
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = lbl_802153D8[3];
        }
        entity->target7B8.x = -fn_800E9124(&entity->transform.position, (GameVec3*)&entity->value7AC);
        entity->target7B8.y = 0.0f;
        entity->target7B8.z = 0.0f;
        fn_800E348C(entity, 6, 0, 0x10, 4);
        entity->value7D1 = 0;
        entity->value7CC = 0.0f;
        if (entity->flags174 & 0x80) {
            entity->toggle7D2 = 7;
        } else {
            entity->toggle7D2 = 5;
        }
        entity->flag7D5 = 1;
        fn_80129E1C(entity, 0x10, 0);
        entity->state830 = 0xF0;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        if ((entity->value7C8 -= frame) < 0.0f) {
            obj = fn_800C503C(0x119, 1, entity->value84, 4);
            if (obj != NULL) {
                obj->position.y = 70.0f;
                obj->flagsD0 |= 0x2000;
                obj->valueD4 = -1;
                obj->value9C = 0.1f;
            }
            entity->value7C8 = 5.0f;
        }
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7AC,
                                                    entity->transform.rotation.y, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->value7EC = frame * 0.45f;
        break;
    case 2:
        fn_80129E1C(entity, 0xC, 0);
        angle = -fn_800E9124(&entity->transform.position, (GameVec3*)&entity->value7AC);
        entity->target7B8.x = angle;
        entity->target7B8.y = 0.0f;
        entity->target7B8.z = 0.0f;
        if (angle < 0.0f) {
            if (angle < -1.5707964f) {
                angle = 3.1415927f - angle;
            }
            while (angle >= 3.1415927f) {
                angle -= 6.2831855f;
            }
            while (angle <= -3.1415927f) {
                angle += 6.2831855f;
            }
            if (angle > -0.3926991f) {
                fn_800E348C(entity, 7, 0, 1, 4);
            } else if (angle > -1.1780972f) {
                fn_800E348C(entity, 8, 0, 1, 4);
            } else if (angle > -1.9634955f) {
                fn_800E348C(entity, 0xA, 0, 1, 4);
            }
        } else {
            if (angle > 1.5707964f) {
                angle = 3.1415927f - angle;
            }
            while (angle >= 3.1415927f) {
                angle -= 6.2831855f;
            }
            while (angle <= -3.1415927f) {
                angle += 6.2831855f;
            }
            if (angle < 0.3926991f) {
                fn_800E348C(entity, 7, 0, 1, 4);
            } else if (angle < 1.1780972f) {
                fn_800E348C(entity, 9, 0, 1, 4);
            } else if (angle < 1.9634955f) {
                fn_800E348C(entity, 0xB, 0, 1, 4);
            }
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->transform.rotation.y = 3.1415927f;
        } else {
            entity->transform.rotation.y = 0.0f;
        }
        entity->toggle7D2--;
        entity->valueA4 = 90.0f;
        entity->value796 = 0;
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0 && (entity->flags174 & 0x80)) {
            obj = fn_800C503C(0x23C, 1, entity->value84, 4);
            if (obj != NULL) {
                obj->flagsD0 |= 0x2000;
                obj->position.z = -80.0f;
                obj->position90.z = 1.5f;
                obj->vector58.y = 2.0f;
                obj->value9C = 0.1f;
                if (entity->transform.rotation.x < 0.0f) {
                    if (entity->transform.rotation.x < -1.5707964f) {
                        obj->vector58.z = 5.0f;
                        obj->flagsD0 |= 4;
                    } else {
                        obj->vector58.z = -5.0f;
                    }
                } else {
                    if (entity->transform.rotation.x > 1.5707964f) {
                        obj->vector58.z = 5.0f;
                        obj->flagsD0 |= 4;
                    } else {
                        obj->vector58.z = -5.0f;
                    }
                }
            }
        }
        if (entity->valueF4 == 5.0f || entity->valueF4 == 17.0f) {
            fn_80129E1C(entity, 0x11, 0);
        }
        if ((entity->valueF4 >= 1.0f && entity->valueF4 <= 5.0f) ||
            (entity->valueF4 >= 14.0f && entity->valueF4 <= 17.0f)) {
            fn_800DD9A0(entity, lbl_80215218);
            fn_800DD9A0(entity, lbl_802152C0);
        }
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = frame * 8.0f;
        if (entity->flags174 & 0x80) {
            move.z *= 2.0f;
        }
        fn_800F89C4(m, entity->target7B8);
        PSMTXMultVec(m, &move, &move);
        entity->transform.position.x += move.x;
        entity->transform.position.y += move.y;
        entity->transform.position.z += move.z;
        if ((entity->valueA4 -= frame) < 0.0f) {
            if (entity->toggle7D2 == 0) {
                entity->flag7D0 &= ~2;
                entity->state830 = 0;
                if (!(entity->flags174 & 0x80)) {
                    fn_800FE8C0(entity, 1, 6);
                } else {
                    fn_800FE8C0(entity, 1, 0);
                }
            } else {
                entity->state92++;
            }
        }
        break;
    case 4:
        fn_800E348C(entity, 6, 0, 0x14, 2);
        playerArea = fn_80027DD4(player);
        area = fn_80027DD4(entity);
        if (area == playerArea) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (area != 3) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else {
            entity->value7AC = 0.0f;
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = lbl_802153D8[3];
        }
        entity->target7B8.x = -fn_800E9124(&entity->transform.position, (GameVec3*)&entity->value7AC);
        entity->target7B8.y = 0.0f;
        entity->target7B8.z = 0.0f;
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->state830 = 0xF0;
        entity->state92++;
    case 5:
        fn_800E36CC(entity);
        delta = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.41887903f);
        entity->transform.rotation.y += delta;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (delta == 0.0f) {
            fn_800FE8D8(entity, 1, 3, 2, 0);
        }
        break;
    }
    entity->value7EC = frame * POOL_1_8F;
}
