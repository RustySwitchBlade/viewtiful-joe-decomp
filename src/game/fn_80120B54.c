#include "game.h"

void fn_80120C30(s32, s32);
void fn_80120CBC(s32);
void fn_80120D54(s32);
void fn_80120DBC(s32);
void fn_80120E34(s32);
void fn_80120E84(s32, s32);

void fn_80120B54(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(u16 *)((u8 *)arg0 + 0x24)) & 0x100;
    if (temp_r9 != 0) {
        fn_80120C30(arg0, NULL);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 0x200) {
        fn_80120C30(arg0, 1);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 1) {
        fn_80120CBC(arg0);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 2) {
        fn_80120D54(arg0);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 4) {
        fn_80120DBC(arg0);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 8) {
        fn_80120E34(arg0);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 0x10) {
        fn_80120E84(arg0, 2);
    }
    if ((*(u16 *)((u8 *)arg0 + 0x24)) & 0x20) {
        fn_80120E84(arg0, 3);
    }
    (*(u16 *)((u8 *)arg0 + 0x24)) = 0U;
}
