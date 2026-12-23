#include "game.h"

int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Moves the entity down to 40 above referenceY while rotation.x rises to 0 and value78, value7C and scale80 to 1.
   Once it is there, puts it 10 below referenceY and calls fn_800FE8C0(entity, 1, 2). */
void fn_80086570(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    if (entity->state92 == 0) {
        fn_80129E1C(entity, 0, 0);
        entity->state92++;
    }
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        entity->value7EC -= step * 1.8f;
        if (entity->value7EC < -20.0f) {
            entity->value7EC = -20.0f;
        }
        entity->transform.position.y += entity->value7EC * step;
    }
    if (entity->transform.position.y < entity->referenceY + 40.0f) {
        entity->value260 = entity->referenceY + 40.0f;
        entity->flags7E8 = 0;
        entity->value7EC = 0.0f;
        entity->transform.position.y = entity->referenceY + 40.0f;
        entity->speed7F0 = 0.0f;
        entity->state7E7 = 0;
    }
    entity->transform.rotation.x += step * 0.06f;
    if (entity->transform.rotation.x > 0.0f) {
        entity->transform.rotation.x = 0.0f;
    }
    entity->value78 += step * 0.03f;
    if (entity->value78 > 1.0f) {
        entity->value78 = 1.0f;
    }
    entity->value7C += step * 0.03f;
    if (entity->value7C > 1.0f) {
        entity->value7C = 1.0f;
    }
    entity->scale80 += step * 0.03f;
    if (entity->scale80 > 1.0f) {
        entity->scale80 = 1.0f;
    }
    if (entity->transform.position.y <= entity->referenceY + 40.0f) {
        fn_80129E1C(entity, 2, 0);
        entity->transform.position.y = entity->value260 = entity->referenceY - 10.0f;
        fn_800FE8C0(entity, 1, 2);
    }
}
