#include "game.h"

void fn_800FE1AC(s32, s32);

void fn_8012E578(void *arg0) {
    (*(u16 *)((u8 *)lbl_803381B0 + 0xE0)) = 0;
    fn_800FE1AC(((u8 *)&lbl_802C6280), 0);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
