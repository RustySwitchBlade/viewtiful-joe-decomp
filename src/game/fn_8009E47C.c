#include "game.h"
#include "game_entity.h"

/* Steps timerB0 and evaluates a quadratic Bezier curve at its old value, from (angle7B0, value7B4)
   to (value7C8, value7CC). The middle point is recomputed into target7B8 on every call. */
void fn_8009E47C(GameEntity *entity) {
    f32 t = entity->timerB0;
    f32 step = lbl_803381B0->value52484;
    f32 s;

    entity->flags7A8 |= 0x20;
    entity->target7B8.x = 0.0f;
    entity->target7B8.y = entity->angle7B0 + entity->value9DC;
    entity->target7B8.z = entity->value7B4 + (entity->value7CC - entity->value7B4) * 0.5f;
    s = 1.0f - t;
    entity->transform.position.y =
        s * s * entity->angle7B0 + 2.0f * t * s * entity->target7B8.y + t * t * entity->value7C8;
    entity->transform.position.z =
        s * s * entity->value7B4 + 2.0f * t * s * entity->target7B8.z + t * t * entity->value7CC;
    entity->position184.y = entity->transform.position.y;
    entity->position184.z = entity->transform.position.z;
    entity->timerB0 += entity->valueA8 * step;
}
