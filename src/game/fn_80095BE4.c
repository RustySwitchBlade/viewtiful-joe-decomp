#include "game.h"
#include "game_entity.h"

typedef struct SpawnOffset {
    f32 y, z;
} SpawnOffset;

GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800A1198(GameEntity *);
void fn_800F947C(s32, GameVec3 *, u8);
void fn_800FE8C0(GameEntity *, s32, s32);
u32 fn_8019D630(void);
f32 fn_8019D704(void);

/* Defined in fn_80095A80.c, whose pool runs up to it. */
extern const f32 lbl_801FE3F4[];

/* Adds value52484 * lbl_801FE3F4 (3 degrees) to rotation.y and wraps the angle to +-pi. */
void fn_80095BE4(GameEntity *e)
{
    f32 step = lbl_803381B0->value52484;

    e->value796 = 0;
    e->state830 = 0;
    e->flags7A8 &= ~0x10;
    if (e->countA0 == 0) {
        if (e->value9E > 1) {
            e->countA0 = 1;
            e->flags8C &= ~0x2000;
        }
        e->value9E++;
    }
    e->transform.rotation.y += step * lbl_801FE3F4[0];
    while (e->transform.rotation.y >= GAME_PI) e->transform.rotation.y -= GAME_TAU;
    while (e->transform.rotation.y <= -GAME_PI) e->transform.rotation.y += GAME_TAU;
}

void fn_80095CC4(GameEntity *e)
{
    e->flags8C |= 0x1000;
    fn_800FE8C0(e, 1, 0);
}

/* The first four entries are read by fn_80095CFC. */
const SpawnOffset lbl_801FE404[8] = {
    { 95.0f, 0.0f }, { 55.0f, -30.0f }, { 35.0f, 30.0f }, { 15.0f, 0.0f },
    { 70.0f, -30.0f }, { 70.0f, 30.0f }, { 40.0f, 0.0f }, { 10.0f, 0.0f },
};

/* Creates objects 0xE6-0xE9 at the entity, offset by lbl_801FE404. Their vector58 depends on where lbl_802C6280 is:
 * within 26 of the entity in z and level or above (0) or below (1), or further off with a z that is higher (2) or
 * lower (3). */
void fn_80095CFC(GameEntity *e)
{
    GameEntity *target = &lbl_802C6280;
    GameWorldObject *object;
    u32 i;
    u32 side;

    fn_800F947C(1, &e->transform.position, e->value831);
    side = 1;
    if (e->transform.position.z - 26.0f <= target->transform.position.z
        && target->transform.position.z <= e->transform.position.z + 26.0f) {
        if (target->transform.position.y >= e->transform.position.y) side = 0;
    } else {
        side = 3;
        if (target->transform.position.z >= e->transform.position.z) side = 2;
    }
    for (i = 0; i < 4; i++) {
        object = fn_800C513C(i + 0xE6, 2, &e->transform.position);
        if (object) {
            object->flags248 |= 0x40000;
            object->group24C = e->group794;
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            switch (side) {
            case 0:
                object->vector58.y = -10.0f - (f32)(i * (fn_8019D630() & 3));
                object->vector58.z = fn_8019D704() * (f32)i;
                break;
            case 1:
                object->vector58.y = (f32)(i * (fn_8019D630() & 3)) + 15.0f;
                object->vector58.z = fn_8019D704() * (f32)i;
                break;
            case 2:
                object->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                object->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                break;
            case 3:
                object->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                object->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
            object->vector58.z *= 1.5f;
            object->position.y += lbl_801FE404[i].y;
            object->position.z += lbl_801FE404[i].z;
            object->position90.z = e->scale80 * 2.2f;
            object->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
        }
    }
    e->flags7A8 |= 0x80000000;
    fn_800A1198(e);
}
