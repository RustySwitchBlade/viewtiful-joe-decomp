#include "game.h"
#include "game_entity.h"

extern u8 lbl_802162E0[];
extern u8 lbl_80216350[];
void fn_8002D5A0(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800A3118(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80028828(GameEntity* entity) {
    entity->valueB8C = entity->value168;
    entity->value2E8 = 100.0f;
    entity->value9EC = 1.0f;
    fn_8002D5A0(entity);
    if (entity->state95 == 0) {
        fn_800DD9A0(entity, lbl_802162E0);
        fn_800DD9A0(entity, lbl_80216350);
        if (entity->state94 == 4) {
            entity->valueFAC = 4000;
        } else {
            entity->valueFAC = 5000;
        }
        if (lbl_803381B0->resetArea[0x11] == 2) {
            entity->valueFAC += entity->valueFAC / 2;
        }
        if (lbl_803381B0->resetArea[0x11] == 3) {
            entity->valueFAC += entity->valueFAC / 2;
        }
        entity->maxFAE = entity->valueFAC;
        entity->value1266 = 100;
        entity->mode9B4 = 0;
        entity->flags9B6 = 0;
        fn_800A3118(entity);
        lbl_803381B0->value5246E = 0;
        fn_800FE8C0(entity, 1, 0);
    } else {
        entity->flags7A8 |= 0x10;
        fn_800FE8C0(entity, 1, 0x12);
        entity->valueFAC = 1;
    }
    entity->state94 = 4;
}
