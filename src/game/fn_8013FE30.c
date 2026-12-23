#include "game.h"

void fn_8009FEC0(s32, s32, s32);
void fn_80189580(void *, s32, s32);
void fn_8018A344(s32, s32);
s32 fn_8018B66C(s8);
void fn_8019CF9C(void *);

void fn_8013FE30(void *arg0) {
    if (((*(s32 *)((u8 *)lbl_803381B0 + 0x100)) & 0x20000000) || (fn_8018B66C((s8) (*(u8 *)((u8 *)lbl_803381B0 + 0x160))) != 0)) {
        if (((*(s32 *)((u8 *)lbl_803381B0 + 0xA70)) & 0x08000000) && ((*(s32 *)((u8 *)lbl_803381B0 + 0xA90)) & 0x800000)) {
            fn_8019CF9C(arg0);
            return;
        }
        fn_80189580(arg0, 2, 2);
        return;
    }
    fn_8018A344(1, 0);
    fn_8009FEC0(0x88, 4, 6);
    fn_8009FEC0(0x87, 4, 6);
    fn_8009FEC0(0x88, 3, 6);
    fn_8009FEC0(6, 3, 6);
    fn_8009FEC0(0x26, 4, 6);
    fn_8009FEC0(0, 3, 4);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
