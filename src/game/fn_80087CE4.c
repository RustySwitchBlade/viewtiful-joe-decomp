#include "game.h"
#include "game_entity.h"

int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800DDA94(GameEntity *entity, void *table, s32 count);
void fn_8019D93C(GameEntity *entity);
extern f32 lbl_80338138;
extern u8 lbl_8021B7E8[];

/* Moves the entity to x = 0 or y = 250, waits, then lowers offset268.z until the entity is
   800 or more behind the player in z. */
void fn_80087CE4(GameEntity *entity) {
    GameEntity *player = &lbl_802C6280;

    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0, 5);
        entity->state92++;
        break;
    case 1:
        if (entity->state95 == 0) {
            entity->transform.position.x += (0.0f - entity->value7AC) / 60.0f;
            if (entity->transform.position.x <= 0.0f) {
                entity->transform.position.x = 0.0f;
                entity->valueA4 = 0.0f;
                entity->state92++;
            }
        } else {
            entity->transform.position.y += (250.0f - entity->angle7B0) / 60.0f;
            if (entity->transform.position.y >= 250.0f) {
                entity->transform.position.y = 250.0f;
                entity->valueA4 = 0.0f;
                entity->state92++;
            }
        }
        break;
    case 2:
        entity->valueA4 += lbl_80338138;
        if (entity->valueA4 >= 20.0f) {
            entity->state92++;
        }
        break;
    case 3:
        entity->offset268.z -= lbl_80338138;
        if (entity->offset268.z <= -6.0f) {
            entity->offset268.z = -6.0f;
            if (entity->flags8C & 4) {
                fn_800DDA94(entity, lbl_8021B7E8, 2);
            }
        }
        if (player->transform.position.z - entity->transform.position.z >= 800.0f) {
            entity->flags7A8 |= 0x80000000;
            return;
        }
        break;
    }

    if (entity->flags8C & 0x40) {
        entity->flags8C |= 4;
    } else if (entity->transform.position.z - player->transform.position.z >= 800.0f) {
        entity->flags8C &= ~4;
    } else {
        entity->flags8C |= 4;
    }
    entity->timer9D8 += lbl_80338138;
    if (entity->timer9D8 > 10.0f) {
        entity->timer9D8 = 10.0f;
    }
    fn_8019D93C(entity);
}
