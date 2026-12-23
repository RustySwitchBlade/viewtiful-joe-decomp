#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800EA618(void *link, GameEntity *entity, s32 mode);
GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, f32 scale, s32 e, f32 x, f32 y, f32 z, s32 f, u8 group);

void fn_800F3BE4(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *part;

    if (entity->state95 != 0) {
        entity->flags8C = 0x307;
        entity->transform.position.x = -16.0f;
        entity->transform.position.y = 0.0f;
        entity->transform.position.z = 0.0f;
        entity->transform.rotation.x = -0.79f;
        entity->transform.rotation.y = 0.31f;
        entity->transform.rotation.z = 0.21f;
        fn_800EA618((u8 *)entity + 0x250, player, 6);
        part = fn_800F47C8(-1, 7, 0x8E, 0, 0.0f, 0xFF, 0.0f, 4.0f, 0.0f, 0x202, 0);
        if (part != NULL) {
            fn_800EA618((u8 *)part + 0x250, entity, 0);
            AT(GameEntity *, entity, 0x808) = part;
        }
        part = fn_800F47C8(-1, 0x307, 0x8F, 0, 0.17453294f, 0xFF, 0.0f, 4.0f, 0.0f, 0x202, 0);
        if (part != NULL) {
            fn_800EA618((u8 *)part + 0x250, entity, 0);
            AT(GameEntity *, entity, 0x80C) = part;
        }
        part = fn_800F47C8(-1, 0x307, 0x8F, 1, -0.7f, 0xFF, 0.0f, 4.0f, 0.0f, 0x202, 0);
        if (part != NULL) {
            fn_800EA618((u8 *)part + 0x250, entity, 0);
            AT(GameEntity *, entity, 0x810) = part;
        }
    }
    entity->kind90 = 1;
}
