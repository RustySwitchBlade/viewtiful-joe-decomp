#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_8021E544[];
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, u8);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);

GameEntity *fn_800B5A04(GameEntity *entity, s32 kind)
{
    GameEntity *part = NULL;
    GameVec3 pos;

    switch (kind) {
    case 0:
        pos.x = 0.0f;
        pos.y = 60.0f;
        pos.z = 140.0f;
        part = fn_8009F4E8(-1, 0x16B707, 0xA0, 0, 0xFF, 0.0f, pos.x, pos.y, pos.z, 0x202, AT(u8, entity, 0x831),
                           AT(u8, entity, 0x794));
        break;
    case 1:
        pos.x = 0.0f;
        pos.y = 90.0f;
        pos.z = 160.0f;
        part = fn_8009F4E8(-1, 0x16B707, 0xA0, 0, 0xFF, 0.0f, pos.x, pos.y, pos.z, 0x202, AT(u8, entity, 0x831),
                           AT(u8, entity, 0x794));
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        pos.x = 0.0f;
        pos.y = 80.0f;
        pos.z = 0.0f;
        part = fn_8009F4E8(-1, 0x16B707, 0xA1, 0, 0xFF, 0.0f, pos.x, pos.y, pos.z, 0x202, AT(u8, entity, 0x831),
                           AT(u8, entity, 0x794));
        if (part != NULL) {
            fn_800EA618((u8 *)part + 0x250, entity, 1);
            part->transform.rotation.x = lbl_8021E544[kind - 2];
        }
        break;
    }
    if (part != NULL) {
        fn_800EA618((u8 *)part + 0x250, entity, -1);
        AT(GameEntity *, part, 0x106C) = entity;
        AT(GameEntity *, entity, 0x106C) = part;
    }
    return part;
}
