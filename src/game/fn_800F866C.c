#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *memset();
s32 fn_80192A6C(void);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z, f32 w, s32 f, u8 group);
void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_800F866C(GameEntity *entity)
{
    GameVec3 zero;
    GameEntity *player = &lbl_802C6280;
    GameVec3 *origin = &zero;
    GameEntity *child;

    memset(origin, 0, sizeof(GameVec3));
    if (fn_80192A6C() == 0) {
        AT(u32, player, 0x17C) &= ~0x70000000;
    }
    fn_800EA618((u8 *)entity + 0x250, player, 4);
    entity->flags8C = (entity->flags8C | 0x700) & ~0x40000;
    AT(GameVec3, entity, 0x19C) = *origin;
    AT(GameVec3, entity, 0x184) = AT(GameVec3, entity, 0x19C);
    entity->transform.position = AT(GameVec3, entity, 0x184);
    child = fn_800F47C8(-1, 7, 0xDD, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    if (child != NULL) {
        child->flags8C = (child->flags8C & 0xFFFBF8FF) | 0x10;
        fn_800EA618((u8 *)child + 0x250, entity, 3);
        if (fn_80192A6C() != 0) {
            child->flags8C &= ~4;
        }
    }
    if (fn_80192A6C() != 0) {
        entity->flags8C &= ~4;
    }
    fn_800FE8C0(entity, 1, 0);
}
