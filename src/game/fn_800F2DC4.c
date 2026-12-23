#include "game.h"
#include "game_entity.h"

s32 fn_80005378(s32, s32, f32);
int fn_80129E1C(GameEntity *entity, int sound, int b);

/* Keeps y within 9320..10280 and z within 2620..4380. countA2 holds the last limit reached; reaching another one
 * negates target7B8.x and turns value7AC by -PI/2. value7AC is kept within PI. */
void fn_800F2DC4(GameEntity *entity)
{
    s32 hit = 0;

    if (entity->transform.position.y < 9320.0f) {
        entity->transform.position.y = 9320.0f;
        if (entity->countA2 != 0) {
            entity->countA2 = 0;
            hit = 1;
        }
    } else if (entity->transform.position.y > 10280.0f) {
        entity->transform.position.y = 10280.0f;
        if (entity->countA2 != 1) {
            entity->countA2 = 1;
            hit = 1;
        }
    }
    if (entity->transform.position.z > 4380.0f) {
        entity->transform.position.z = 4380.0f;
        if (entity->countA2 != 2) {
            entity->countA2 = 2;
            hit = 1;
        }
    } else if (entity->transform.position.z < 2620.0f) {
        entity->transform.position.z = 2620.0f;
        if (entity->countA2 != 3) {
            entity->countA2 = 3;
            hit = 1;
        }
    }
    if (hit != 0) {
        fn_80005378(1, 0xA, 8.0f);
        fn_80129E1C(entity, 0, 0);
        entity->value7AC -= 1.5707964f;
        entity->target7B8.x = -entity->target7B8.x;
    }
    while (entity->value7AC >= 3.1415927f) {
        entity->value7AC -= 6.2831855f;
    }
    while (entity->value7AC <= -3.1415927f) {
        entity->value7AC += 6.2831855f;
    }
}
