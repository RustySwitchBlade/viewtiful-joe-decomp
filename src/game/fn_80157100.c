#include "game.h"

void fn_800D75D4(s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_801571F8(s32);
void fn_80188D90(s32);
void fn_8018A344(s32, s32);
s32 fn_8018AC50(s32, s32, s32);

void fn_80157100(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r9;
    u8 temp_r30;

    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r30) {
    case 0:
        if ((*(s32 *)((u8 *)lbl_803381B0 + 0x120)) & 0x4000) {
            temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x800000;
            if (temp_r9 != 0) {
                fn_8018A344(1, 0);
                fn_800D75D4(0xD);
                fn_800F93A4(((u8 *)player), 0, 0, 1, 0xA);
                (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
                return;
            }
        }
        return;
    case 1:
        fn_80188D90(arg0);
        return;
    case 2:
        if (fn_8018AC50(arg0, 0, 0) != 0) {
            lbl_803381B0->flagsA80 |= 0xC000; lbl_803381B0->flagsA80 |= 0xF0000;
            (*(u8 *)((u8 *)arg0 + 0x90)) = temp_r30;
            return;
        }
        fn_801571F8(arg0);
        break;
    }
}
