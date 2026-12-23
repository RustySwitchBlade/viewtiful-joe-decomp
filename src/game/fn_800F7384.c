#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_8019D984(void);
void fn_800E9730(void *, GameVec3 *, s32, s32);
void fn_801A7E7C(GameEntity *entity, s32, s32, s32, s32, s32);

void fn_800F7384(GameEntity *entity)
{
    GameVec3 delta;
    Game *game;
    u32 stage = AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000;

    if (stage == 0x01000000 && !(AT(u32, lbl_803381B0, 0xAB0) & 0x800000)) {
        return;
    }
    if (stage == 0x04000000 && !(AT(u32, lbl_803381B0, 0xAB0) & 0x800000)) {
        return;
    }
    switch (fn_8019D984()) {
    case 0:
        entity->transform.position.y += -0.2f;
        break;
    case 1:
        entity->transform.position.y += 4.0f;
        break;
    case 2:
        entity->transform.position.y += -0.5f;
        break;
    }
    if (entity->transform.position.y > -5450.0f) {
        entity->transform.position.y = -5450.0f;
    }
    if (entity->transform.position.y < -6330.0f) {
        entity->transform.position.y = -6330.0f;
    }
    game = lbl_803381B0;
    AT(f32, game, 0x52424) = entity->transform.position.y;
    if ((AT(u32, game, 0xC8C) & 0xFFFF0000) == 0x04000000) {
        delta.y = entity->transform.position.y - AT(f32, entity, 0x260);
        delta.x = 0.0f;
        delta.z = 0.0f;
        fn_800E9730(AT(void *, entity, 0x304), &delta, 1, 0);
    }
    fn_801A7E7C(entity, 0x10, 2, 4, 0x18, 0x10);
}
