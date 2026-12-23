#include "game.h"
#include "game_entity.h"

extern u8 lbl_80214D34[];
extern u8 lbl_80214E9C[];
extern u8 lbl_80214ED4[];
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_801A8D30(GameEntity* entity, f32 value);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800A3118(GameEntity* entity);

/* Initialization with health scaled by the difficulty setting at Game+0xF1 */
void fn_8001F030(GameEntity* entity) {
    entity->flags8C |= 0x01000000;
    entity->valueA48 = 1;
    entity->value2E8 = 100.0f;
    if (entity->state94 == 0xB2) {
        entity->valueFAC = 4000;
        entity->maxFAE = 4000;
    } else {
        entity->valueFAC = 1000;
        entity->maxFAE = 1000;
    }
    if (lbl_803381B0->resetArea[0x11] == 2) {
        entity->valueFAC += entity->valueFAC / 2;
    }
    if (lbl_803381B0->resetArea[0x11] == 3) {
        entity->valueFAC = (u16)entity->valueFAC * 2;
    }
    entity->value1266 = 100;
    entity->value1267 = 0;
    entity->maxFAE = entity->valueFAC;
    entity->tableE4 = lbl_80214D34;
    lbl_803381B0->value5246E = 0;
    lbl_803381B0->value52470 = 0;
    fn_800DD9A0(entity, lbl_80214E9C);
    fn_800DD9A0(entity, lbl_80214ED4);
    fn_801A8D30(entity, 2.0f);
    fn_800E348C(entity, 1, 0, 0x401, 0);
    fn_800FE8C0(entity, 1, 1);
    fn_800A3118(entity);
}
