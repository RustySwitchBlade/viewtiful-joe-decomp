#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u32 fn_8019D630(void);
f32 fn_8019D704(void);
void fn_8019C5C0(GameEntity *entity);
void fn_8019C7CC(GameEntity *entity);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800F947C(s32 a, GameVec3 *position, s32 b);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
GameEntity *fn_8009F3C4(s32 a, s32 type, s32 b, s32 c, s32 d, s32 e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, f32 scale, s32 e, f32 x, f32 y, f32 z, s32 f, u8 group);
void fn_800F89C4(f32 (*m)[4], GameVec3 *rotation);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
void PSMTXMultVec(f32 (*m)[4], GameVec3 *src, GameVec3 *dst);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

/* Position offsets (y, z) of the objects fn_800ABF9C makes; only the first six rows are used here. */
static const f32 lbl_801FF3E0[12][2] = {
    {95.0f, 0.0f}, {55.0f, -30.0f}, {35.0f, 30.0f}, {15.0f, 0.0f}, {75.0f, 15.0f}, {5.0f, -15.0f},
    {70.0f, -30.0f}, {70.0f, 30.0f}, {40.0f, 0.0f}, {10.0f, 0.0f}, {20.0f, -15.0f}, {20.0f, 15.0f},
};

/* When valueFAC is not positive, makes a sound and the objects 0x2DE..0x2E3 around the entity, with
   vector58 set in one of six ways picked by fn_8019D630. Then clears the link's own link106C and
   ends with fn_8019C7CC for owner1060 and fn_8019C5C0 for the entity. */
void fn_800ABF9C(GameEntity *e)
{
    u32 pattern = (u8)(fn_8019D630() % 6);
    GameWorldObject *object;
    u32 i;

    if (e->valueFAC <= 0) {
        fn_80129E1C(e, 3, 0);
        fn_800F947C(0, &e->transform.position, 0);
        for (i = 0; i < 6; i++) {
            object = fn_800C513C(i + 0x2DE, 2, &e->transform.position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = e->group794;
                object->valueC4 = 0.97f;
                object->value70 = -1.3f;
                object->position90.z = 1.5f;
                switch (pattern) {
                case 0:
                    object->vector58.y = -10.0f - i * (fn_8019D630() & 3);
                    object->vector58.z = fn_8019D704() * i;
                    break;
                case 1:
                    object->vector58.y = i * (fn_8019D630() & 3) + 15.0f;
                    object->vector58.z = fn_8019D704() * i;
                    break;
                case 2:
                    object->vector58.y = i * (fn_8019D630() & 7) + 8.0f;
                    object->vector58.z = -3.0f - i * (fn_8019D630() & 3);
                    break;
                case 3:
                    object->vector58.y = i * (fn_8019D630() & 7) + 8.0f;
                    object->vector58.z = i * (fn_8019D630() & 3) + 3.0f;
                    break;
                case 4:
                    object->vector58.y = 10.0f - i * (fn_8019D630() & 3);
                    object->vector58.z = fn_8019D704() * i + 5.0f;
                    break;
                case 5:
                    object->vector58.y = i * (fn_8019D630() & 3) + -15.0f;
                    object->vector58.z = fn_8019D704() * i + -5.0f;
                    break;
                }
                object->vector58.z *= 1.5f;
                object->value88 = (i + 2) * 360.0f / 4096.0f;
                object->position.y += lbl_801FF3E0[i][0];
                object->position.z += lbl_801FF3E0[i][1];
            }
        }
    }
    e->link106C->link106C = NULL;
    fn_8019C7CC(e->owner1060);
    fn_8019C5C0(e);
}

void fn_800AC398(void)
{
}

/* Spawns a type 0x6B707 entity 35 units above the entity and passes it to fn_800FE8C0. */
void fn_800AC39C(GameEntity *entity)
{
    GameEntity *spawned = fn_8009F3C4(-1, 0x6B707, 0x55, 0, 0xFF, 2, entity->transform.rotation.y,
                                      entity->transform.position.x, entity->transform.position.y + 35.0f,
                                      entity->transform.position.z, entity->value831, entity->group794);

    if (spawned != NULL) {
        spawned->transform.rotation.x = -1.5707964f;
        spawned->value78 = 0.3f;
        spawned->value7C = 0.3f;
        spawned->scale80 = 0.3f;
        spawned->referenceY = entity->referenceY;
        spawned->speed7F0 = 3.0f;
        fn_800FE8C0(spawned, 1, 1);
    }
}

/* Spawns an entity through fn_800F47C8 at an offset of 30 units, turned with the entity, that changes
   sides on every call (counted in 0x9B4), and makes a sound. */
void fn_800AC454(GameEntity *entity)
{
    f32 mtx[3][4];
    GameVec3 offset;
    GameVec3 rotation;
    GameEntity *shot;

    if (AT(u16, entity, 0x9B4) & 1) {
        offset.x = 30.0f;
    } else {
        offset.x = -30.0f;
    }
    if (entity->transform.rotation.y > 1.5707964f) {
        offset.z = 0.0f;
    } else {
        offset.z = -0.0f;
    }
    AT(u16, entity, 0x9B4)++;
    offset.y = 0.0f;
    rotation = entity->transform.rotation;
    fn_800F89C4(mtx, &rotation);
    PSMTXMultVec(mtx, &offset, &offset);
    PSVECAdd(&entity->transform.position, &offset, &offset);
    shot = fn_800F47C8(-1, 0x40007, 0x7F, 2, 0.0f, 0xFF, offset.x, offset.y, offset.z, 0, AT(u8, entity, 0x794));
    if (shot != NULL) {
        shot->transform.rotation.y = entity->transform.rotation.y < 1.5707964f ? 0.0f : 3.1415927f;
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_80129E1C(entity, 1, 0);
        } else {
            fn_80129E1C(entity, 0, 0);
        }
    }
}
