#include "game.h"
#include "game_entity.h"

extern u8 lbl_80215D9C[];
extern u8 lbl_80215DD4[];
extern u8 lbl_80215E0C[];
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_801A8D30(GameEntity* entity, f32 value);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
GameWorldObject* fn_800318D8(GameEntity* entity);
void fn_800A3118(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_8002E330(GameEntity* entity) {
    entity->objectFE0 = NULL;
    entity->objectFE4 = NULL;
    entity->objectFE8 = NULL;
    entity->flags8C |= 0x40;
    entity->value9DC = 10.0f;
    entity->value2E8 = 650.0f;
    fn_800DD9A0(entity, lbl_80215D9C);
    fn_800DD9A0(entity, lbl_80215DD4);
    fn_800DD9A0(entity, lbl_80215E0C);
    entity->valueFAC = 6000;
    if (lbl_803381B0->resetArea[0x11] == 2) {
        entity->valueFAC = 9000;
    }
    if (lbl_803381B0->resetArea[0x11] == 3) {
        entity->valueFAC += entity->valueFAC / 2;
    }
    entity->value1266 = 100;
    entity->maxFAE = entity->valueFAC;
    entity->value2CA = 2;
    entity->flags7A8 |= 1;
    fn_801A8D30(entity, 1.9f);
    fn_800E348C(entity, 0, 0, 0x11, 0);
    entity->flags9B6 = 0;
    entity->state830 = 0;
    fn_800318D8(entity);
    entity->timer9D4 = 1000.0f;
    entity->flags9B6 |= 0x22;
    entity->value1050 = 100;
    entity->state1041 = 1;
    entity->flags7A8 |= 0x10;
    fn_800A3118(entity);
    fn_800FE8C0(entity, 1, 0);
}
