#include "game.h"

s32 fn_800C3358(void *, u32);
void fn_800C49D4(void *);
void *fn_8019D610(void *, s32);
extern f32 lbl_80200B90[];

void fn_800C9B38(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f13;
    s32 var_r0;
    void *temp_r29;
    void *temp_r30;
    void *temp_r3;

    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x258));
    temp_r29 = arg0 + 0x114;
    fn_800C49D4(arg0);
    if (!((*(s32 *)((u8 *)temp_r30 + 0x8C)) & 1)) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
    if ((temp_r30 == NULL) || ((temp_r3 = fn_8019D610((*(s32 *)((u8 *)temp_r30 + 0x84)), (*(s32 *)((u8 *)temp_r29 + 0xC))), (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((*(f32 *)((u8 *)temp_r3 + 0xA0)) + (*(f32 *)((u8 *)arg0 + 0x114))), (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)temp_r3 + 0xA4)) + (*(f32 *)((u8 *)temp_r29 + 0x4))), (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((*(f32 *)((u8 *)temp_r3 + 0xA8)) + (*(f32 *)((u8 *)temp_r29 + 0x8))), (((s32) (*(u8 *)((u8 *)temp_r30 + 0x97)) == 3) != 0)) && (fn_800C3358(arg0, 6) != 0) && ((*(f32 *)((u8 *)temp_r30 + 0x7DC)) <= lbl_80200B90[0]))) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
    if (fn_800C3358(arg0, 6) != 0) {
        if ((s32) player->pad10E2[2] != 0) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) | 0x1000;
            } else {
                goto block_14;
            }
        } else {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) | 0x1000;
            __asm__ volatile("" ::: "memory");
        }
    } else if (lbl_803381B0->flagsAA4 & 0x40000000) {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) | 0x1000;
        __asm__ volatile("" ::: "memory");
    } else {
block_14:
        var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFEFFF;
    }
    (*(s32 *)((u8 *)arg0 + 0xD0)) = var_r0;
    __asm__ volatile("" ::: "memory");
    (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 0x2000);
    temp_f13 = (*(f32 *)((u8 *)temp_r29 + 0x14));
    if ((*(f32 *)((u8 *)arg0 + 0x98)) > temp_f13) {
        (*(f32 *)((u8 *)arg0 + 0x98)) = temp_f13;
    }
    (*(s8 *)((u8 *)arg0 + 0xA4)) = 1;
}
