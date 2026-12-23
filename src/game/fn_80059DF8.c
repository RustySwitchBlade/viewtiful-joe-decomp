#include "game.h"
#include "game_entity.h"
void fn_800067D0(int, u32, GameVec3 *, GameVec3 *, int, GameVec3 *, int, int);
GameEntity *fn_800C513C(int, int, GameVec3 *);
void fn_80129D10(int, int);
void fn_8019BF80(int);
void fn_800A1198(GameEntity *);

void fn_80059DF8(GameEntity *entity) {
    GameVec3 result;
    GameEntity *object;

    fn_800067D0((s8)*(u8 *)((u8 *)entity + 0x794), entity->flags8C & 0x80000,
                &entity->transform.position, &entity->transform.rotation, 0, &result, 0, 0);
    object = fn_800C513C(0x120, 1, &result);
    if (object != 0) {
        *(f32 *)((u8 *)object + 0x9C) = 0.1f;
    }
    entity->flags8C &= ~0x9000;
    entity->flags7A8 |= 0x80000000;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xAA4) & 0x40000000) {
        fn_80129D10(0, 0x70);
    } else {
        fn_80129D10(0, 0x6F);
    }
    fn_8019BF80(10);
    fn_800A1198(entity);
}
