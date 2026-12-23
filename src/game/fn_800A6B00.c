#include "game.h"
#include "game_entity.h"

void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_8019D610(u32, s32);

/* Steps on state92. Step 0 waits until position.y is at most referenceY with state7E7 clear, then sets value7EC to 8.4;
   until then it calls fn_800FE970 while value7EC is negative and state2C0 is 0. Steps 1 to 3 wait for position.y to be at
   most referenceY + 50 and scale value7EC down; the last clears it and calls fn_800FE8C0. */
void fn_800A6B00(GameEntity *entity) {
    GameEntity *player = &lbl_802C6280;

    switch (entity->state92) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->state830 = 0;
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            fn_8019D610(entity->value84, 0)->transform.position.y = 0.0f;
            entity->state7E7 = 0;
            entity->value7EC = 8.400001f;
            entity->speed7F0 = 0.0f;
            entity->flags7E8 = 0x80000100;
            entity->flags7A8 &= ~0x10;
            fn_80129E1C(entity, 2, 0);
            entity->state92++;
        } else if (entity->value7EC < 0.0f && entity->state2C0 == 0) {
            fn_800FE970(player, entity, 0, NULL, 45.0f, 0x2800, 10);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (entity->transform.position.y <= entity->referenceY + 50.0f && entity->state7E7 == 0) {
            if (entity->state92 == 1) {
                fn_80129E1C(entity, 2, 0);
            }
            entity->state92++;
            if (entity->state92 > 3) {
                entity->value7EC = 0.0f;
                fn_800FE8C0(entity, 1, 2);
            } else {
                entity->value7EC *= 0.4f;
            }
        }
        break;
    }
}
