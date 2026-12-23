#include "game.h"

extern u8 lbl_80226A28[];

void fn_8010DF88(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) != 2) {
        (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) (*(f32 *)((u8 *)arg0 + 0x2EC));
    }
    ((void (**)(void *))lbl_80226A28)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
}
