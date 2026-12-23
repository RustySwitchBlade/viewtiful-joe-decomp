#include "game.h"

void fn_800FE634(s32, s32);
void fn_800FF638(s32, s32);
s32 fn_800FFF8C(s32);
void fn_80100D68(s32);
extern s32 lbl_8026E958[];

void fn_80102794(void *arg0) {
    s32 var_r9;

    var_r9 = lbl_8026E958[0] & 0x100;
    if (var_r9 != 0) {
        var_r9 = (*(s32 *)((u8 *)arg0 + 0x7E8)) & 0x200;
        if (var_r9 == 0) {
            var_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0xA88)) & 0x40000000;
            if (var_r9 == 0) {
                fn_800FE634(arg0, 0);
                fn_800FF638(arg0, 1);
                return;
            }
        }
    }
    if ((fn_800FFF8C(arg0) == 0) && (lbl_8026E958[0] & 0x400)) {
        fn_80100D68(arg0);
    }
}
