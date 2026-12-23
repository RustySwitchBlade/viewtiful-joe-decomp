#include "game.h"

void fn_800E73B0(s32, s32, s32);
extern u8 lbl_80223738[];
extern u8 lbl_80223798[];
extern u8 lbl_80223AA4[];
extern u8 *lbl_80337684;
extern u8 *lbl_8033768C;

void fn_800E649C(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 1) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 2) {
        fn_800E73B0(arg0, NULL, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 3) {
        fn_800E73B0(arg0, NULL, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 4) {
        fn_800E73B0(arg0, lbl_8033768C, lbl_80223AA4);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 5) {
        fn_800E73B0(arg0, NULL, lbl_80223AA4);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 6) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 7) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 8) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 9) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223738);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xA) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223798);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xB) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223798);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xC) {
        fn_800E73B0(arg0, lbl_80337684, lbl_80223798);
    }
}
