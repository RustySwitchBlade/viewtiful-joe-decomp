#include "game.h"

s32 fn_8004D6F4(void *, s32, s32);                        
s32 fn_800A1780(void *, f32 *, f32);                  
s32 fn_800DD9A0(void *, void *);                         
s32 fn_800E36CC(void *);                              
s32 fn_800FAC90(void *, s32, f32);                         
s32 fn_800FAD58(s32, void *);                         
s32 fn_800FE664(void *, void *);                      
s32 fn_800FE6DC(void *, void *, u8);                
s32 fn_80129E1C(void *, s32, s32);                        
s32 fn_8019D630(void);                                 
extern u8 lbl_80217100[];
extern u8 lbl_80217464[];
extern u8 lbl_8021749C[];
extern u8 lbl_802174D4[];

void fn_8004F3F0(GameEntity *arg0) {
    f32 pos[3];
    f32 var_f0;
    s32 var_r30;
    u8 temp_r0;
    register u8 var_r0 __asm__("r0");

    temp_r0 = arg0->state92;
    arg0->valueA4 = (f32) (arg0->valueA4 + lbl_803381B0->value52484);
    switch ((s32) temp_r0) {                        
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x830)) = 0xFF;
        arg0->flags7A8 = (s32) (arg0->flags7A8 | 0x10);
        if (fn_8019D630() & 1) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xD) {
                fn_80129E1C(arg0, 0, 0);
            } else {
                fn_80129E1C(arg0, 2, 0);
            }
            pos[0] = 0.0f;
            pos[1] = 110.0f;
            if (1.5707964f < (*(f32 *)((u8 *)arg0 + 0x70))) {
                var_f0 = -80.0f;
            } else {
                var_f0 = 80.0f;
            }
            var_r0 = 0;
        } else {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xD) {
                fn_80129E1C(arg0, 1, 0);
            } else {
                fn_80129E1C(arg0, 0, 0);
            }
            pos[0] = 0.0f;
            pos[1] = 30.0f;
            if (1.5707964f < (*(f32 *)((u8 *)arg0 + 0x70))) {
                var_f0 = -110.0f;
            } else {
                var_f0 = 110.0f;
            }
            var_r0 = 1;
        }
        pos[2] = var_f0;
        (*(u8 *)((u8 *)arg0 + 0x93)) = var_r0;
        __asm__ volatile("" ::: "memory");
        fn_800FE664(arg0, lbl_80217100 + (*(u8 *)((u8 *)arg0 + 0x93)) * 8);
        arg0->flagsD8 = (u16) (arg0->flagsD8 | 4);
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xD) {
            fn_80129E1C(arg0, 0xE, 0);
        } else {
            fn_80129E1C(arg0, 0x2A, 0);
        }
        fn_800A1780(arg0, pos, 1.1f);
        (*(u8 *)((u8 *)arg0 + 0x796)) = 0U;
        arg0->angle2EC = (f32) (*(f32 *)((u8 *)arg0 + 0x70));
        arg0->state92 = (u8) (arg0->state92 + 1);
        
    case 1:
        if (fn_800FE6DC(arg0, lbl_80217100 + (*(u8 *)((u8 *)arg0 + 0x93)) * 8, (*(u8 *)((u8 *)arg0 + 0x796))) != 0) {
            f32 range = 62500.0f;
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x93)) == 0) {
                var_r30 = fn_800FAC90(arg0, 1, range);
                fn_800DD9A0(arg0, &lbl_80217464);
                fn_800DD9A0(arg0, &lbl_8021749C);
            } else {
                var_r30 = fn_800FAC90(arg0, 0, range);
                fn_800DD9A0(arg0, &lbl_802174D4);
            }
            if (var_r30 > 0) {
                if ((s32) (*(u8 *)((u8 *)arg0 + 0x796)) == 0) {
                    fn_800FAD58(var_r30, arg0);
                }
                (*(u8 *)((u8 *)arg0 + 0x796)) = 1U;
                arg0->state92 = (u8) (arg0->state92 + 1);
            }
        }
        
    case 2:
        fn_800E36CC(arg0);
        if ((*(u32 *)((u8 *)arg0 + 0x174)) & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
            arg0->flags7A8 = (s32) (arg0->flags7A8 & 0xFFFFFFEF);
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0xD) {
                fn_8004D6F4(arg0, 1, 0);
                return;
            }
            fn_8004D6F4(arg0, 1, 0);
        } else {
            return;
        }
        break;
    }
}
