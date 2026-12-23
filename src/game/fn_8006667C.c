#include "game.h"

void fn_80067D0C(s32);
void fn_80067DD0(s32);
void fn_80068610(s32, f32, f32);
void fn_800E90EC(s32, GameVec3 *);
s32 fn_800E95A8(s32, GameEntity *);
void fn_800FE8C0(s32, s32, s32);
f32 sqrtf();
extern f32 lbl_80338110;

void fn_8006667C(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;

    fn_80067D0C(arg0);
    fn_80067DD0(arg0);
    switch ((s32) (*(u8 *)((u8 *)arg0 + 0x92))) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        return;
    case 1:
        fn_800E90EC(arg0 + 0x60, &player->transform.position);
        if ((sqrtf() > 600.0f) && (fn_800E95A8(arg0, ((u8 *)player)) == 1)) {
            fn_80068610(arg0, 10.0f, 1.0f);
        } else {
            fn_80068610(arg0, 0.0f, 0.5f);
        }
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338110;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if ((temp_f0 >= 240.0f)) {
            fn_800FE8C0(arg0, 1, 0);
        }
        return;
    }
}
