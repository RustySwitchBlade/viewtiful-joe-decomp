#include "game.h"

void OSPanic();
void OSReport();
void fn_801231AC(s32);
void fn_80123254(s32);
void fn_801232BC(s32);
void fn_80123300(s32);
void fn_80123598(s32);
void fn_801235EC(s32);
extern u8 lbl_80205418[];
extern u8 lbl_80205440[];
extern u8 lbl_80205460[];

void fn_801230C4(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x58));
    switch ((s32) temp_r0) {
    case 0x80:
        fn_80123254(arg0);
        return;
    case 0x90:
        fn_801231AC(arg0);
        return;
    case 0xB0:
        fn_80123300(arg0);
        return;
    case 0xC0:
        fn_801232BC(arg0);
        return;
    case 0xE0:
        fn_80123598(arg0);
        return;
    case 0xF0:
        fn_801235EC(arg0);
        return;
    default:
        OSReport(lbl_80205418, (*(u8 *)((u8 *)arg0 + 0x54)), (*(u8 *)((u8 *)arg0 + 0x55)), (*(u8 *)((u8 *)arg0 + 0x56)));
        OSPanic(lbl_80205440, 0x3C, lbl_80205460);
        return;
    }
}
