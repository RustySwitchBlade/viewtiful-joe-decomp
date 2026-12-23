#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_8005D564(GameEntity *, int, int);

/* Sets value7EC, speed7F0 and flags7E8, snaps rotation.y to 0 or pi, then moves each frame until position.y is at or
   below referenceY with state7E7 at 0 and value7EC at most 0. */
void fn_8005AB44(GameEntity *entity) {
    f32 dt = lbl_803381B0->value52484;

    switch (entity->state93) {
    case 0:
        fn_800E348C(entity, 3, 0, 20, 4);
        entity->state7E7 = 1;
        entity->value7EC = 12.5f;
        entity->speed7F0 = 4.0f;
        entity->flags7E8 = 0x80000101;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000101;
        } else {
            entity->flags7E8 = 0x81000101;
        }
        entity->transform.rotation.y = entity->transform.rotation.y < 1.5707964f ? 0.0f : 3.1415927f;
        fn_8005D564(entity, 0, 0);
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->speed7F0 * dt, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 && entity->value7EC <= 0.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        } else {
            entity->value7EC += dt * (entity->value7EC > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
}
