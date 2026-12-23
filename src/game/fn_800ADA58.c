#include "game.h"

extern u8 lbl_802162E0[];
extern u8 lbl_80216350[];
extern u8 lbl_8021E388[];
void fn_800DD9A0(GameEntity *entity, void *table);
void fn_800B58F4(GameEntity *);
void fn_800A3118(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800ADA58(GameEntity *entity)
{
    if (entity->state95 == 0) {
        entity->value9EC = 1.0f;
        entity->valueB8C = entity->value168;
        entity->value9D2 = 0;
        entity->value2E8 = 100.0f;
        fn_800DD9A0(entity, lbl_802162E0);
        entity->tableE4 = lbl_8021E388;
        fn_800DD9A0(entity, lbl_80216350);
        entity->valueFAC = 6000;
        if (*((u8 *)lbl_803381B0 + 0xF1) == 2) {
            entity->valueFAC = 9000;
        }
        if (*((u8 *)lbl_803381B0 + 0xF1) == 3) {
            entity->valueFAC += entity->valueFAC / 2;
        }
        entity->value1266 = 100;
        entity->maxFAE = entity->valueFAC;
        fn_800B58F4(entity);
        fn_800A3118(entity);
        fn_800FE8C0(entity, 1, 0);
    } else {
        entity->flags8C &= ~4;
        entity->valueFAC = 1;
        entity->flags7A8 |= 0x10;
        fn_800FE8C0(entity, 1, 10);
    }
}
