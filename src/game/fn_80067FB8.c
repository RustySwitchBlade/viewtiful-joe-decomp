#include "game.h"

extern f32 lbl_80338110;

void fn_800FE8C0(GameEntity *, s32, s32);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity *, int, int);
void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);

/* Clears two flags and restarts the countdown timerA04. */
void fn_80067FB8(GameEntity *entity)
{
    entity->flagsA14 &= ~0x04000000;
    entity->flagsA14 &= ~0x01000000;
    entity->timerA04 = 60.0f;
}

void fn_80067FD8(GameEntity *entity, s32 state)
{
    fn_80067FB8(entity);
    if (state != -1) {
        fn_800FE8C0(entity, 1, state);
    }
}

/*
 * Returns while mode9B4's timer (modes 1 and 2) or frame interval (mode 3) is running. Otherwise creates two sets of
 * world objects, two of type 0x244 and one of type 0x29C each, the second set with x negated, and plays a sound.
 * With noShot 0 and mode9B4 above 2 it also spawns an entity at an offset turned by the entity's rotation.
 */
void fn_80068020(GameEntity *entity, s32 noShot)
{
    GameVec3 offset;
    GameMatrix matrix;
    GameVec3 position;
    GameWorldObject *object;
    GameEntity *shot;
    s32 flags = 0;
    f32 scale = 1.0f;
    f32 depth244;
    f32 depth29C;
    f32 interval;
    f32 angle;
    s16 i;
    s16 j;

    switch (entity->mode9B4) {
    case 0:
        entity->mode9B4++;
        entity->timerA00 = 0.0f;
        break;
    case 1:
        entity->timerA00 += lbl_80338110;
        if (entity->timerA00 < 20.0f) {
            return;
        }
        entity->mode9B4++;
        entity->timerA00 = 0.0f;
        break;
    case 2:
        entity->timerA00 += lbl_80338110;
        if (entity->timerA00 < 40.0f) {
            return;
        }
        scale = 2.0f;
        entity->mode9B4++;
        break;
    case 3:
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            interval = 15.0f;
        } else {
            interval = 5.0f;
        }
        if (lbl_803381B0->frameCount % (u32)(interval / lbl_803381B0->value52478) != 0) {
            return;
        }
        scale = 2.0f;
        break;
    }

    if (entity->state94 == 0x18) {
        position.x = 20.0f;
        position.y = 50.0f;
        position.z = 140.0f;
        depth244 = 60.0f;
        depth29C = 40.0f;
    } else {
        position.x = 31.0f;
        position.y = 69.0f;
        position.z = 65.0f;
        depth244 = 60.0f;
        depth29C = 40.0f;
    }

    for (i = 0; i <= 1; i++) {
        for (j = 0; j <= 1; j++) {
            object = fn_800C503C(0x244, 0, entity->value84, 0);
            if (object != NULL) {
                fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, scale, 0.0f, 0.0f);
                object->position90.x = (f32)((u8)(fn_8019D630() % 50) + 50) / 100.0f * 2.0f;
                object->position90.y = (f32)((u8)(fn_8019D630() % 50) + 50) / 100.0f * 2.0f;
                if (i == 0) {
                    object->position.x = position.x;
                } else {
                    object->position.x = -position.x;
                }
                object->position.y = position.y;
                object->position.z = position.z + depth244 * scale;
                object->flagsD0 |= 0x80;
                object->flagsD0 |= 0x100000;
                object->vector74.y = 1.5707964f;
                if (j == 0) {
                    object->vector74.x = 1.5707964f;
                }
            }
        }
        object = fn_800C503C(0x29C, 0, entity->value84, 0);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, scale, 0.0f, 0.0f);
            object->position90.x = (f32)((u8)(fn_8019D630() % 50) + 50) / 100.0f;
            object->position90.y = (f32)((u8)(fn_8019D630() % 50) + 50) / 100.0f;
            if (i == 0) {
                object->position.x = position.x;
            } else {
                object->position.x = -position.x;
            }
            object->position.y = position.y;
            object->position.z = position.z + depth29C * scale;
            object->flagsD0 |= 0x80;
            object->flagsD0 |= 0x100000;
        }
    }

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        fn_80129E1C(entity, 4, 0);
    } else {
        fn_80129E1C(entity, 3, 0);
    }

    if (noShot == 0 && entity->mode9B4 > 2) {
        fn_800F89C4(matrix, entity->transform.rotation);
        offset.x = 0.0f;
        offset.y = 50.0f;
        offset.z = 180.0f;
        PSMTXMultVec(matrix, &offset, &offset);
        offset.x += entity->transform.position.y; /* the original adds y here too, not x */
        offset.y += entity->transform.position.y;
        offset.z += entity->transform.position.z;
        if (entity->flags8C & 0x40) {
            flags |= 0x40;
        }
        shot = fn_8009F4E8(-1, flags + 0x162017, 0x2D, 1, 0xFF, 0x202, 0.0f, offset.x, offset.y, offset.z, 0xFF, 0);
        if (shot != NULL) {
            if (entity->transform.rotation.y <= 1.5707964f) {
                angle = entity->transform.rotation.x;
            } else {
                angle = 3.1415927f - entity->transform.rotation.x;
            }
            shot->transform.rotation.x = angle;
            shot->owner7A4 = entity;
            shot->transform.rotation.y = 0.0f;
            shot->transform.rotation.z = 0.0f;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            entity->mode9BA++;
        } else {
            entity->mode9BA = 0;
        }
    } else {
        entity->mode9BA = 0;
    }
}
