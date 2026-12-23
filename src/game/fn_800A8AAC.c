#include "game.h"
#include "game_entity.h"

typedef f32 Mtx34[3][4];

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern GameVec3 lbl_802C62E0;

f32 fn_80032CF8(GameEntity *entity);
int fn_80129E1C(GameEntity *entity, int sound, int b);
int fn_800A9F7C(GameEntity *entity);
void *fn_800AA1F0(GameEntity *entity, int a, int b, int c, u32 d, int e);
void fn_800AA2FC(GameEntity *entity, s32 a, s32 b);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
void fn_80032FC0(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
f32 PSVECMag(GameVec3 *v);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXMultVec(Mtx34 m, GameVec3 *src, GameVec3 *dst);

/* State handler, switched on 0x93: except in states 6 and 7, moves the entity along the direction to value7AC
   turned about x by an angle that depends on the state. With state 8 in 0x91, value7AC is the owner's position and the
   entity first takes its place at the offset target7B8 from it. */
void fn_800A8AAC(GameEntity *entity)
{
    GameVec3 step;
    Mtx34 rotation;
    f32 delay = 0.0f;
    f32 dt = lbl_803381B0->value52484;
    f32 angle;

    if (entity->state91 == 8) {
        *(GameVec3 *)&entity->value7AC = entity->owner1068->transform.position;
        PSVECAdd(&entity->owner1068->transform.position, &entity->target7B8, &entity->transform.position);
    }
    if (entity->state93 <= 5) {
        f32 distance = fn_80032CF8(entity->owner1068);
        f32 limit = lbl_803381B0->period * 0.5f * 0.5f;

        if (ABS(distance) > limit) {
            entity->state93 = 6;
        }
    }
    switch (entity->state93) {
    case 0:
    case 2:
    case 4:
    default:
        angle = -1.5707964f;
        if (entity->valueA8 > 60.0f) {
            entity->valueA8 = 0.0f;
            entity->state93++;
        }
        break;
    case 1:
        angle = -1.3962634f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) < 100.0f) {
            entity->valueA8 = 0.0f;
            entity->state93++;
        }
        break;
    case 5:
        angle = -1.3962634f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) < 350.0f) {
            entity->valueA8 = 10.0f;
            entity->state93++;
        }
        break;
    case 3:
        angle = -1.7453293f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) > 600.0f) {
            entity->valueA8 = 0.0f;
            entity->state93++;
        }
        break;
    case 6:
        delay = 300.0f;
        fn_800AA2FC(entity, 1, 1);
        angle = -1.5707964f;
        if (entity->valueA8 > delay) {
            if (entity->transform.position.y > 50.0f) {
                entity->valueA8 = 0.0f;
                entity->state93++;
            } else {
                fn_800FE8C0(entity, 5, 0);
                return;
            }
        }
        break;
    case 7:
        *(u32 *)&entity->owner1068->valueA1C |= 4;
        fn_800AA2FC(entity, 0, 1);
        fn_800AA1F0(entity, 3, fn_800A9F7C(entity), 0, entity->value84, 0);
        fn_80032FC0(&lbl_802C62E0, &entity->transform.position, &step);
        fn_800EA3D0(&step, &step);
        PSVECScale(&step, (GameVec3 *)&entity->value7AC, 20.0f);
        entity->valueA4 = 0.0f;
        fn_80129E1C(entity, 0x2E, 1);
        entity->state93 = 0;
        entity->state92++;
        return;
    }

    fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
    PSMTXRotRad(rotation, 'x', angle);
    PSMTXMultVec(rotation, &step, &step);
    fn_800EA3D0(&step, &step);
    PSVECScale(&step, &step, dt * 9.0f);
    if (delay <= 0.0f) {
        PSVECAdd(&entity->transform.position, &step, &entity->transform.position);
    }
}
