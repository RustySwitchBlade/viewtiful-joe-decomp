#include "game.h"
#include "game_entity.h"

#define GAME_PI 3.1415927f

extern void (*lbl_8021B0A4[])(GameEntity *);

f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
void fn_80084890(void *entity);
int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);

/* Unless bit 0x2000 of flagsA80 is set, lowers value7EC by the time step to no less than -5 and adds it times the
   step to position.y. Stops the entity at 40 above referenceY, then calls the state91 handler. */
void fn_800840D4(GameEntity *entity) {
    f32 dt = lbl_803381B0->value52484;
    f32 floorY;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        entity->value7EC -= dt;
        if (entity->value7EC < -5.0f) {
            entity->value7EC = -5.0f;
        }
        entity->transform.position.y += entity->value7EC * dt;
    }
    floorY = entity->referenceY + 40.0f;
    if (entity->transform.position.y < floorY) {
        entity->value260 = floorY;
        entity->transform.position.y = floorY;
        entity->flags7E8 = 0;
        entity->value7EC = 0.0f;
        entity->speed7F0 = 0.0f;
        entity->state7E7 = 0;
    }
    lbl_8021B0A4[entity->state91](entity);
}

/* State 0 sets rotation.y to 0 or pi depending on which side of target820 the entity is (by z, or by the sign of
   fn_80033188 when bit 0x40000000 of flagsA8C is set), sets the speeds and goes on to state 1. State 1 calls
   fn_800FE8C0 after 360 time units, when state2C0 or bit 0x20 of flags174 is set, when position.y is 40 or less above
   referenceY while state7E7 is 0, or when it reaches limit2E0; otherwise fn_800FE970. Every call then raises value7EC
   and moves the entity with fn_800FE808. */
void fn_80084194(GameEntity *entity) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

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
        entity->state7E7 = 2;
        entity->value7EC = 24.0f;
        entity->speed7F0 = -16.8f;
        entity->flags7E8 = 0x80000100;
        entity->state2C0 = 0;
        fn_800E348C(entity, 1, 0, 5, 3);
        entity->valueA8 = 0.0f;
        entity->state92++;
        /* fallthrough */
    case 1:
        fn_800E36CC(entity);
        entity->valueA8 += dt;
        if (entity->valueA8 > 360.0f || entity->state2C0 != 0 || (entity->flags174 & 0x20)) {
            fn_800FE8C0(entity, 3, 0);
        } else if (entity->transform.position.y <= entity->referenceY + 40.0f && entity->state7E7 == 0) {
            fn_800FE8C0(entity, 3, 0);
        } else if (entity->transform.position.y >= entity->limit2E0) {
            fn_800FE8C0(entity, 3, 0);
        } else {
            fn_800FE970(player, entity, 0, NULL, 45.0f, 0x10020000, 10);
        }
        break;
    }
    entity->value7EC += (entity->value7EC > 0.0f ? 1.4f : 0.7f) * dt;
    fn_800FE808(entity, entity->speed7F0 * dt, entity->transform.rotation.y);
}
