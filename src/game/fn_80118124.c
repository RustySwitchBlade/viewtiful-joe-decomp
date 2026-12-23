#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern void *lbl_8023AEA4[][7];
extern void *lbl_8023AD8C[][7];
void fn_80117C3C(void *);
void fn_800D7520(void);
void fn_80189C28(void *);

void fn_80118124(void)
{
    void *table = lbl_8023AEA4[AT(s8, lbl_803381B0, 0xC8C)][AT(s8, lbl_803381B0, 0xC8D)];
    if (table != 0) fn_80117C3C(table);
    fn_800D7520();
    table = lbl_8023AD8C[AT(s8, lbl_803381B0, 0xC8C)][AT(s8, lbl_803381B0, 0xC8D)];
    if (table != 0) fn_80189C28(table);
}
