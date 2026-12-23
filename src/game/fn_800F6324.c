#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_803381F8;
s32 fn_80005378(s32, s32, f32);
void fn_80129D10(s32, s32);
s32 fn_8019D630(void);
void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_800F6324(GameEntity *entity)
{
    s8 swing;

    switch (entity->state92) {
    case 0:
        AT(s16, entity, 0xA2) = 1;
        fn_80005378(2, 10, 10.0f);
        fn_80129D10(1, 6);
        entity->state92++;
        break;
    case 1:
        entity->transform.position.y += lbl_803381F8 * 5.0f;
        if (entity->transform.position.y >= AT(f32, entity, 0xB0) + 300.0f) {
            entity->transform.position.y = AT(f32, entity, 0xB0) + 300.0f;
            fn_80129D10(1, 7);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        swing = (s8)fn_8019D630() % 2;
        entity->transform.rotation.x = (f32)swing * 3.1415927f / 180.0f;
        entity->valueA4 += lbl_803381F8;
        if (entity->valueA4 > 10.0f) {
            entity->transform.rotation.x = 0.0f;
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
