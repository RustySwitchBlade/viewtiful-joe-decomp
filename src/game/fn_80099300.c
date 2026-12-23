#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80099300(void *arg0) {
    Game *game = lbl_803381B0;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x1000);
    if (game->flagsAA4 & 0x40000000) {
        fn_800FE8C0(arg0, 3, 1);
        return;
    }
    fn_800FE8C0(arg0, 3, 0);
}
