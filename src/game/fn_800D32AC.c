#include "game.h"

void fn_8000A7F0(void);
void fn_800D3440(s32, s32, s32, s32);
void fn_800E23A0(s32);
void fn_800E24E4(s32);
void fn_801A8EF0(void);
void fn_801A9188(void);
void fn_801A9228(void);
void fn_801A92C8(void);

void fn_800D32AC(void) {
    s32 temp_r0;
    s32 var_r31;

    fn_801A8EF0();
    var_r31 = 0;
    fn_800E23A0(0);
    temp_r0 = (*(s32 *)((u8 *)lbl_803381B0 + 0xA9C));
    if (temp_r0 & 0x400000) {
        var_r31 = 1;
    }
    if (temp_r0 & 0x800000) {
        var_r31 = 2;
    }
    if (temp_r0 & 0x01000000) {
        var_r31 = 3;
    }
    if (var_r31 != 0) if (var_r31 >= 0) if (var_r31 <= 3) {
        fn_800D3440(0x415, 0x15, 0, 0x20000);
        fn_801A9188();
        fn_800D3440(0x415, 0x15, 0x20000, -1);
        fn_800E24E4(2);
        fn_801A9228();
        fn_801A92C8();
        fn_800D3440(0x15, 1, 0, -1);
        fn_800E24E4(0);
        fn_800E24E4(1);
        fn_800D3440(1, 0, 0, -1);
        return;
    }
    fn_800D3440(0x415, 0x15, 0x40000, -1);
    fn_800E24E4(2);
    if (!(lbl_803381B0->flagsA70 & 0x20)) {
        fn_801A92C8();
    }
    fn_800D3440(0x15, 1, 0x40000, -1);
    fn_800E24E4(0);
    fn_8000A7F0();
    fn_800D3440(0x415, 0x15, 0, 0x40000);
    if (lbl_803381B0->flagsA70 & 0x20) {
        fn_801A92C8();
    }
    fn_800D3440(0x15, 1, 0, 0x40000);
    fn_800E24E4(1);
    fn_800D3440(1, 0, 0, -1);
}
