#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E36CC(void* object);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_8003BCFC(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Spawns one linked 0x2B707 entity, turns to angle2EC, then spawns fifteen 0x6B707 entities at fixed positions and
 * waits 60 */
void fn_8003E5E4(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    f32 turn;
    GameEntity* child;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x8000000B, 0, 0, 4);
        lbl_803381B0->value1BC8 = 420.0f;
        lbl_803381B0->value1BBC = 0.101647004f;
        lbl_803381B0->value1BA8 = 110.0f;
        lbl_803381B0->flagsA78 |= 0x800000;
        child = fn_8009F3C4(-1, 0x2B707, 0x6E, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        if (child != NULL) {
            fn_800EA618(&child->unk250, entity, 7);
            child->value7D8 = entity->kind90;
            child->value7D9 = entity->state91;
            child->value7DA = entity->state92;
            child->value7DB = entity->state93;
            child->flags178 |= 0x80000;
        }
        fn_80129E1C(entity, 8, 0);
        entity->angle2EC = 0.0f;
        entity->state92++;
    case 1:
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.position.y >= 200.0f) {
            entity->transform.position.y -= 2.0f;
        }
        if (fn_800E36CC(entity) != 0 && turn == 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        lbl_803381B0->flagsA90 |= 0x80000000;
        entity->value7D1++;
        fn_80129E1C(entity, 0x16, 0);
        fn_80129E1C(entity, 0x17, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 620.0f, 50.0f, 3000.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 520.0f, 60.0f, 3050.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 620.0f, 60.0f, 2950.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 500.0f, 50.0f, 3100.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 570.0f, 50.0f, 2900.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 920.0f, 170.0f, 3000.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 820.0f, 180.0f, 3050.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 920.0f, 180.0f, 2950.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 800.0f, 170.0f, 3100.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 870.0f, 160.0f, 2900.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 1020.0f, 50.0f, 3000.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 920.0f, 60.0f, 3050.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 920.0f, 60.0f, 2950.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 900.0f, 50.0f, 3100.0f, 0x100501, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 0x61, 2, -1.5707964f, 0xFF, 970.0f, 50.0f, 2900.0f, 0x100501, 0xFF, 0);
        entity->state830 = 0;
        fn_8003BCFC(entity);
        entity->timerAC = 0.0f;
        entity->state92++;
    case 3:
        if ((entity->timerAC += step) >= 60.0f) {
            fn_800FE8C0(entity, 1, 5);
        }
        break;
    }
}
