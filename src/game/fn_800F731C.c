#include "game.h"

extern void *lbl_80338248;

typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x24]; s32 v8C; u8 v90; u8 pad91[0x1E6]; u8 v277; } View0;
typedef struct View1 { u8 pad0[0xDF20]; s32 vDF20; u8 padDF24[0x44500]; f32 v52424; } View1;
typedef struct View2 { u8 pad0[0x10]; s32 v10; s32 v14; } View2;
void fn_800F731C(void *arg0) {
    ((View0 *)arg0)->v277 = 0xE0;
    ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x10);
    ((View1 *)lbl_803381B0)->v52424 = (f32) ((View0 *)arg0)->v64;
    ((View1 *)lbl_803381B0)->vDF20 = (s32) (((View1 *)lbl_803381B0)->vDF20 | 2);
    ((View2 *)lbl_80338248)->v10 = 0xA0;
    ((View1 *)lbl_803381B0)->vDF20 = (s32) (((View1 *)lbl_803381B0)->vDF20 | 4);
    ((View2 *)lbl_80338248)->v14 = 0x7D4400;
    ((View0 *)arg0)->v90 = (u8) (((View0 *)arg0)->v90 + 1);
}
