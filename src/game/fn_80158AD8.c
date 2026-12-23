#include "game.h"

void fn_80158B80(s32);
void fn_8018D1FC(s32, s32, s32, s32, s32);
extern u8 lbl_80242AAC[];
extern u8 lbl_80242B6C[];
extern u8 lbl_80243290[];
extern u8 lbl_80243350[];

void fn_80158AD8(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r0) {
    case 0:
        if ((*(s32 *)((u8 *)lbl_803381B0 + 0x120)) & 0x4000) {
            fn_80158B80(arg0);
            (*(u8 *)((u8 *)arg0 + 0x91)) = 1U;
            return;
        }
        fn_8018D1FC(arg0, 0x18, lbl_80242B6C, lbl_80242AAC, 0);
        return;
    case 1:
        fn_8018D1FC(arg0, 0x18, lbl_80243350, lbl_80243290, 0);
        return;
    }
}
