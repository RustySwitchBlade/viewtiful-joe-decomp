#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern void (*lbl_8021AAB0[])(GameEntity *, s32, f32);
s32 fn_800E36CC(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_8007DFB4(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    f32 dz;
    s32 inside;

    if ((s32)AT(u32, lbl_803381B0, 0xAAC) < 0 &&
        entity->transform.position.y < AT(f32, player, 0x28D0) + 50.0f &&
        entity->transform.position.y > AT(f32, player, 0x28D0) - 50.0f &&
        AT(u8, entity, 0x1043) == AT(u8, player, 0x28E5) && AT(u8, entity, 0x1042) < AT(u8, player, 0x28E4)) {
        fn_800E36CC(entity);
        fn_800FE8C0(entity, 1, 5);
        return;
    }
    if (entity->transform.position.y > AT(f32, entity, 0x2D4) + 20.0f && AT(u8, entity, 0x7E7) == 0) {
        fn_800FE8C0(entity, 1, 8);
        return;
    }
    dz = entity->transform.position.z - player->transform.position.z;
    if (dz < 0.0f) {
        dz = -dz;
    }
    inside = 1;
    if (player->transform.position.y - 101.0f > entity->transform.position.y) {
        inside = 0;
    }
    if (player->transform.position.y + 101.0f < entity->transform.position.y) {
        inside = 0;
    }
    if (AT(u32, lbl_803381B0, 0xAA8) & 0x40000000) {
        AT(f32, entity, 0x7C4) = 0.0f;
    }
    lbl_8021AAB0[entity->state92](entity, inside, dz);
    AT(f32, entity, 0x7C4) -= dt;
}
