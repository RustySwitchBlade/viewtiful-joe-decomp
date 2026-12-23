#include "game.h"
#include "game_entity.h"

/* The object fn_800EF7A8 updates; only the fields used here. */
typedef struct MovingObject {
    GameTransform transform;
    u8 pad78[0x90 - 0x78];
    u8 kind90;
    u8 pad91[0x95 - 0x91];
    u8 mode95;
    u8 pad96[0xA4 - 0x96];
    f32 angleStepA4;
    f32 radiusA8;
    u8 padAC[0x250 - 0xAC];
    u32 link250;
    u8 pad254[0x7AC - 0x254];
    GameVec3 base7AC;
    u8 pad7B8[0x808 - 0x7B8];
    struct MovingObject *part808;
} MovingObject;

MovingObject *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800EA618(void *link, MovingObject *entity, s32 mode);

/* Sets up the object fn_800EF7A8 moves. The high four bits of mode95, which are cleared, choose the position and
 * rotation of a second object (part808) that is created and linked to this one; none is created if they are 0. */
void fn_800EF578(MovingObject *entity)
{
    s32 kind = 3;
    GameVec3 position = {0.0f, 0.0f, 0.0f};
    GameVec3 rotation = {0.0f, 0.0f, 0.0f};
    s32 side;
    MovingObject *part;

    entity->angleStepA4 = 1.0f;
    entity->radiusA8 = 1.0f;
    entity->base7AC = entity->transform.position;
    side = entity->mode95 >> 4;
    entity->mode95 &= 0xF;
    if (side != 0) {
        switch (side) {
        case 1:
            position.y = 50.0f;
            position.z = 125.0f;
            break;
        case 2:
            position.y = 50.0f;
            position.z = -125.0f;
            break;
        case 3:
            position.y = -50.0f;
            position.z = 125.0f;
            rotation.y = 3.1415927f;
            rotation.z = -3.1415927f;
            break;
        case 4:
            position.y = -50.0f;
            position.z = -125.0f;
            rotation.y = 3.1415927f;
            rotation.z = -3.1415927f;
            break;
        case 5:
            position.y = 50.0f;
            position.z = 0.0f;
            break;
        case 6:
            position.y = -50.0f;
            position.z = 0.0f;
            rotation.y = 3.1415927f;
            rotation.z = -3.1415927f;
            break;
        }
        if (entity->mode95 == 5) {
            kind = 2;
        }
        part = fn_8009F3C4(-1, 7, 0x9F, kind, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x1000202, 0xFF, 0);
        entity->part808 = part;
        if (part != NULL) {
            part->transform.position = position;
            part->transform.rotation = rotation;
            fn_800EA618(&part->link250, entity, -1);
        }
    }
    entity->kind90 = 1;
}
