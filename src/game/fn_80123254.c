#include "game.h"

void fn_801236EC(s32, s32);
void fn_801238A0(s32, s32);
s16 *fn_80126628(s32, s32, s32);

void fn_80123254(void *arg0, void *arg1) {
    s16 *temp_r3;
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg1 + 0x3174)) + 3;
    (*(s32 *)((u8 *)arg1 + 0x3174)) = temp_r9;
    fn_801236EC(arg0, arg1);
    temp_r3 = fn_80126628(arg1, (*(u8 *)((u8 *)arg0 + 0x59)), (*(u8 *)((u8 *)arg0 + 0x55)));
    if (temp_r3 != NULL) {
        *temp_r3 = 0;
        fn_801238A0(arg0, arg1);
    }
}
