#include "game.h"
#include "game_entity.h"

/* The data at 0x114 of a type-0x13A or 0x13B object. */
typedef struct Data13A {
    GameVec3 vector0;
    f32 angleC;
    u8 pad10[0x14 - 0x10];
    s16 value14;
    s16 value16;
    u8 value18;
    u8 kind19; /* copied from the owner's 0x90..0x93 bytes */
    u8 state1A;
    u8 state1B;
    u8 state1C;
} Data13A;

GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800EA618(void *, GameEntity *, int);
s32 fn_800C3358(void *, s32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);

/* Fills the empty ones of the entity's four object pointers at 0xFD0 with new objects of type 0x13A. Every fifth call
   doubles timer7DC and, if d is set, uses type 0x13B. */
void fn_800A1924(GameEntity *entity, const GameVec3 *offset, const GameVec3 *b, int c, int d)
{
    GameVec3 position;
    GameWorldObject **objects;
    GameWorldObject *object;
    Data13A *data;
    s32 fifth;
    u32 i;

    if (offset != NULL) {
        position.x = offset->x;
        position.y = offset->y + 100.0f;
        position.z = offset->z;
    } else {
        position.x = 0.0f;
        position.y = 100.0f;
        position.z = 0.0f;
    }
    lbl_803381B0->pad5245B[0]++;
    if (lbl_803381B0->pad5245B[0] > 4) {
        lbl_803381B0->pad5245B[0] = 0;
        entity->timer7DC *= 2.0f;
        fifth = 1;
    } else {
        fifth = 0;
    }
    objects = (GameWorldObject **)((u8 *)entity + 0xFD0);
    for (i = 0; i <= 3; i++) {
        object = objects[i];
        if (object == NULL) {
            if (d != 0) {
                if (fifth) {
                    object = fn_800C513C(0x13B, 0x1A, &position);
                } else {
                    object = fn_800C513C(0x13A, 0x1A, &position);
                }
            } else {
                object = fn_800C513C(0x13A, 0x1A, &position);
            }
            if (object != NULL) {
                data = (Data13A *)&object->vector114;
                if (i & 1) {
                    object->position90.z = 0.3f;
                }
                if (!fifth) {
                    object->flagsD0 |= 0x4000;
                    object->value88 = 0.17578125f;
                }
                fn_800EA618(&object->unk258, entity, -1);
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                data->vector0.x = position.x;
                data->vector0.y = position.y;
                data->vector0.z = position.z;
                data->angleC = i * (GAME_PI / 2) - GAME_PI / 2;
                data->value14 = b->x;
                data->value16 = b->z;
                data->value18 = c;
                data->kind19 = entity->kind90;
                data->state1A = entity->state91;
                data->state1B = entity->state92;
                data->state1C = entity->state93;
            }
            objects[i] = object;
        }
    }
}

/* Sets valueA4 to 3 in those of the four objects that fn_800C3358 finds to be type 0x13A or 0x13B, and clears all four
   pointers. */
void fn_800A1B68(GameEntity *entity)
{
    GameWorldObject **objects = (GameWorldObject **)((u8 *)entity + 0xFD0);
    GameWorldObject *object;
    u32 i;

    for (i = 0; i <= 3; i++, objects++) {
        object = *objects;
        if (object != NULL) {
            if (fn_800C3358(object, 0x13A)) {
                object->valueA4 = 3;
            }
            if (fn_800C3358(object, 0x13B)) {
                object->valueA4 = 3;
            }
        }
        *objects = NULL;
    }
    object = NULL; /* a matching aid: without it the compiler moves the i++ to the top of the loop */
}

/* Returns how many listed entities have this state94. */
int fn_800A1BEC(int type)
{
    GameEntity *entity;
    int count = 0;

    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if (entity->state94 == type) {
            count++;
        }
    }
    return count;
}

/* Returns how many listed entities other than self have this state94 and all of flags8C & 7 set. */
int fn_800A1C24(GameEntity *self, int type)
{
    GameEntity *entity;
    int count = 0;

    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if (entity != self && entity->state94 == type && (entity->flags8C & 7) == 7) {
            count++;
        }
    }
    return count;
}

/* fn_800A1C24 with a mask of the caller's for flags8C. */
int fn_800A1C74(GameEntity *self, int type, u32 mask)
{
    GameEntity *entity;
    int count = 0;

    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if (entity != self && entity->state94 == type && (entity->flags8C & mask) == mask) {
            count++;
        }
    }
    return count;
}

/* Returns the first listed entity other than self with this state94 and all of flags8C & 7 set. */
GameEntity *fn_800A1CC4(GameEntity *self, int type)
{
    GameEntity *entity;

    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if (entity != self && entity->state94 == type && (entity->flags8C & 7) == 7) {
            return entity;
        }
    }
    return NULL;
}

/* Returns the listed entity other than self with the smallest fn_800E90A4 result, at most 9000000, among those that have
   all of flags8C & 7 set and 0x100000 clear. */
GameEntity *fn_800A1D10(GameEntity *self)
{
    GameEntity *entity;
    GameEntity *nearest = NULL;
    f32 smallest = 9000000.0f;
    f32 distance;

    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if (entity != self && (entity->flags8C & 0x100007) == 7) {
            distance = fn_800E90A4(&self->transform.position, &entity->transform.position);
            if (distance <= smallest) {
                smallest = distance;
                nearest = entity;
            }
        }
    }
    return nearest;
}
