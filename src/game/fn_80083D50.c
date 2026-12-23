#include "game.h"
#include "game_entity.h"

void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *entity, int a, int b);
extern const u8 lbl_8021B0F8[];

/* Sets value2E8 and speed7F0, clears valueFAC and four bits of flags8C, sets one, runs fn_800DD9A0 on lbl_8021B0F8 and
   goes to state 1. */
void fn_80083D50(GameEntity *entity) {
    entity->value2E8 = 100.0f;
    entity->valueFAC = 0;
    entity->flags8C &= ~0x700;
    entity->flags8C &= ~0x8000;
    entity->flags8C |= 0x100000;
    fn_800DD9A0(entity, lbl_8021B0F8);
    entity->speed7F0 = 3.0f;
    fn_800FE8C0(entity, 1, 0);
}
