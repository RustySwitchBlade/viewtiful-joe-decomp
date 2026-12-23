#include "game.h"

void fn_80195CE4(void *arg0) {
    Game *game = lbl_803381B0;
    (*(s32 *)((u8 *)game + 0xDF30)) = 0xB0;
    (*(s32 *)((u8 *)game + 0xDF20)) = (s32) ((*(s32 *)((u8 *)game + 0xDF20)) | 2);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
