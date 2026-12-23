#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns to face the player, then hops back and lands */
void fn_8003B9A4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    int step = entity->state92;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    u8 state = step;
    f32 turn;

    switch (state) {
    case 0:
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.15707964f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn <= 0.0f) {
            entity->state92++;
        }
        entity->angle7B0 = entity->transform.position.y;
        break;
    case 2:
        entity->state92 = step + 1;
    case 3:
        entity->state92++;
        if ((entity->flags2FC & 0xFF000000) != 0x7F000000) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    case 4:
        fn_800A42C4(entity, 4, 0, 0x80000000, 4);
        if (entity->state94 == 6 || entity->state94 == 0xC) {
            entity->flags7A8 |= 0x40;
        }
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7EC = 6.2999997f;
        entity->speed7F0 = 0.0f;
        entity->flags7E8 = 0x80000000;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x02000000;
        } else {
            entity->flags7E8 |= 0x01000000;
        }
        entity->state92++;
        break;
    case 5:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800A42C4(entity, 5, 0, 0, 2);
            entity->state92 = 6;
        }
    case 6:
        fn_800E36CC(entity);
        {
            f32 v = entity->value7EC;
            entity->value7EC = v + frame * (v > 0.0f ? 1.4f : 0.7f);
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
    if (entity->angle7B0 - 70.0f >= entity->transform.position.y) {
        entity->flags7A8 &= ~0x40;
    }
}
