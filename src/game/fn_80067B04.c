#include "game.h"

extern f32 lbl_80338110;

void fn_80067D0C(GameEntity *entity);
void fn_80067DD0(GameEntity *entity);
void fn_80067FD8(GameEntity *entity, s32 state);
void fn_80068610(GameEntity *entity, f32 speed, f32 step);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, u8);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
s32 fn_80192B94(void);
u32 fn_8019D630(void);

/*
 * Moves offset268.z toward 0 and steps state92: 1 spawns an entity 200 above this one every 10 units of valueA4, 3
 * times or (state94 0x18) 5 times; 2 waits until valueA4 reaches 20 and calls fn_80067FD8.
 */
void fn_80067B04(GameEntity *entity)
{
    GameVec3 position;
    GameEntity *spawned;
    s32 kind;
    s32 flag;
    s32 count;

    fn_80067D0C(entity);
    fn_80067DD0(entity);
    fn_80068610(entity, 0.0f, 0.5f);
    switch (entity->state92) {
    case 0:
        entity->index9C = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 1:
        if (entity->state94 == 0x18) {
            kind = fn_80192B94();
            count = 5;
            if ((s8)lbl_803381B0->resetArea[0x11] >= 2) {
                flag = 1;
            } else {
                flag = 0;
            }
        } else {
            kind = 15;
            flag = 0;
            count = 3;
        }
        entity->valueA4 -= lbl_80338110;
        if (entity->valueA4 <= 0.0f) {
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 200.0f;
            position.z = entity->transform.position.z;
            spawned = fn_8009F3C4(-1, 0x6B707, kind, flag, 0xFF, (fn_8019D630() & 1) ? GAME_PI : 0.0f, position.x,
                                  position.y, position.z, 0x100501, 0xFF, 0);
            if (spawned != NULL) {
                fn_800FE8D8(spawned, 1, 0x14, 4, 0);
            }
            entity->index9C++;
            entity->valueA4 = 10.0f;
        }
        if (entity->index9C >= count) {
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 20.0f) {
            fn_80067FD8(entity, 0);
        }
        break;
    }
}
