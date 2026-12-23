#include "game.h"

void fn_8018A990(s32);
void fn_8019CF9C(s32);

void fn_80156E5C(s32 arg0) {
    Game *game = lbl_803381B0;
    s32 temp_r9;

    game->flagsA78 &= 0xFFEFFFFF;
    temp_r9 = (*(s32 *)((u8 *)game + 0x120)) | 0x2000;
    (*(s32 *)((u8 *)game + 0x120)) = temp_r9;
    game->flagsA90 &= 0xFFFFFFBF;
    fn_8018A990(1);
    fn_8019CF9C(arg0);
}
