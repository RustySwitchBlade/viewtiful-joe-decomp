#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity *entity, int sound, int b);
int fn_800E36CC(void *object);
f32 fn_80032E28(GameEntity *entity);
f32 fn_80032CF8(GameEntity *entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800332C4(const GameVec3 *base, const GameVec3 *direction, GameVec3 *out, f32 scale);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(GameEntity *entity, int a, int b);
f32 cosf(f32);
f32 sinf(f32);

/* State handler: 0 sets flags and the offset268 step, 1 turns towards angle2EC and moves by
   that step until valueF4 reaches 30, 2 makes one object 130 units above and gives it a
   target by its state95, 3 waits for flag 0x10000 and picks the next state.

   i is never anything but 0. Cases 4 and 5 of state 2 add it as a float: the constant of
   that conversion comes before case 4's 400.0f in the original's pool, and the sum keeps
   the + 0.0f it folds to. If the original scaled i there, the factor left no trace. */
void fn_800B04F4(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameEntity *spawn;
    s32 i;
    s16 n;
    f32 z;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x8000000A, 0, 0, 3);
        if (entity->state91 == 6) {
            fn_80129E1C(entity, 0x23, 0);
        } else {
            fn_80129E1C(entity, 0x18, 0);
        }
        fn_80129E1C(entity, 0x3D, 0);
        if (entity->flags7A8 & 0x20) {
            entity->offset268.x = 0.0f;
            entity->offset268.y = 0.0f;
            entity->offset268.z = 0.0f;
        } else {
            entity->state7E7 = 1;
            entity->flags7A8 |= 0x20;
            entity->offset268.x = 0.0f;
            entity->offset268.y = 8.0f;
            entity->offset268.z = 0.0f;
        }
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800332C4(&entity->transform.position, &entity->offset268, &entity->transform.position, step);
        if (entity->valueF4 >= 30.0f) {
            entity->state92++;
        }
        break;
    case 2:
        i = 0;
        fn_800E36CC(entity);
        spawn = fn_8009F3C4(-1, 0x16B017, 0xA0, 6, 0xFF, 0.0f, 0.0f,
                            entity->transform.position.y + 130.0f, entity->transform.position.z,
                            0x202, entity->value831, entity->group794);
        if (spawn != 0) {
            spawn->alpha277 = 0;
            switch (spawn->state95) {
            case 4:
                spawn->target7B8.x = 0.0f;
                spawn->target7B8.y = player->referenceY + 55.0f + i;
                z = fn_80032CF8(entity);
                if (z > 0.0f) {
                    spawn->target7B8.z = entity->transform.position.z + z + 400.0f;
                } else {
                    spawn->target7B8.z = entity->transform.position.z + z - 400.0f;
                }
                break;
            case 5:
                spawn->target7B8.x = 0.0f;
                spawn->target7B8.y = player->referenceY + 390.0f;
                spawn->target7B8.z = entity->transform.position.z + fn_80032CF8(entity) - 340.0f + i;
                break;
            case 6:
            default: {
                f32 angle;
                spawn->target7B8.x = 0.0f;
                angle = i * 1.2566371f;
                spawn->target7B8.y = player->referenceY + cosf(angle) * 270.0f + 150.0f;
                z = fn_80032CF8(entity);
                spawn->target7B8.z = entity->transform.position.z + z + sinf(angle) * 270.0f;
                spawn->value7C4 = 0.0f;
                spawn->value7C8 = player->transform.position.y;
                spawn->value7CC = entity->transform.position.z + z;
                break;
            }
            }
        }
        entity->state92++;
        break;
    case 3:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            if (entity->state91 == 5) {
                fn_800FE8C0(entity, 1, 6);
            } else if (entity->state91 == 6) {
                fn_800FE8C0(entity, 1, 7);
            } else {
                n = ++entity->count9C2;
                if ((s8)lbl_803381B0->resetArea[0x11] > 1 ? n > 3 : n > 1) {
                    fn_800FE8C0(entity, 1, 1);
                } else {
                    fn_800FE8C0(entity, 1, 5);
                }
            }
        }
        break;
    }
}
