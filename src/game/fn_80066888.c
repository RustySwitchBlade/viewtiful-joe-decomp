#include "game.h"

extern f32 lbl_80338110;

s32 fn_80067DD0(GameEntity *entity);
s32 fn_80067EB8(GameEntity *entity);
s32 fn_80068FE4(GameEntity *entity);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
int fn_800E95A8(const GameTransform *a, const GameTransform *b);
void fn_800FE8C0(GameEntity *entity, s32, s32);
s32 fn_8012A688(void *out, s32 value, GameEntity *entity, s32, s32);
f32 sqrtf(f32);

/*
 * Less than 100 above referenceY it calls fn_800FE8C0, which sets kind90 to 1 and clears the state bytes. Otherwise it
 * steps state92: 1 waits until valueA4 reaches 10; 2 makes the same call once fn_800E95A8 gives 0 for the player at a
 * distance of 900 or more, valueA4 reaches 120, fn_80068FE4 gives nonzero or bit 5 of flags174 is set.
 */
void fn_80066888(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 distance;

    if (entity->transform.position.y < entity->referenceY + 100.0f) {
        fn_800FE8C0(entity, 1, 0);
        return;
    }
    fn_80067DD0(entity);
    switch (entity->state92) {
    case 0:
        if (entity->state94 == 0x97) {
            fn_8012A688((u8 *)entity + 0xB44, 5, entity, 0, 0);
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 1:
        fn_80067EB8(entity);
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 10.0f) {
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        fn_80067EB8(entity);
        distance = sqrtf(fn_800E90EC(&entity->transform.position, &player->transform.position));
        entity->valueA4 += lbl_80338110;
        if ((fn_800E95A8(&entity->transform, &player->transform) == 0 && distance >= 900.0f) || entity->valueA4 >= 120.0f ||
            fn_80068FE4(entity) != 0 || (entity->flags174 & 0x20)) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
