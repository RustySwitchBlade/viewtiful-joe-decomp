#include "game.h"
#include "game_entity.h"

#define HANDLE_B44(entity) ((s32 *)((u8 *)(entity) + 0xB44))

extern f32 lbl_80338110;
/* This function's last constant, 200.0f; fn_800675E4.c defines it. */
extern const f32 lbl_801FB8C0 __attribute__((section(".rodata")));
f32 sqrtf(f32 x);
void fn_80067DD0(GameEntity *entity);
void fn_80067FD8(GameEntity *entity, s32 state);
void fn_80068020(GameEntity *entity, s32 noShot);
void fn_80068610(GameEntity *entity, f32, f32);
s32 fn_80068FE4(void *thing);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
int fn_800E95A8(const GameTransform *a, const GameTransform *b);
void fn_8012A688(s32 *handle, s32 id, GameEntity *entity, s32, s32);

/*
 * Calls fn_80067FD8 at once while the entity is less than 100 above referenceY. Otherwise, unless flag 0x08000000 is
 * set, it turns rotation.x towards a fixed angle. state92 then sets flags, waits for flag 0x01000000 and calls
 * fn_80068020 until the timer ends or one of the other end conditions holds.
 */
void fn_800672E4(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 distance;

    if (entity->transform.position.y < entity->referenceY + 100.0f) {
        fn_80067FD8(entity, 3);
        return;
    }
    fn_80067DD0(entity);
    if (!(entity->flagsA14 & 0x08000000)) {
        entity->transform.rotation.x +=
            fn_800E9408(entity->transform.rotation.x, 0.69813174f, lbl_80338110 * 0.017453292f);
        while (entity->transform.rotation.x >= 3.1415927f) {
            entity->transform.rotation.x -= 6.2831855f;
        }
        while (entity->transform.rotation.x <= -3.1415927f) {
            entity->transform.rotation.x += 6.2831855f;
        }
    }
    switch (entity->state92) {
    case 0:
        if (entity->state94 == 0x97) {
            fn_8012A688(HANDLE_B44(entity), 5, entity, 0, 0);
        }
        entity->flagsA14 |= 0x04000000;
        if (entity->state94 == 0x97) {
            entity->flagsA14 |= 0x01000000;
        }
        entity->mode9B4 = 0;
        entity->valueA4 = 0.0f;
        entity->timerA00 = 0.0f;
        entity->state92++;
        break;
    case 1:
        fn_80068610(entity, 0.0f, 0.5f);
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 180.0f) {
            fn_80067FD8(entity, 3);
        } else if ((entity->flagsA14 & 0x01000000) && entity->valueA4 >= 0.0f) {
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (entity->mode9B4 > 2 && !(entity->flagsA14 & 0x08000000)) {
            fn_80068610(entity, 10.0f, 1.0f);
        }
        fn_80068020(entity, 0);
        distance = sqrtf(fn_800E90EC(&entity->transform.position, &player->transform.position));
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 > 240.0f || fn_80068FE4(entity) != 0 ||
            ((lbl_803381B0->flagsAA4 & 0x40000000) && entity->mode9BA > 4) ||
            (entity->valueA4 > 120.0f && distance >= lbl_801FB8C0 && !fn_800E95A8(&entity->transform, &player->transform)) ||
            (entity->flags174 & 0x20)) {
            fn_80067FD8(entity, 3);
        }
        break;
    }
}
