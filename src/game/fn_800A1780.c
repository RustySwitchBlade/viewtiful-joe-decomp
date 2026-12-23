#include "game.h"
#include "game_entity.h"

/* The data at 0x114 of a type-0x121 object. */
typedef struct Data121 {
    GameVec3 vector0;
    GameVec3 vectorC;
    f32 value18;
    u8 pad1C[0x24 - 0x1C];
    u8 kind24; /* copied from the owner's 0x90..0x93 bytes */
    u8 state25;
    u8 state26;
    u8 state27;
} Data121;

GameTransform *fn_8019D610(u32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800EA618(void *, GameEntity *, int);
void fn_800A407C(GameEntity *, s32);

/* Creates a type-0x121 object at position184 of the entity plus the position of its joint 0, and gives it the vector and
   the value; not while byte 0xF1 of the game is 3 or byte 0x160 is 7. */
void fn_800A1780(GameEntity *entity, const GameVec3 *vector, f32 value)
{
    GameTransform *joint = fn_8019D610(entity->value84, 0);
    GameVec3 position;
    GameWorldObject *object;
    Data121 *data;

    if (lbl_803381B0->resetArea[0x11] != 3 && lbl_803381B0->resetArea[0x80] != 7) {
        position.x = entity->position184.x + joint->position.x;
        position.y = entity->position184.y + joint->position.y;
        position.z = entity->position184.z + joint->position.z;
        object = fn_800C513C(0x121, 0x1E, &position);
        if (object != NULL) {
            data = (Data121 *)&object->vector114;
            object->flags248 |= 0x40000;
            object->group24C = entity->group794;
            object->value10B = 1;
            object->valueB4 = 120.0f;
            object->flags10C = 0x01040100;
            object->value238 = 60.0f;
            object->position90.z = 0.2f;
            object->value9C -= 0.01f;
            fn_800EA618(&object->unk258, entity, -1);
            data->vector0.x = vector->x;
            data->vector0.y = vector->y;
            data->vector0.z = vector->z;
            data->value18 = value;
            data->vectorC.x = object->position264.x;
            data->vectorC.y = object->position264.y;
            data->vectorC.z = object->position264.z;
            data->kind24 = entity->kind90;
            data->state25 = entity->state91;
            data->state26 = entity->state92;
            data->state27 = entity->state93;
            if (entity->flags8C & 0x08000000) {
                fn_800A407C(entity, vector->y > 50.0f ? 0 : 1);
            }
        }
    }
}
