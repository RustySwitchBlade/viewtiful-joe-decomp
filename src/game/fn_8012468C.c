#include "game.h"

void fn_80124768(s32);
void fn_8012478C(s32);
void fn_801247F4(s32);
void fn_80124810(s32, s32, s32);
extern u16 lbl_802D95E0[];

void fn_8012468C(void *arg0) {
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 temp_r9;

    if (!(lbl_802D95E0[0] & 0x20) && (temp_r9 = (*(u16 *)((u8 *)arg0 + 0x0)), (((temp_r9 & 0x8000) == 0) != 0)) && (temp_r0 = (*(s32 *)((u8 *)arg0 + 0x20)), ((temp_r0 == 0) == 0))) {
        temp_r10 = temp_r0 & 1;
        if (temp_r10 != 0) {
            fn_80124768(arg0);
            return;
        }
        if (temp_r9 & 2) {
            temp_r10_2 = temp_r0 & 2;
            if (temp_r10_2 != 0) {
                fn_8012478C(arg0);
                return;
            }
            if (temp_r9 & 0x10) {
                temp_r9_2 = temp_r0 & 0x10;
                if (temp_r9_2 != 0) {
                    (*(s32 *)((u8 *)arg0 + 0x20)) = (s32) (temp_r0 & 0xFFFFFFEF);
                    fn_801247F4(arg0);
                    return;
                }
                temp_r9_3 = temp_r0 & 4;
                if (temp_r9_3 != 0) {
                    (*(s32 *)((u8 *)arg0 + 0x20)) = (s32) (temp_r0 & 0xFFFFFFFB);
                    fn_80124810(arg0, (*(s16 *)((u8 *)arg0 + 0x48)), (*(s16 *)((u8 *)arg0 + 0x4A)));
                    return;
                }
                temp_r9_4 = temp_r0 & 8;
                if (temp_r9_4 != 0) {
                    (*(s32 *)((u8 *)arg0 + 0x20)) = (s32) (temp_r0 & 0xFFFFFFF7);
                    fn_80124810(arg0, 0x32, 0);
                }
            }
        }
    }
}
