#include "game.h"


void fn_8014B8EC(void *arg0) {
    s32 read_4;
    Game *game = lbl_803381B0;
    read_4 = (*(s32 *)((u8 *)arg0 + 0x8C));
    (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) (game->value52484 * 1.8f);
    (*(u8 *)((u8 *)arg0 + 0x796)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFFE);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (read_4 | 0x2000);
    (*(u8 *)((u8 *)arg0 + 0x2C0)) = 0;
    (*(s8 *)((u8 *)arg0 + 0x830)) = 0;
}
