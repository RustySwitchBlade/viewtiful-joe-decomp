#include "game.h"

int fn_80129E1C(GameEntity *, int, int);
void fn_800A1198(GameEntity *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
void fn_8006A5D8(s32, GameVec3 *, f32);

/* Creates objects 0x218-0x220 at the entity's position and sets the top bit of flags7A8. */
void fn_8006A4D8(GameEntity *e) {
    GameVec3 position;

    fn_80129E1C(e, 1, 0);
    position = e->transform.position;
    fn_8006A5D8(0x218, &position, 2.4f);
    fn_8006A5D8(0x219, &position, 2.4f);
    fn_8006A5D8(0x21A, &position, 2.4f);
    fn_8006A5D8(0x21B, &position, 2.4f);
    fn_8006A5D8(0x21C, &position, 2.4f);
    fn_8006A5D8(0x21D, &position, 2.4f);
    fn_8006A5D8(0x21E, &position, 2.4f);
    fn_8006A5D8(0x21F, &position, 2.4f);
    fn_8006A5D8(0x220, &position, 2.4f);
    fn_800A1198(e);
    e->flags7A8 |= 0x80000000;
}

void fn_8006A5D4(void) {
}

/* Creates object type at position, with random value88 and vector58, and position90.z set to scale. */
void fn_8006A5D8(s32 type, GameVec3 *position, f32 scale) {
    GameWorldObject *object = fn_800C513C(type, 2, position);

    if (object != NULL) {
        object->flags248 |= 0x40000;
        object->group24C = 0;
        object->valueC4 = 0.94f;
        object->value70 = -1.0f;
        object->value88 = ((u8)(fn_8019D630() % 6) - 3) * 360.0f * (1.0f / 4096.0f);
        object->vector58.y = (u8)(fn_8019D630() % 10) + 10;
        object->vector58.z = (u8)(fn_8019D630() % 10) + 2;
        if (fn_8019D630() & 1) {
            object->vector58.z = -object->vector58.z;
        }
        object->vector58.x = 5 - (u8)(fn_8019D630() % 10);
        object->value88 = ((u8)(fn_8019D630() % 3) + 5) * 360.0f * (1.0f / 4096.0f);
        if (fn_8019D630() & 1) {
            object->value88 = -object->value88;
        }
        object->position90.z = scale;
    }
}
