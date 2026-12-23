#include "game.h"
#include "game_entity.h"

extern f32 lbl_80338148;
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
f32 fn_800E9510(const GameTransform *a, const GameTransform *b);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32 x);
void fn_800FE8C0(GameEntity *entity, s32, s32);
s32 fn_8019D630(void);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
void fn_80093A64(GameEntity *entity);

/* An entry of the actor array: a GameEntity cut off at 0x1270, the array's stride. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0x1060 - 0x95];
    GameEntity *owner1060;
    u8 pad1064[0x1270 - 0x1064];
} Actor;

typedef struct {
    u8 pad0[4];
    Actor *actors;
    u8 pad8[0x38 - 8];
    u32 actorCount;
} ActorGame;

#define ACTORS ((ActorGame *)lbl_803381B0)

/* Turns the entity towards lbl_802C6280 unless state95 is 1, then calls fn_800FE8C0(entity, 1, 1) if it faces
   lbl_802C6280 within a degree. With state95 other than 1 it must also be less than 500 away, and no actor with
   state94 0x7E may have this entity as its owner1060. */
void fn_80093714(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    Actor *other;
    f32 distance;
    f32 angle;
    s32 found;

    if (entity->state95 != 1) {
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, lbl_80338148 * 0.017453292f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
    }
    angle = fn_800E9510(&entity->transform, &player->transform);
    distance = sqrtf(fn_800E90EC(&entity->transform.position, &player->transform.position));
    found = 0;
    for (other = ACTORS->actors; other < &ACTORS->actors[ACTORS->actorCount]; other++) {
        if ((other->flags8C & 3) == 3 && other->state94 == 0x7E && other->owner1060 == entity) {
            found = 1;
            break;
        }
    }
    if (entity->state95 == 1) {
        distance = 0.0f;
        found = 0;
    }
    if (found == 0 && distance < 500.0f && angle > -0.017453292f && angle < 0.017453292f) {
        fn_800FE8C0(entity, 1, 1);
    }
}

void fn_800938E0(GameEntity *entity)
{
    s8 swing;
    f32 limit;

    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->valueA4 = 0.0f;
        break;
    case 1:
        swing = (s8)fn_8019D630() % 3;
        entity->transform.rotation.z = (f32)swing * 3.1415927f / 180.0f;
        entity->valueA4 += lbl_80338148;
        if (entity->valueA4 >= 30.0f) {
            fn_80129E1C(entity, 0, 0);
            fn_80093A64(entity);
            entity->transform.rotation.z = 0.0f;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->valueA4 += lbl_80338148;
        if (entity->state95 == 1) {
            limit = 180.0f;
        } else {
            limit = 60.0f;
        }
        if (entity->valueA4 >= limit) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
