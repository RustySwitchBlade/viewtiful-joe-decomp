#include "game.h"

/* Fields the shared struct doesn't name yet */
#define VALUE7F4(e) (*(s16 *)((u8 *)(e) + 0x7F4))
#define VALUE7F6(e) (*(s16 *)((u8 *)(e) + 0x7F6))

void fn_800DD9A0(GameEntity *, const void *);

extern u8 lbl_802189F8[];
extern u8 lbl_80218A30[];

/* Sets the entity's flags and starting values, passes two tables to fn_800DD9A0 and goes to the next kind90. */
void fn_8006A1A0(GameEntity *e) {
    e->value2E8 = 1000.0f;
    e->flags8C = (e->flags8C | 0x6B707) & ~0x700;
    fn_800DD9A0(e, lbl_802189F8);
    fn_800DD9A0(e, lbl_80218A30);
    e->flags8C |= 0x9000;
    VALUE7F6(e) = 3;
    e->state830 = 0;
    e->flags7A8 = 1;
    VALUE7F4(e) = 3;
    e->valueFAC = 400;
    e->kind90++;
}
