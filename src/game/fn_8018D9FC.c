#include "game.h"

void fn_8018DAB8(s32, s32, s32);
void fn_8018E1F4(s32, s32);
extern f32 lbl_8020CE10[];
extern f32 lbl_8020CE14[];

void fn_8018D9FC(void *arg0, s32 arg1, s32 arg2) {
    GameEntity *player = &lbl_802C6280;
    if (!(lbl_803381B0->flagsA70 & 0x08000000) && (((s32) (*(u8 *)((u8 *)arg0 + 0x97)) != 1) || ((s32) player->value110C <= 0))) {
        if (((*(f32 *)((u8 *)arg0 + 0x998)) <= lbl_8020CE10[0])) {
            (*(f32 *)((u8 *)arg0 + 0x998)) = (f32) lbl_8020CE14[0];
            if (arg1 == 1) {
                fn_8018E1F4(arg0, 1);
            }
            if (arg1 == 2) {
                fn_8018E1F4(arg0, 2);
            }
        }
        fn_8018DAB8(arg0, arg1, arg2);
    }
}
