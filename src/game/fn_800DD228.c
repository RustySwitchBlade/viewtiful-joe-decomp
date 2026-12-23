#include "game.h"

typedef struct Body {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x184 - 0x90];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 position19C;
    GameVec3 rotation1A8;
    u8 pad1B4[0x1F0 - 0x1B4];
    GameVec3 position1F0;
    u8 pad1FC[0x794 - 0x1FC];
    s8 group794;
} Body;

void PSMTXRotRad(f32 (*matrix)[4], char axis, f32 angle);
void PSMTXMultVec(f32 (*matrix)[4], GameVec3 *in, GameVec3 *out);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 sqrtf(f32 value);
f32 fn_801B56C8(f32 y, f32 x);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *);
void fn_801A5A78(Body *entity);

/*
 * When flag 0x40000 is set and from and to differ in x or z, turns the vector from to to from by the negated y angle
 * of the direction fn_800067D0 returns, moves the position at 0x184 along z by the result's z plus 0.1 in the same
 * direction, and passes it back to fn_800067D0. Then calls fn_801A5A78 and copies the position and rotation to 0x19C
 * and 0x1A8.
 */
void fn_800DD228(Body *entity, GameVec3 *from, GameVec3 *to)
{
    GameVec3 delta;
    GameVec3 direction;
    f32 m[3][4];
    GameVec3 turned;
    f32 angle;

    if ((entity->flags8C & 0x40000) && sqrtf(fn_800E90EC(from, to)) >= 1.1920929e-7f) {
        fn_800067D0(entity->group794, 0x80000, &entity->position184, NULL, NULL, NULL, NULL, &direction);
        PSVECSubtract(from, to, &delta);
        direction.y = 0.0f;
        delta.y = 0.0f;
        angle = fn_801B56C8(direction.x, direction.z);
        while (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
        while (angle <= -3.1415927f) {
            angle += 6.2831855f;
        }
        PSMTXRotRad(m, 'y', -angle);
        PSMTXMultVec(m, &delta, &turned);
        if (turned.z >= 0.0f) {
            entity->position184.z += turned.z + 0.1f;
        } else {
            entity->position184.z += turned.z - 0.1f;
        }
        entity->position1F0 = entity->position184;
        fn_800067D0(entity->group794, 0x80000, &entity->position184, &entity->rotation190, NULL, &entity->position,
                    &entity->rotation, NULL);
    }
    fn_801A5A78(entity);
    entity->position19C = entity->position;
    entity->rotation1A8 = entity->rotation;
}
