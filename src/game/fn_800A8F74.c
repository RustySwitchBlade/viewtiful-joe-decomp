#include "game.h"
#include "game_entity.h"

typedef f32 Mtx34[3][4];

extern GameVec3 lbl_802C62E0;

u32 fn_8019D630(void);
int fn_80129E1C(GameEntity *entity, int sound, int b);
int fn_800A9F7C(GameEntity *entity);
void *fn_800AA1F0(GameEntity *entity, int a, int b, int c, u32 d, int e);
void fn_800AA2FC(GameEntity *entity, s32 a, s32 b);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
void fn_80032FC0(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *a_b);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
f32 PSVECMag(GameVec3 *v);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXMultVec(Mtx34 m, GameVec3 *src, GameVec3 *dst);

/* State handler, switched on 0x93: keeps the entity's offset from lbl_802C6280 in target7B8 and, up to state 9,
   moves the entity along the direction to lbl_802C62E0 (that object's position) turned about x by an angle
   that depends on the state. */
void fn_800A8F74(GameEntity *entity)
{
    GameVec3 step;
    Mtx34 rotation;
    f32 dt = lbl_803381B0->value52484;
    f32 angle;

    *(GameVec3 *)&entity->value7AC = lbl_802C6280.transform.position;
    PSVECAdd(&lbl_802C6280.transform.position, &entity->target7B8, &entity->transform.position);
    switch (entity->state93) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    default:
        angle = -1.5707964f;
        if (entity->valueA8 > 60.0f) {
            entity->valueA8 = 0.0f;
            entity->state93++;
        }
        break;
    case 0:
        entity->objectFE0->valueB4 += 3.0f;
        if (entity->objectFE0->valueB4 > 255.0f) {
            if (entity->state830 != 0xFF) {
                entity->flags7A8 &= ~0x10;
            }
            entity->objectFE0->valueB4 = 255.0f;
            entity->objectFE0->flags10C = 0;
        }
        angle = -1.0471976f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) < 200.0f) {
            entity->valueA8 = 0.0f;
            entity->state93++;
        }
        break;
    case 2:
        angle = -1.3962634f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) < 200.0f) {
            entity->valueA8 = 0.0f;
            entity->state93++;
        }
        break;
    case 6:
        angle = -1.3962634f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) < 400.0f) {
            entity->valueA8 = 0.0f;
            if (fn_8019D630() & 1) {
                entity->state93 = 9;
            } else {
                entity->state93++;
            }
        }
        break;
    case 4:
    case 8:
        angle = -1.7453293f;
        fn_80032FC0((GameVec3 *)&entity->value7AC, &entity->transform.position, &step);
        if (PSVECMag(&step) > 450.0f) {
            entity->valueA8 = 0.0f;
            if (fn_8019D630() & 1) {
                entity->state93 = 9;
            } else {
                entity->state93++;
            }
        }
        break;
    case 10:
        fn_800AA2FC(entity, 1, 1);
        angle = -1.5707964f;
        if (entity->valueA8 > 210.0f) {
            if (entity->transform.position.y > 50.0f) {
                entity->valueA8 = 0.0f;
                entity->state93++;
            } else {
                fn_800FE8C0(entity, 5, 0);
                return;
            }
        }
        break;
    case 11:
        *(u32 *)&entity->owner1068->valueA1C |= 4;
        fn_800AA2FC(entity, 0, 1);
        fn_800AA1F0(entity, 3, fn_800A9F7C(entity), 0, entity->value84, 0);
        fn_80032FC0(&lbl_802C6280.transform.position, &entity->transform.position, &step);
        fn_800EA3D0(&step, &step);
        PSVECScale(&step, (GameVec3 *)&entity->value7AC, 20.0f);
        entity->valueA4 = 0.0f;
        fn_80129E1C(entity, 0x2E, 1);
        entity->state93 = 0;
        entity->state92++;
        return;
    }

    fn_80032FC0(&lbl_802C62E0, &entity->transform.position, &step);
    PSMTXRotRad(rotation, 'x', angle);
    PSMTXMultVec(rotation, &step, &step);
    fn_800EA3D0(&step, &step);
    PSVECScale(&step, &step, dt * 12.0f);
    if (entity->state93 <= 9) {
        PSVECAdd(&entity->transform.position, &step, &entity->transform.position);
        PSVECSubtract(&entity->transform.position, &lbl_802C62E0, &entity->target7B8);
    }
}
