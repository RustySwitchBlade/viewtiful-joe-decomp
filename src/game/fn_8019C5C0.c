#include "game.h"

void fn_8012A78C(s32);
void fn_8018D4E4(s32, s32);
void fn_8019C228(s32);
void fn_8019C570(s32);

typedef struct View0 { u8 pad0[0x8C]; s32 v8C; u8 pad90[0x4]; u8 v94; u8 pad95[0x3]; u16 v98; u8 pad9A[0x6EA]; s32 v784; s32 v788; u8 pad78C[0x4]; s32 v790; } View0;
typedef struct View1 { u8 pad0[0x788]; s32 v788; } View1;
typedef struct View2 { u8 pad0[0x784]; s32 v784; } View2;
typedef struct View3 { u8 pad0[0xC78]; s32 vC78; s32 vC7C; } View3;
typedef struct View4 { u8 pad0[0x788]; s32 v788; } View4;
void fn_8019C5C0(void *arg0) {
    s16 var_r30;
    s32 temp_r8;
    void *temp_r11;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    if ((arg0 != NULL) && (((View0 *)arg0)->v8C & 1)) {
        var_r30 = 0;
        do {
            fn_8012A78C(arg0 + ((var_r30 * 4) + 0xB34));
            var_r30 += 1;
        } while (var_r30 <= 0xF);
        temp_r11 = (u8 *)lbl_803381B0 + 0xAC8;
        temp_r8 = ((((View0 *)arg0)->v94) >> 3U) & 0x1C;
        *(s32 *)((u8 *)temp_r11 + temp_r8) = *(s32 *)((u8 *)temp_r11 + temp_r8) | (0x80000000U >> ((((View0 *)arg0)->v94) & 0x1F));
        ((View0 *)arg0)->v790 = (s32) (((View0 *)arg0)->v790 & 0xF7FFFFFF);
        fn_8019C570(arg0);
        fn_8018D4E4(arg0, arg0 + 0x60);
        fn_8019C228(arg0);
        if ((s32) ((View0 *)arg0)->v98 != 0) {
            temp_r9 = ((View0 *)arg0)->v784;
            if (temp_r9 != NULL) {
                ((View1 *)temp_r9)->v788 = (void *) ((View0 *)arg0)->v788;
            }
            temp_r9_2 = ((View0 *)arg0)->v788;
            if (temp_r9_2 != NULL) {
                ((View2 *)temp_r9_2)->v784 = (void *) ((View0 *)arg0)->v784;
            }
            if (arg0 == (void *) ((View3 *)lbl_803381B0)->vC78) {
                ((View3 *)lbl_803381B0)->vC78 = (void *) ((View0 *)arg0)->v784;
            }
            ((View0 *)arg0)->v788 = NULL;
            ((View0 *)arg0)->v784 = (void *) ((View3 *)lbl_803381B0)->vC7C;
            temp_r9_3 = ((View3 *)lbl_803381B0)->vC7C;
            if (temp_r9_3 != NULL) {
                ((View4 *)temp_r9_3)->v788 = arg0;
            }
            ((View3 *)lbl_803381B0)->vC7C = arg0;
        }
    }
}
