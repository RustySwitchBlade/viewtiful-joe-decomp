#include "game.h"
#include "game_entity.h"

extern u8 lbl_80214BAC[];
extern u8 lbl_80214BE4[];
extern u8 lbl_80214C1C[];
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_801A8D30(GameEntity* entity, f32 value);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity* entity, int a, int b);
GameEntity* fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800A3118(GameEntity* entity);

/* Sets the entity up: valueFAC by state94 and resetArea[0x11], three tables, then a second entity from fn_800F47C8 */
void fn_800194B0(GameEntity* entity) {
    GameEntity* child;

    entity->flags8C |= 0x01000000;
    entity->value2E8 = 2000.0f;
    entity->flags8C |= 0x00010000;
    entity->valueAD0 = 1;
    entity->vectorAA0.x = 0.0f;
    entity->vectorAA0.y = 90.0f;
    entity->vectorAA0.z = 419.99997f;
    if (entity->state94 == 0xB3) {
        entity->maxFAE = entity->valueFAC = 5000;
    } else {
        entity->maxFAE = entity->valueFAC = 3000;
    }
    if (lbl_803381B0->resetArea[0x11] == 2) {
        entity->valueFAC += entity->valueFAC / 2;
    }
    if (lbl_803381B0->resetArea[0x11] == 3) {
        entity->valueFAC += entity->valueFAC;
    }
    entity->maxFAE = entity->valueFAC;
    entity->value2CA = 2;
    entity->value1266 = 100;
    entity->value1267 = 0;
    fn_800DD9A0(entity, lbl_80214BAC);
    fn_800DD9A0(entity, lbl_80214BE4);
    fn_800DD9A0(entity, lbl_80214C1C);
    fn_801A8D30(entity, 3.8f);
    fn_800E348C(entity, 0, 0, 0x11, 0);
    fn_800FE8C0(entity, 1, 0);
    lbl_803381B0->value5246E = 1000;
    entity->flag7D0 = 1;
    entity->value7D1 = 0;
    if (entity->state94 == 0xB3) {
        child = fn_800F47C8(-1, 7, 0xE2, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->group794);
    } else {
        child = fn_800F47C8(-1, 7, 0x68, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->group794);
    }
    if (child != NULL) {
        fn_800EA618((u8*)child + 0x250, entity, 9);
    }
    entity->flags17C &= ~0x80000;
    fn_800A3118(entity);
}
