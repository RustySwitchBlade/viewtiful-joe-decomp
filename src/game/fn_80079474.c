#include "game.h"

void fn_800DD9A0(GameEntity *entity, const void *table);

extern const u8 lbl_8021A4B8[];
extern const u8 lbl_8021A4F0[];

/* Sets the entity's flags and values, calls fn_800DD9A0 for two tables and moves kind90 on by one. */
void fn_80079474(GameEntity *entity)
{
    entity->value2E8 = 10000.0f;
    entity->flags8C |= 0x7B707;
    entity->flags8C &= ~0x700;
    entity->flags8C |= 0x10100000;
    entity->state830 = 0;
    entity->flags7A8 = 1;
    entity->valueFAC = 20000;
    fn_800DD9A0(entity, lbl_8021A4B8);
    fn_800DD9A0(entity, lbl_8021A4F0);
    entity->value2E8 = 10000.0f;
    entity->flags8C &= ~0x700;
    entity->valueFAC = 10000;
    entity->kind90++;
}
