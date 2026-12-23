#include "game.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* GameEntity with the field at 0x304, which game_entity.h does not have, and flagsA14 signed. */
typedef struct Actor {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x184 - 0x92];
    GameVec3 position184;
    u8 pad190[0x2D4 - 0x190];
    f32 referenceY;
    u8 pad2D8[0x304 - 0x2D8];
    s32 id304;
    u8 pad308[0x30C - 0x308];
    s32 id30C;
    u8 pad310[0x7E7 - 0x310];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    u8 pad7F0[0xA14 - 0x7F0];
    s32 flagsA14;
} Actor;

typedef struct Work {
    u8 pad0[0x114];
    u32 flags114;
    u8 pad118[0xA90 - 0x118];
    u32 flagsA90;
} Work;

#define WORK ((Work *)lbl_803381B0)

void *fn_8009F844(s32);
void fn_800FE8C0(void *, s32, s32);
s32 fn_80129D10(s32, u16);

/* Sets the 0xA90 flags by whether lbl_802C6280 (1), at its referenceY, or object 0x80 (2), 50 above its own, has
 * object 0x8F's id304 as its id30C; countA0 remembers that the calls for it were made. */
void fn_800F2104(GameEntity *entity)
{
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *object = fn_8009F844(0x8F);
    s32 rider = 0;
    Actor *other = fn_8009F844(0x80);

    if (other != 0 && other->flagsA14 < 0) {
        if (object != 0 && object->state91 == 2) {
            object->state91 = 0;
        }
        return;
    }
    if (object == 0) {
        return;
    }
    if (player->id30C == object->id304 && player->transform.position.y == player->referenceY) {
        rider = 1;
    }
    if (other != 0 && other->id30C == object->id304 && other->transform.position.y == other->referenceY + 50.0f) {
        rider = 2;
    }
    if (rider != 0) {
        WORK->flagsA90 = (WORK->flagsA90 | 0xC0000000) & ~0x30000000;
        if (entity->countA0 == 0) {
            if (rider == 2) {
                if (ABS(player->position184.z - object->position184.z) > 30.0f && other != 0) {
                    WORK->flagsA90 |= 0x100000;
                    if (other->id30C == object->id304) {
                        other->flagsA14 |= 0x80000000;
                        other->flags8C = (other->flags8C | 0x10000) & ~0x1000;
                        other->flags7E8 = 0;
                        other->state7E7 = 0;
                        other->value7EC = 0.0f;
                        entity->countA0 = 1;
                    }
                }
            } else if (rider == 1) {
                if (!(WORK->flags114 & 0x80000)) {
                    WORK->flagsA90 |= 0x200000;
                }
            }
            fn_800FE8C0(object, 1, 1);
            fn_80129D10(1, 0x1B);
            fn_80129D10(1, 0x1C);
            entity->countA0 = 1;
        }
        WORK->flagsA90 |= 0x400000;
    } else {
        WORK->flagsA90 &= ~0x400000;
        if (entity->countA0 != 0) {
            fn_800FE8C0(object, 1, 3);
            entity->countA0 = 0;
        }
        WORK->flagsA90 = (WORK->flagsA90 & ~0xC0000000) | 0x30000000;
    }
    if (object->state91 == 2) {
        object->state91 = 0;
    }
}
