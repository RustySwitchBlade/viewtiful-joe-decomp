#include "game.h"

void fn_800C49D4();

typedef struct View0 { u8 pad0[0x74]; f32 v74; u8 pad78[0x2C]; u8 vA4; u8 padA5[0xF]; f32 vB4; u8 padB8[0x18]; s32 vD0; u8 padD4[0x38]; s32 v10C; } View0;
typedef struct View1 { u8 pad0[0xC8C]; s32 vC8C; } View1;
void fn_800C934C(void *arg0) {
    s32 temp_r10;

    fn_800C49D4();
    temp_r10 = ((View0 *)arg0)->vD0;
    ((View0 *)arg0)->vD0 = (s32) (temp_r10 | 0x80);
    ((View0 *)arg0)->v74 = (f32) 1.5707964f;
    ((View0 *)arg0)->vB4 = (f32) 128.0f;
    ((View0 *)arg0)->v10C = 0x01040500;
    if ((s32) (((View1 *)lbl_803381B0)->vC8C & 0xFFFF0000) == 0x02000000) {
        ((View0 *)arg0)->vD0 = (s32) (temp_r10 | 0x1080);
    }
    ((View0 *)arg0)->vA4 = 1;
}
