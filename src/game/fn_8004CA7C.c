#include "game.h"
#include "game_entity.h"

int fn_8004CC3C(GameEntity *entity);
int fn_8004CC44(GameEntity *entity);
int fn_8004D6D4(GameEntity *entity, u32, int, int, int);
int fn_800E36CC(GameEntity *entity);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
f32 fn_8019D6A4(void);

/* Turns the entity towards lbl_802C6280 while valueA4 counts down, then calls fn_8004CC44.
   The position computed at the end is not used. */
void fn_8004CA7C(GameEntity *entity)
{
    GameVec3 position;
    GameEntity *player = &lbl_802C6280;

    entity->valueA4 -= lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        if (fn_8004CC3C(entity) != 0) {
            return;
        }
        fn_8004D6D4(entity, 0x80000000, 0, 1, 4);
        entity->state92++;
    case 1:
        entity->valueA4 = fn_8019D6A4() * 30.0f + 42.0f;
        entity->state92++;
    case 2:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        if (entity->valueA4 < 0.0f) {
            fn_8004CC44(entity);
        }
        break;
    }
    position = entity->vector19C;
    position.y += 80.0f;
}
