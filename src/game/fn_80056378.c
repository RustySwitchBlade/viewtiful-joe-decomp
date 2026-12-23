#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
void fn_80129D10(s32, s32);
extern f32 lbl_801FA948[];

void fn_80056378(void *arg0) {
    void *temp_r3;

    fn_80129D10(0, 0x46);
    if ((void *) (*(s32 *)((u8 *)arg0 + 0x834)) == NULL) {
        temp_r3 = fn_800C503C(0x105, 3, (*(s32 *)((u8 *)arg0 + 0x84)), 0);
        (*(s32 *)((u8 *)arg0 + 0x834)) = temp_r3;
        if (temp_r3 != NULL) {
            (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) lbl_801FA948[0];
        }
    }
}
