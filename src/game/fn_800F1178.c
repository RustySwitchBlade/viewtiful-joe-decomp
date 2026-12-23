#include "game.h"

typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x24]; s32 v8C; u8 v90; u8 pad91[0x4]; u8 v95; u8 pad96[0xE2]; s32 v178; u8 pad17C[0xFB]; u8 v277; u8 pad278[0x50]; u16 v2C8; } View0;
typedef struct View1 { u8 pad0[0x52424]; f32 v52424; } View1;
void fn_800F1178(void *arg0) {
    if ((s32) ((View0 *)arg0)->v95 == 1) {
        ((View0 *)arg0)->v277 = 0xC0;
        ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x10);
        ((View1 *)lbl_803381B0)->v52424 = (f32) ((View0 *)arg0)->v64;
        ((View0 *)arg0)->v2C8 = 0x414;
        ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x40);
        ((View0 *)arg0)->v178 = (s32) (((View0 *)arg0)->v178 | 1);
    }
    ((View0 *)arg0)->v90 = (u8) (((View0 *)arg0)->v90 + 1);
}
