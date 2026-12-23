#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern f32 lbl_801FFE18[];
extern u8 lbl_8021EB54[];
extern u8 lbl_8021EBFC[];
extern u8 lbl_8021EC34[];
extern u8 lbl_8021EC6C[];
extern u8 lbl_8021ECA4[];
extern u8 lbl_8021ECDC[];
extern u8 lbl_8021ED14[];
extern u8 lbl_8021ED4C[];
extern u8 lbl_8021ED84[];

typedef struct View0 { u8 pad0[0x60]; f32 v60; f32 v64; u8 pad68[0x24]; s32 v8C; u8 v90; u8 pad91[0x6F]; f32 v100; u8 pad104[0x57]; u8 v15B; u8 pad15C[0x104]; f32 v260; u8 pad264[0x7C]; f32 v2E0; u8 pad2E4[0x4C4]; s32 v7A8; u8 pad7AC[0x84]; u8 v830; } View0;
void fn_800B8EF4(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r0_3;
    s32 var_r0;
    u16 temp_r0;
    u8 temp_r0_2;

    ((View0 *)arg0)->v100 = (f32) lbl_803381B0->value52478;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r0_2 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r0_2 == 0) {
        if (((View0 *)arg0)->v64 > ((View0 *)arg0)->v2E0) {
            ((View0 *)arg0)->v260 = ((View0 *)arg0)->v2E0;
            ((View0 *)arg0)->v64 = ((View0 *)arg0)->v2E0;
        }
        if (!(player->flags7A8 & 0x10)) {
            var_r0 = ((View0 *)arg0)->v8C | 0x8000;
        } else {
            var_r0 = ((View0 *)arg0)->v8C & 0xFFFF7FFF;
        }
        ((View0 *)arg0)->v8C = var_r0;
        __asm__ volatile("" ::: "memory");
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021EB54)[((View0 *)arg0)->v90](arg0);
        } else {
            ((View0 *)arg0)->v830 = 0;
        }
        if (((View0 *)arg0)->v7A8 & 1) {
            ((View0 *)arg0)->v60 = (f32) lbl_801FFE18[0];
        }
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_3 = ((View0 *)arg0)->v7A8;
    if (temp_r0_3 < 0) {
        fn_800A402C(arg0);
        return;
    }
    if (!(temp_r0_3 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021EBFC);
        fn_800DD9A0(arg0, lbl_8021EC34);
        fn_800DD9A0(arg0, lbl_8021EC6C);
        fn_800DD9A0(arg0, lbl_8021ECA4);
        fn_800DD9A0(arg0, lbl_8021ECDC);
        fn_800DD9A0(arg0, lbl_8021ED14);
        fn_800DD9A0(arg0, lbl_8021ED4C);
        fn_800DD9A0(arg0, lbl_8021ED84);
    }
    fn_800DD4C4(arg0);
}
