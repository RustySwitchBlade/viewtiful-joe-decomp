#include "game.h"

void fn_800A1198(s32);
void fn_800F947C(s32, s32, u8);
void fn_800FA450(GameEntity *);
void fn_8019BF80(s32);

void fn_800A3FB8(void *arg0) {
    fn_800FA450(((u8 *)&lbl_802C6280));
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    fn_8019BF80(0xA);
    fn_800A1198(arg0);
    fn_800F947C(1, arg0 + 0x60, (*(u8 *)((u8 *)arg0 + 0x831)));
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
}
