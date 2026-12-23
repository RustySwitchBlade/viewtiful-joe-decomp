#include "game.h"

void fn_800E36CC(s32);
extern u8 lbl_8023E54C[];

void fn_8013BAE0(void *arg0) {
    ((void (**)(void *))lbl_8023E54C)[(*(u8 *)((u8 *)arg0 + 0x92))](arg0);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x92)) != 0) {
        (*(f32 *)((u8 *)arg0 + 0xA8)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA8)) * 1.002f);
    }
    fn_800E36CC(arg0);
}
