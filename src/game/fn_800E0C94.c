#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern volatile s32 lbl_803381A4;
extern u16 lbl_802D9608[];
extern u8 lbl_802DDED4[];
int fn_8000ACF8(void);
int fn_8000AD08(void);
s32 fn_8000B844(s32, s32, s32, s32);
void fn_800C468C(s32);
s32 fn_800E1464(u32, s32, s32);
void fn_800C4898(s32, s32);
s32 fn_800E14C0(u32, u32, s32, s32);
void fn_801269BC(s32, s32);

s32 fn_800E0C94(void)
{
    int a = fn_8000ACF8();
    int b = fn_8000AD08();
    u8 *table;
    if (a < 0 || b < 0) {
        return 0;
    }
    /* A while that acts as an if, as in fn_80008058; a plain if does not match. */
    while (fn_8000B844(lbl_803381A4, 0, 0, 0) != 1) {
        return 0;
    }
    fn_800C468C(0);
    fn_800C4898(fn_800E1464(0x811F8000, 2, 0), 1);
    lbl_802D9608[0] = 0;
    table = lbl_802DDED4;
    AT(s32, table, 0x10) = fn_800E14C0(0x811F8000, 0x600000, 6, 0);
    fn_801269BC(1, fn_800E1464(0x811F8000, 4, 0));
    return 1;
}
