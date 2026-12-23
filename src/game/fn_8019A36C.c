#include "game.h"

void fn_800FE8C0(s32, s32, s32);
void fn_8019A968(void);
void fn_801AF594(s32);
extern f32 lbl_8020D600[];
extern f32 lbl_8020D604[];

void fn_8019A36C(s32 arg0) {
    GameEntity *player = &lbl_802C6280;
    fn_8019A968();
    lbl_803381B0->flagsA98 &= 0xFFFFFEFF;
    (*(s32 *)((u8 *)lbl_803381B0 + 0xA88)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xA88)) | 0x200000);
    fn_801AF594(5);
    (*(f32 *)(((u8 *)player) + 0x194)) = (f32) lbl_8020D600[0];
    player->angle2EC = lbl_8020D600[0];
    lbl_803381B0->value52478 = lbl_8020D604[0];
    (*(s32 *)((u8 *)lbl_803381B0 + 0xF4)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xF4)) | 0x60);
    fn_800FE8C0(arg0, 5, 0);
}
