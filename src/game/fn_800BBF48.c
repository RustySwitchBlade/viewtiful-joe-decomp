#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);

void fn_800BBF48(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 2:
        break;
    case 0:
        fn_800E348C(arg0, 0, 0, 0, 0);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        fn_800E36CC(arg0);
        if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        }
        break;
    }
}
