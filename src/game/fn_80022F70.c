#include "game.h"
#include "game_entity.h"

void fn_800A011C(int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FA450(GameEntity* entity, int a);
void fn_800A39E0(GameEntity* entity);
f32 fn_800E9F74(f32 value, int mode);

void fn_80022F70(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->flags8C &= 0xFFFF6FFB;
        entity->flags7A8 |= 0x10;
        entity->valueA4 = 0.0f;
        if (entity->state94 == 0xB2) {
            fn_800A011C(0x1F, 1);
        } else {
            fn_800A011C(0x10, 1);
        }
        lbl_803381B0->value1BC8 = 0.0f;
        lbl_803381B0->flagsA78 &= ~0x800000;
        lbl_803381B0->value1BA8 = 0.0f;
        lbl_803381B0->value1BB4 = 0.0f;
        entity->flag7D0 = 0;
        fn_80129E1C(entity, 0xD, 1);
        fn_800FA450(player, 0xA);
        fn_800A39E0(entity);
        entity->state92++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2)) <= 0.0f) {
            entity->valueA4 = 10.0f;
            entity->state92++;
        }
        break;
    case 11:
        entity->flags8C &= 0xFFFF6FFF;
        fn_80129E1C(entity, 0xE, 1);
        entity->flags7A8 |= 0x80000000;
        break;
    }
}
