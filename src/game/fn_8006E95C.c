#include "game.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

typedef struct GameFlags144 {
    u8 pad0[0x144];
    u32 flags144;
} GameFlags144;

s32 fn_8018A114(void *object, s32 index);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_8006FCE8(GameEntity *entity);
s32 fn_80005378(s32, s32, f32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/*
 * Steps the entity by state92. States 0-4 only count up. State 5 turns owner1060 by at most one degree per call, to follow
 * the slope between link106C and owner1068, and keeps it above a minimum height; it moves on to state 6 when area check 6
 * succeeds. State 6 raises value7EC, and goes back to state 5 when that check fails and owner1060, owner1068 or link106C
 * is low enough.
 */
void fn_8006E95C(GameEntity *entity) {
    Game *game = lbl_803381B0;
    f32 step = game->value52484;
    GameVec3 from = {0.0f, 0.0f, 200.0f};
    GameVec3 to = {0.0f, 0.0f, -200.0f};
    f32 angle = 0.0f; /* matching aid: the original loads this zero on entry */
    f32 height, slack;

    switch (entity->state92) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        entity->state92++;
        break;
    case 5:
        if (entity->owner1068 != NULL && entity->link106C != NULL && !(entity->flagsA14 & 0x80000000)) {
            if (fn_8018A114(&entity->owner1060->vector19C, 6)) {
                entity->flagsA14 |= 0x80000000;
                entity->state92++;
            }
            from.y = entity->owner1068->referenceY;
            to.y = entity->link106C->referenceY;
            if (ABS(from.y - entity->link1074->referenceY) > 150.0f) {
                from.y = entity->link1074->referenceY;
            }
            if (ABS(to.y - entity->link1074->referenceY) > 150.0f) {
                to.y = entity->link1074->referenceY;
            }
            angle = entity->owner1060->transform.rotation.x + fn_800E9124(&to, &from);
            if (angle > 0.017453292f) {
                angle = 0.017453292f;
            }
            if (angle < -0.017453292f) {
                angle = -0.017453292f;
            }
            entity->owner1060->transform.rotation.x -= angle;
            slack = from.y - to.y;
            entity->timer9D4 = slack;
            slack /= 2.3f;
            height = entity->link106C->referenceY + 200.0f + slack;
            if (entity->owner1060->transform.position.y < height) {
                entity->owner1060->transform.position.y = height;
                entity->value7EC = 0.0f;
            }
            if (entity->owner1060->transform.position.z > 20900.0f) {
                entity->state91 = 2;
            }
        }
        break;
    case 6:
        if (entity->value7EC != 0.0f) {
            if (!(game->flagsAA4 & 0x40000000)) {
                fn_8006FCE8(entity);
            }
            if (!(entity->flagsA14 & 0x40000000)) {
                entity->valueA4 = 18.0f;
            }
        }
        if (fn_8018A114(&entity->owner1060->vector19C, 13)) {
            entity->flagsA14 |= 0x20000000;
            entity->valueA4 = 8.0f;
        }
        if (!fn_8018A114(&entity->owner1060->vector19C, 6)) {
            if (entity->link106C->transform.position.y <= entity->link106C->referenceY + 120.0f ||
                entity->owner1068->transform.position.y <= entity->owner1068->referenceY + 120.0f ||
                entity->owner1060->transform.position.y <= entity->link1074->referenceY + 200.0f) {
                entity->flagsA14 &= ~0x80000000;
                entity->state92 = 5;
                entity->valueA4 = 8.0f;
                fn_80005378(2, 40, 60.0f);
                entity->value9E = 7;
                entity->index9C = 0;
                if ((entity->flagsA14 & 0x20000000) && (((GameFlags144 *)lbl_803381B0)->flags144 & 0x01000000)) {
                    fn_80129E1C(entity, 4, 0);
                    entity->index9C4 = 0;
                } else {
                    fn_800FE8C0(entity, 3, 0);
                }
            }
            if (entity->owner1060->transform.position.z > 19000.0f &&
                entity->owner1060->transform.position.y < 0.0f) {
                fn_800FE8C0(entity, 3, 0);
            }
        }
        entity->value7EC += step * 1.6f;
        break;
    }
}
