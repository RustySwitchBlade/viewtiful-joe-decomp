#include "game.h"

/* The fields of a drawn entity that this function reads. */
typedef struct DrawEntity {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x2CC - 0x88];
    GameVec3 *center2CC;
} DrawEntity;

typedef struct Joint {
    u8 pad0[0xA0];
    GameVec3 position;
} Joint;

f32 fabsf(f32);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSMTXInverse(GameMatrix in, GameMatrix out);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void C_MTXLookAt(GameMatrix m, GameVec3 *eye, GameVec3 *up, GameVec3 *target);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *out);
f32 fn_800E92EC(const GameVec3 *, const GameVec3 *);
Joint *fn_8019D610(u32, s32);

#define EYE (&lbl_803381B0->position19E8)
#define VIEW (*(GameMatrix *)((u8 *)lbl_803381B0 + 0x1A58))

/*
 * Places the two lights of an entity (fn_801A6E94), in view space: light0 at the offset from the entity's centre, light1
 * 10000 units from the centre on the far side from the eye, turned about y by a third of the heading difference between
 * the offset and the view direction.
 */
void fn_800E09D8(DrawEntity *entity, GameVec3 *offset, GameVec3 *light0, GameVec3 *light1)
{
    GameMatrix view;
    GameMatrix turn;
    GameVec3 up = {0.0f, 1.0f, 0.0f};
    GameVec3 viewDirection;
    GameVec3 far;
    GameVec3 angle;
    GameVec3 direction;
    GameVec3 center;

    center = fn_8019D610(entity->value84, 0)->position;
    if (entity->center2CC != NULL) center = *entity->center2CC;
    if (lbl_803381B0->flagsA70 & 1) {
        PSVECAdd(offset, &entity->transform.position, light0);
    } else {
        PSVECAdd(offset, &center, light0);
    }
    C_MTXLookAt(view, &center, &up, EYE);
    view[0][3] = 0.0f;
    view[1][3] = 0.0f;
    view[2][3] = 0.0f;
    PSMTXInverse(view, view);
    PSVECSubtract(&center, EYE, &viewDirection);
    fn_800EA3D0(&viewDirection, &viewDirection);
    fn_800EA3D0(offset, &direction);
    angle.y = fabsf(fn_800E92EC(&direction, &viewDirection));
    if (angle.y > 1.5707964f) angle.y = GAME_PI - angle.y;
    angle.y /= 3.0f;
    if (fn_800E92EC(&direction, &viewDirection) > 0.0f) angle.y = -angle.y;
    PSMTXRotRad(turn, 'y', angle.y);
    far.x = 0.0f;
    far.y = 0.0f;
    far.z = 10000.0f;
    PSMTXMultVec(view, &far, &far);
    PSMTXMultVec(turn, &far, &far);
    PSVECAdd(&far, &center, light1);
    PSMTXMultVec(VIEW, light0, light0);
    PSMTXMultVec(VIEW, light1, light1);
}
