#include "game.h"

s32 fn_800A3F44(s32, s32);
void fn_800FA450(s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_80093CE8(void *arg0) {
    fn_800FA450(((u8 *)&lbl_802C6280), 1);
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800A3F44(arg0, 1);
    fn_800FE8C0(arg0, 1, 0);
}
