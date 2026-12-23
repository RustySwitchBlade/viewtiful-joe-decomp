#include "game.h"
#include "game_entity.h"

void fn_8019CAC0(void *);
GameWorldObject *fn_800C503C(s32 type, s32 a, u32 b, s32 c);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Sets rotation.x by state91 and by whether target820 is further along z than the entity, then replaces objectFE0
 * with a new object 0x29F whose vector74.z is minus that angle, wrapped to +-pi. */
void fn_800B7CB0(GameEntity *e)
{
    GameWorldObject *object;

    switch (e->state91) {
    case 0:
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.x = GAME_PI;
        } else {
            e->transform.rotation.x = 0.0f;
        }
        break;
    case 1:
        e->transform.rotation.x = -1.5707964f;
        break;
    case 2:
    case 3:
    case 4:
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.x = -2.3561945f;
        } else {
            e->transform.rotation.x = -0.7853982f;
        }
        break;
    case 5:
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.x = GAME_PI;
        } else {
            e->transform.rotation.x = 0.0f;
        }
        break;
    case 6:
        e->transform.rotation.x = -1.5707964f;
        break;
    case 7:
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.x = 2.3561945f;
        } else {
            e->transform.rotation.x = 0.7853982f;
        }
        break;
    }
    while (e->transform.rotation.x >= GAME_PI) e->transform.rotation.x -= GAME_TAU;
    while (e->transform.rotation.x <= -GAME_PI) e->transform.rotation.x += GAME_TAU;

    e->valueA4 = 0.0f;
    e->state830 = 0;
    e->value796 = 0;
    e->state95 = 8;
    e->owner7A4 = &lbl_802C6280;
    e->value274 = 0xFF;
    e->value275 = 0x80;
    e->value276 = 0x80;
    e->alpha277 = 0xFF;
    if (e->objectFE0 != NULL) {
        fn_8019CAC0(e->objectFE0);
    }
    object = fn_800C503C(0x29F, 1, e->value84, 0);
    if (object != NULL) {
        object->flagsD0 |= 0x4000;
        object->flags10C = 0x01040100;
        object->valueB4 = 120.0f;
        object->position90.z = 1.2f;
        if (e->transform.rotation.x < 0.0f) {
            object->vector74.z = -e->transform.rotation.x;
        } else {
            object->vector74.z = GAME_TAU - e->transform.rotation.x;
        }
        while (object->vector74.z >= GAME_PI) object->vector74.z -= GAME_TAU;
        while (object->vector74.z <= -GAME_PI) object->vector74.z += GAME_TAU;
        object->valueD4 = -1;
    }
    e->objectFE0 = object;
    fn_800FE8C0(e, 1, 0);
}
