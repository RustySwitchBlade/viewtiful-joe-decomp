/* Runs entity states 0 to 2. State 0 turns the entity about y until its position is at or below referenceY;
 * state 1 spawns five objects of type 0x126 around it; state 2 does nothing. */
#include "game.h"

extern f32 lbl_80338110;

void fn_80067D0C(GameEntity *);
void fn_80067FB8(GameEntity *);
void fn_8009F65C(s32);
void fn_800A3FB8(GameEntity *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);

void fn_800692CC(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 position;
    GameWorldObject *object;

    entity->state830 = 0;
    switch (entity->state91) {
    case 0:
        entity->flagsA14 |= 0x40000000;
        entity->offset268.z = 0.0f;
        fn_80067FB8(entity);
        entity->flags8C &= ~0x8000;
        if (lbl_803381B0->modeC8C == 0 && lbl_803381B0->padC8D[0] == 0) { /* bytes 0xC8C and 0xC8D */
            player->state830 = 0xFF;
        }
        fn_80067D0C(entity);
        lbl_803381B0->flagsA78 &= ~0x800000;
        lbl_803381B0->value1BC8 = 0.0f;
        lbl_803381B0->value1BB4 = 0.0f;
        lbl_803381B0->value1BA8 = 0.0f;
        entity->transform.rotation.y += lbl_80338110 * 0.17453294f;
        if (entity->transform.position.y <= entity->referenceY) {
            if (lbl_803381B0->modeC8C == 0 && lbl_803381B0->padC8D[0] == 0) {
                fn_8009F65C(1);
            }
            entity->transform.rotation.x = 0.0f;
            entity->transform.position.y = entity->referenceY;
            entity->state91++;
        }
        break;
    case 1:
        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 15.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += 200.0f;
        position.y += 60.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += -200.0f;
        position.y += 60.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 60.0f;
        position.z += 200.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 60.0f;
        position.z += -200.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        fn_80129D10(0, 0x71);
        fn_800A3FB8(entity, 5);
        entity->state91++;
        break;
    case 2:
        break;
    }
}
