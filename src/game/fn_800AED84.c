#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(GameEntity *entity);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* State handler on state92, with valueA4 as the elapsed time. 0 adds 100 to countFB4, and at 200 or
 * more calls fn_800FE8C0 with 3 at once; otherwise it sets bits 0x30 of flags7A8 and falls into 1,
 * which turns towards lbl_802C6280 until valueA4 passes 30, then clears the bits and calls
 * fn_800FE8C0 with 0xF. */
void fn_800AED84(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

    entity->valueA4 += step;
    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x8000001D, 0, 0, 2);
        entity->valueA4 = 0.0f;
        entity->countFB4 += 100;
        if (entity->countFB4 >= 200) {
            fn_800FE8C0(entity, 1, 3);
            break;
        }
        entity->flags7A8 |= 0x30;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->value7EC = step * 1.8f;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->valueA4 > 30.0f) {
            entity->flags7A8 &= ~0x30;
            fn_800FE8C0(entity, 1, 0xF);
        }
        break;
    }
}
