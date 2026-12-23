#include "game.h"
#include "game_entity.h"

#define GAME_PI 3.1415927f

extern GameEntity lbl_802C6280;

f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
void fn_80084890(void *entity);
int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);

/* State 0 sets rotation.y to 0 or pi depending on which side of target820 the entity is (by z, or by the sign of
   fn_80033188 when bit 0x40000000 of the game's word at 0xA8C is set), keeps position.y in angle7B0 and goes on to
   state 1. State 1 sets position.y from angle7B0 and the growing target7B8.y while valueA4 counts down from 60, and
   moves the entity with fn_800FE808. It calls fn_800FE8C0 when position.y is at or below referenceY after that. Then,
   when position.y is at or above limit2E0, after 360 time units, or when state2C0 or bit 0x20 of flags174 is set, it
   calls fn_800FE8C0, and otherwise fn_800FE970. */
void fn_800843D0(GameEntity *entity) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

    entity->value7EC = dt;
    switch (entity->state92) {
    case 0:
        if (entity->flags7A8 & 0x200) {
            fn_80084890(entity);
        }
        entity->state830 = 0;
        entity->flags8C &= ~0x8000;
        entity->flags7A8 |= 0x10;
        if (!(lbl_803381B0->flagsA8C & 0x40000000)) {
            entity->transform.rotation.y = entity->target820.z > entity->transform.position.z ? 0.0f : GAME_PI;
        } else {
            entity->transform.rotation.y =
                fn_80033188(&entity->target820, &entity->transform.position) < 0.0f ? 0.0f : GAME_PI;
        }
        entity->valueA4 = 60.0f;
        entity->angle7B0 = entity->transform.position.y;
        entity->valueA8 = 0.0f;
        entity->target7B8.y = 0.0f;
        entity->state2C0 = 0;
        fn_800E348C(entity, 1, 0, 5, 3);
        entity->state92++;
        /* fallthrough */
    case 1:
        fn_800E36CC(entity);
        if (entity->valueA4 > 0.0f) {
            entity->transform.position.y = entity->angle7B0 + entity->target7B8.y;
        }
        entity->target7B8.y += 4.0f * dt;
        if (entity->target7B8.y > 60.000004f) {
            entity->target7B8.y = 60.000004f;
        }
        entity->speed7F0 = -16.8f;
        fn_800FE808(entity, dt * entity->speed7F0, entity->transform.rotation.y);
        entity->valueA4 -= dt;
        if (entity->valueA4 < 0.0f && entity->transform.position.y <= entity->referenceY) {
            fn_800FE8C0(entity, 3, 0);
        }
        entity->valueA8 += dt;
        if (entity->valueA8 > 360.0f || entity->state2C0 != 0 || (entity->flags174 & 0x20)
            || entity->transform.position.y >= entity->limit2E0) {
            fn_800FE8C0(entity, 3, 0);
        } else {
            fn_800FE970(player, entity, 0, NULL, 45.0f, 0x10020000, 10);
        }
        break;
    }
}
