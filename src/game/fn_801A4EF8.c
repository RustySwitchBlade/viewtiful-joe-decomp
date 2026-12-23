#include "game.h"

void fn_801A4B78(s32);
void fn_801A4BD8(s32);
void fn_801A4D50(s32);

s32 fn_801A4EF8(void **arg0, void *arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r30_3;
    s32 temp_r30_4;
    void **var_r29;
    void *temp_r11;
    void *temp_r9;

    var_r29 = arg0;
    fn_801A4B78((*(s32 *)((u8 *)arg1 + 0x4)));
    fn_801A4BD8((*(s32 *)((u8 *)arg1 + 0x8)));
    if ((void *) *var_r29 != NULL) {
        do {
            temp_r9 = *var_r29;
            temp_r0 = (*(s32 *)((u8 *)temp_r9 + 0xC));
            var_r29 = temp_r9 + 0xC;
        } while (temp_r0 != 0);
    }
    *var_r29 = arg1;
    (*(s32 *)((u8 *)arg1 + 0x30)) = arg2;
    temp_r11 = (*(s32 *)((u8 *)arg1 + 0x4));
    temp_r30_2 = (((*(u16 *)((u8 *)temp_r11 + 0x38)) * 6) + 0x1F) & 0xFFFFFFE0;
    (*(s32 *)((u8 *)arg1 + 0x34)) = (s32) (arg2 + temp_r30_2);
    temp_r30_3 = temp_r30_2 + ((((*(u16 *)((u8 *)temp_r11 + 0x38)) * 6) + 0x1F) & 0xFFFFFFE0);
    (*(s32 *)((u8 *)arg1 + 0x3C)) = (s32) (arg2 + temp_r30_3);
    temp_r30_4 = temp_r30_3 + ((((*(u16 *)((u8 *)temp_r11 + 0x38)) * 2) + 0x1F) & 0xFFFFFFE0);
    (*(s32 *)((u8 *)arg1 + 0x38)) = (s32) (arg2 + temp_r30_4);
    temp_r30 = temp_r30_4 + ((((*(u16 *)((u8 *)temp_r11 + 0x3A)) * 6) + 0x1F) & 0xFFFFFFE0);
    fn_801A4D50(*var_r29);
    return temp_r30;
}
