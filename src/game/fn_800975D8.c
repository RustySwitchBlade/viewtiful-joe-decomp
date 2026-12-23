#include "game.h"
#include "game_entity.h"

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity *entity, int sound, int b);

void fn_800975D8(GameEntity *e, GameVec3 *pos, f32 rot, f32 speed, f32 speed2) {
    GameEntity *object = fn_8009F3C4(-1, 0x16B707, 0x7E, 0, 0xFF, 0x202, 0xFF, *(u8 *)((u8 *)e + 0x794),
                                     rot, pos->x, pos->y, pos->z);
    if (object != 0) {
        fn_800FE8D8(object, 1, 1, 1, 0);
        object->referenceY = -32000.0f;
        object->value7EC = speed;
        object->speed7F0 = speed2;
        object->flags7E8 = 0x80000100;
        *(GameEntity **)((u8 *)object + 0x1060) = e;
        *(GameEntity **)((u8 *)object + 0x7A4) = e;
        if (object->transform.rotation.y <= 1.5707964f) {
            object->flags7E8 = 0x82000100;
        } else {
            object->flags7E8 = 0x81000100;
        }
    }
    fn_80129E1C(e, 8, 0);
}
