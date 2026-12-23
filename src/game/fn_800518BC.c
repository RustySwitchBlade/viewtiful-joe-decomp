#include "game.h"

extern f32 lbl_801FA588[];

void fn_800518BC(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xD) {
        if (((*(f32 *)((u8 *)arg0 + 0x9DC)) <= lbl_801FA588[0])) {
            if (((*(f32 *)((u8 *)arg0 + 0x9D4)) <= lbl_801FA588[0])) {
                (*(u16 *)((u8 *)arg0 + 0x9B4)) = 0;
                return;
            }
            (*(u16 *)((u8 *)arg0 + 0x9B4)) = 2;
            return;
        }
        if (((*(f32 *)((u8 *)arg0 + 0x9D4)) <= lbl_801FA588[0])) {
            (*(u16 *)((u8 *)arg0 + 0x9B4)) = 1;
            return;
        }
        (*(u16 *)((u8 *)arg0 + 0x9B4)) = 3;
    }
}
