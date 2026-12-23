#include "game.h"
#include "game_entity.h"

u32 fn_8019D630(void);
f32 fn_8019D6A4(void);

/* The fields of the created object that fn_800A0DB0 uses. */
typedef struct SpawnedObject {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x70 - 0x64];
    f32 value70;
    u8 pad74[0x114 - 0x74];
    GameVec3 vector114;
    u8 pad120[0x248 - 0x120];
    u32 flags248;
    u8 group24C;
    u8 value24D;
    u8 pad24E[0x360 - 0x24E];
    u32 flags360;
} SpawnedObject;

SpawnedObject* fn_800C513C(int type, int a, GameVec3* position);

/* The part of the amount that one object of type 0xE0, 0xDF, 0xDE and 0xDD stands for. */
const u16 lbl_801FEBE8[4] __attribute__((section(".rodata"))) = {100, 50, 10, 1};

/*
 * Splits amount into 100s, 50s, 10s and 1s and creates one object per part, 30 to 130 above the origin. The object's
 * vector58.y grows with the number created so far. Its x (not set when position.x is 0) is random either way; y and z
 * are random too when randomVector is set.
 */
void fn_800A0DB0(GameVec3* origin, int amount, int randomVector, f32 angle) {
    GameEntity* player = &lbl_802C6280;
    SpawnedObject* object;
    GameVec3 position;
    int created;
    int count;
    int index;
    int i;
    int j;

    if (amount == 0) {
        return;
    }
    created = 0;
    for (index = 0, i = 0; i < 4; index++, i++) {
        count = amount / lbl_801FEBE8[index];
        if (count != 0) {
            for (j = 0; j < count; j++) {
                position.x = origin->x;
                position.y = origin->y + 30.0f + fn_8019D6A4() * 100.0f;
                position.z = origin->z + (created & 1) * 20;
                object = fn_800C513C(0xE0 - index, 0xE, &position);
                if (object != NULL) {
                    GameVec3* copy = &object->vector114;

                    object->flags360 |= 0x20;
                    object->flags248 |= 0x40000;
                    object->group24C = player->group794;
                    object->value24D = (fn_8019D630() & 3) * 2 + (j & 7);
                    if (randomVector != 0) {
                        if (object->position.x < 0.0f) {
                            object->vector58.x = fn_8019D6A4() * 5.0f + 2.0f;
                        } else if (object->position.x > 0.0f) {
                            object->vector58.x = -2.0f - fn_8019D6A4() * 5.0f;
                        }
                        object->vector58.y = created + 20.0f + i + fn_8019D6A4() * 5.0f;
                        if (fn_8019D630() & 1) {
                            object->vector58.z = j + fn_8019D6A4() * 7.0f;
                        } else {
                            object->vector58.z = -j - fn_8019D6A4() * 7.0f;
                        }
                    } else {
                        if (object->position.x < 0.0f) {
                            object->vector58.x = fn_8019D6A4() * 3.0f;
                        } else if (object->position.x > 0.0f) {
                            object->vector58.x = -(fn_8019D6A4() * 3.0f);
                        }
                        object->vector58.y = created + 8.0f + i;
                        if (angle >= 1.5707964f) {
                            object->vector58.z = j + 2.0f;
                        } else {
                            object->vector58.z = -2.0f - j;
                        }
                    }
                    object->value70 = 1.8f;
                    copy->x = object->vector58.x;
                    copy->y = object->vector58.y;
                    copy->z = object->vector58.z;
                    created++;
                }
            }
        }
        amount %= lbl_801FEBE8[index];
    }
}
