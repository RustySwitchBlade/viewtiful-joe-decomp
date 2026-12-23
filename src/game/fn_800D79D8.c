#include "game.h"

void fn_8019C7CC(void *);
void fn_8019CD98(s32);

void fn_800D79D8(void) {
    s32 temp_r10;
    void *temp_r30;
    void *temp_r31;

    temp_r10 = (*(s32 *)((u8 *)lbl_803381B0 + 0x8));
    temp_r31 = temp_r10 + ((*(s32 *)((u8 *)lbl_803381B0 + 0xC6C)) * 0xA88);
    temp_r30 = temp_r10 + ((*(s32 *)((u8 *)lbl_803381B0 + 0xC70)) * 0xA88);
    if ((s32) (*(u8 *)((u8 *)temp_r31 + 0x94)) == 0x5A) {
        fn_8019CD98((*(s32 *)((u8 *)temp_r31 + 0x780)));
        fn_8019C7CC(temp_r31);
    }
    if ((s32) (*(u8 *)((u8 *)temp_r30 + 0x94)) == 0x5A) {
        fn_8019CD98((*(s32 *)((u8 *)temp_r30 + 0x780)));
        fn_8019C7CC(temp_r30);
    }
}
