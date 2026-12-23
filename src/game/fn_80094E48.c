#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);

typedef struct View0 { u8 pad0[0x90]; u8 v90; u8 pad91[0xD7]; s32 v168; u8 pad16C[0x15E]; u16 v2CA; u8 pad2CC[0xCE0]; u16 vFAC; } View0;
typedef struct View1 { u8 pad0[0x5AC]; s32 v5AC; } View1;
typedef struct View2 { u8 pad0[0xC]; s32 vC; } View2;
void fn_80094E48(void *arg0) {
    void *temp_r9;

    ((View0 *)arg0)->vFAC = 0x3E8;
    ((View0 *)arg0)->v2CA = 2;
    temp_r9 = ((View1 *)lbl_803381B0)->v5AC;
    ((View0 *)arg0)->v168 = (s32) ((View2 *)temp_r9)->vC;
    fn_800E348C(arg0, 0x5B, 0, 1, 0);
    ((View0 *)arg0)->v90 = (u8) (((View0 *)arg0)->v90 + 1);
}
