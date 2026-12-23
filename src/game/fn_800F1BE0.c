#include "game.h"

extern f32 lbl_80202858[];

void fn_800F1BE0(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) lbl_80202858[0];
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
