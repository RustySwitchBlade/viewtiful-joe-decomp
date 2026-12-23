#include "game.h"

void fn_80121E50(s32, s32);
void fn_80126740(void);
extern u8 lbl_802DBFB4[];

s32 fn_80126698(void *arg0) {
    void *var_r31;
    s32 temp_r9;
    s32 var_r30;
    u16 temp_r0;

    temp_r0 = (*(u16 *)((u8 *)arg0 + 0x20));
    if (temp_r0 & 0x10) {
        return 1;
    }
    temp_r9 = temp_r0 & 1;
    if (temp_r9 != 0) {
        fn_80126740();
        var_r30 = 0;
        var_r31 = lbl_802DBFB4;
        do {
            if ((s32) *(u16 *)(var_r30 + lbl_802DBFB4) != 0) {
                fn_80121E50(var_r31, 1);
            }
            var_r31 += 0x7C;
            var_r30 += 0x7C;
        } while ((s32) var_r31 <= (s32) (lbl_802DBFB4 + 0x1E84));
        (*(u16 *)((u8 *)arg0 + 0x22)) = 0;
        (*(u16 *)((u8 *)arg0 + 0x24)) = 0;
        (*(u16 *)((u8 *)arg0 + 0x20)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x20)) | 0x10);
        return 1;
    }
    return 0;
}
