#include "game.h"

void fn_801343AC(s32);
void fn_80134770(s32);
void fn_801347CC(s32);
void fn_8018A344(s32, s32);
void fn_8018A744(s32, s32);
void fn_8019CF9C(s32);

typedef struct View0 { u8 pad0[0x91]; u8 v91; } View0;
typedef struct View1 { u8 pad0[0x114]; s32 v114; u8 pad118[0xB44]; s32 vC5C; } View1;
void fn_801342F4(void *arg0) {
    register u8 temp_r9 asm("r9");

    temp_r9 = ((View0 *)arg0)->v91;
    switch ((s32) temp_r9) {
    case 0:
        { register u8 next asm("r0"); next = temp_r9 + 1; ((View0 *)arg0)->v91 = next; }
        fn_8018A344(3, 0);
        return;
    case 1:
        fn_801343AC(arg0);
        fn_80134770(arg0);
        fn_801347CC(arg0);
        return;
    case 2:
        fn_8018A744(arg0, 0);
        ((View1 *)lbl_803381B0)->vC5C = (s32) (((View1 *)lbl_803381B0)->vC5C | 0x80000000);
        ((View1 *)lbl_803381B0)->v114 = (s32) (((View1 *)lbl_803381B0)->v114 | 0x1000);
        fn_8019CF9C(arg0);
        return;
    }
}
