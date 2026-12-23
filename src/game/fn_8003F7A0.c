#include "game.h"
#include "game_entity.h"

extern u8 lbl_80216B08[];
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800E36CC(void* object);
void fn_8003BCFC(GameEntity* entity);
void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 const GameVec3* b, int c, int d);
void fn_8003B5FC(const GameVec3* position, int count, int a, int b, int c, int d);
void fn_800DD9A0(GameEntity* entity, const void* table);

void fn_8003F7A0(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    GameVec3 v = entity->vector19C;

    entity->timerB0 += lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 3, 0);
        fn_800A42C4(entity, 0x8000000A, 0, 0, 3);
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->flags8C |= 0x800000;
        entity->state92++;
        if (entity->timerB0 >= 120.0f && !(lbl_803381B0->flagsAAC & 0x20000000)) {
            fn_800FE8C0(entity, 1, 2);
        }
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            fn_8003BCFC(entity);
            entity->flags8C &= ~0x800000;
            if (entity->flag7D0 > 5) {
                fn_800FE8C0(entity, 1, 2);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        } else if (entity->timerB0 >= 120.0f) {
            fn_800FE8C0(entity, 1, 2);
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        break;
    }
    if (entity->state1041 == 1) {
        v.x = 0.0f;
        v.y = 80.0f;
        v.z = 0.0f;
        fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                    &entity->transform.rotation, &v, &v, 0, 0);
        fn_8003B5FC(&v, 2, 0x28, 0x3C, 0x28, 0x248);
        fn_800DD9A0(entity, lbl_80216B08);
    }
}
