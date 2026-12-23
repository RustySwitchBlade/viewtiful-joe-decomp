#include "game.h"

void fn_801123EC();
void fn_80189D78();
void fn_80189EAC();
void fn_80189FC4();
void fn_8018A190();
void fn_801920F4();

void fn_80189D1C(s32 arg0) {
    s32 temp_r9;

    if (arg0 != 1) {
        temp_r9 = lbl_803381B0->flagsA80 & 0x20;
        if (temp_r9 == 0) {
            fn_80189EAC();
            fn_801920F4();
            if (lbl_803381B0->flagsA70 & 0x200) {
                fn_80189FC4();
            }
            fn_8018A190();
            fn_80189D78();
            fn_801123EC();
        }
    }
}
