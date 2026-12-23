#include "game.h"

void fn_8012A78C(s32);
void fn_8019C228(s32);
void fn_8019CD98(s32);

typedef struct View0 { u8 pad0[0x8C]; s32 v8C; u8 pad90[0x6F0]; s32 v780; s32 v784; s32 v788; } View0;
typedef struct View1 { u8 pad0[0x788]; s32 v788; } View1;
typedef struct View2 { u8 pad0[0x784]; s32 v784; } View2;
typedef struct View3 { u8 pad0[0xC84]; s32 vC84; s32 vC88; } View3;
typedef struct View4 { u8 pad0[0x788]; s32 v788; } View4;
void fn_8019C7CC(void *arg0) {
    s16 var_r31;
    s32 temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;

    if (arg0 != NULL) {
        temp_r9 = ((View0 *)arg0)->v8C & 1;
        if (temp_r9 != 0) {
            if ((s32) ((View0 *)arg0)->v780 != 0) {
                fn_8019CD98(((View0 *)arg0)->v780);
            }
            var_r31 = 0;
            do {
                fn_8012A78C(arg0 + ((var_r31 * 4) + 0x848));
                var_r31 += 1;
            } while (var_r31 <= 0xF);
            temp_r9_2 = ((View0 *)arg0)->v784;
            if (temp_r9_2 != NULL) {
                ((View1 *)temp_r9_2)->v788 = (void *) ((View0 *)arg0)->v788;
            }
            temp_r9_3 = ((View0 *)arg0)->v788;
            if (temp_r9_3 != NULL) {
                ((View2 *)temp_r9_3)->v784 = (void *) ((View0 *)arg0)->v784;
            }
            if (arg0 == (void *) ((View3 *)lbl_803381B0)->vC84) {
                ((View3 *)lbl_803381B0)->vC84 = (void *) ((View0 *)arg0)->v784;
            }
            ((View0 *)arg0)->v788 = NULL;
            ((View0 *)arg0)->v784 = (void *) ((View3 *)lbl_803381B0)->vC88;
            temp_r9_4 = ((View3 *)lbl_803381B0)->vC88;
            if (temp_r9_4 != NULL) {
                ((View4 *)temp_r9_4)->v788 = arg0;
            }
            ((View3 *)lbl_803381B0)->vC88 = arg0;
            fn_8019C228(arg0);
        }
    }
}
