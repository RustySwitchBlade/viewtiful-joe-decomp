#include "game.h"

typedef struct View0 { u8 pad0[0x28]; s32 v28; u8 pad2C[0xC]; s32 v38; u8 pad3C[0x10]; f32 v4C; f32 v50; f32 v54; } View0;
typedef struct View1 { u8 pad0[0x250]; s32 v250; u8 pad254[0x8]; f32 v25C; f32 v260; f32 v264; u8 pad268[0x53C]; s32 v7A4; } View1;
typedef struct View2 { f32 v0; f32 v4; f32 v8; } View2;
typedef struct View3 { u8 pad0[0x25C]; f32 v25C; f32 v260; f32 v264; } View3;
void fn_800FE8EC(void *arg0, void *arg1) {
    register void *temp_r0 asm("r0");
    register void *var_r9 asm("r9");

    var_r9 = ((View0 *)arg0)->v28;
    if (((View0 *)arg0)->v38 & 0x10000) {
        temp_r0 = ((View1 *)var_r9)->v7A4;
        if (temp_r0 != NULL) {
            ((View2 *)arg1)->v0 = (f32) ((View3 *)temp_r0)->v25C;
            ((View2 *)arg1)->v4 = (f32) ((View3 *)temp_r0)->v260;
            ((View2 *)arg1)->v8 = (f32) ((View3 *)temp_r0)->v264;
            return;
        }
    }
    ((View2 *)arg1)->v0 = (f32) ((View0 *)arg0)->v4C;
    ((View2 *)arg1)->v4 = (f32) ((View0 *)arg0)->v50;
    ((View2 *)arg1)->v8 = (f32) ((View0 *)arg0)->v54;
    if (var_r9 != NULL) {
        do {
            ((View2 *)arg1)->v0 = (f32) ((View1 *)var_r9)->v25C;
            ((View2 *)arg1)->v4 = (f32) ((View1 *)var_r9)->v260;
            ((View2 *)arg1)->v8 = (f32) ((View1 *)var_r9)->v264;
            var_r9 = ((View1 *)var_r9)->v250;
        } while (var_r9 != NULL);
    }
}
