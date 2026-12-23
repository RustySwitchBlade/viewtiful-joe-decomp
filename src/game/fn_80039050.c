#include "game.h"
#include "game_entity.h"

f32 sinf(f32 angle);
extern void (*lbl_80216960[])(GameEntity* entity);

/* Bobs the entity up and down: advances a phase angle, wrapped into (-pi, pi) */
void fn_80039050(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;

    entity->angle7B0 += step * 0.1f;
    while (entity->angle7B0 >= GAME_PI) {
        entity->angle7B0 -= GAME_TAU;
    }
    while (entity->angle7B0 <= -GAME_PI) {
        entity->angle7B0 += GAME_TAU;
    }
    entity->transform.position.y += sinf(entity->angle7B0) * 0.5f * step;
    lbl_80216960[entity->state92](entity);
    entity->timer9D8 = 20.0f;
}
