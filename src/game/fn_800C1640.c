#include "game.h"


typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x2A]; u8 v92; u8 pad93[0x715]; s32 v7A8; u8 pad7AC[0x4]; f32 v7B0; } View0;
void fn_800C1640(void *arg0) {
    register f32 temp_f0 asm("fr0");
    register f32 temp_f13 asm("fr13");
    register u8 temp_r9 asm("r9");

    temp_r9 = ((View0 *)arg0)->v92;
    switch ((s32) temp_r9) {
    case 0:
        { register u8 next asm("r0"); next = temp_r9 + 1; ((View0 *)arg0)->v92 = next; }
        ((View0 *)arg0)->v7B0 = (f32) ((View0 *)arg0)->v64;

    case 1:
        temp_f0 = ((View0 *)arg0)->v64 - 5.0f;
        ((View0 *)arg0)->v64 = temp_f0;
        temp_f13 = ((View0 *)arg0)->v7B0 - 120.00001f;
        if ((temp_f0 <= temp_f13)) {
            ((View0 *)arg0)->v7B0 = temp_f13;
            lbl_803381B0->flagsAAC &= 0xDFFFFFFF;
            ((View0 *)arg0)->v7A8 = (s32) (((View0 *)arg0)->v7A8 | 0x80000000);
            return;
        }
        return;
    }
}
