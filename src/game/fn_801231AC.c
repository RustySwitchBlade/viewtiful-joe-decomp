#include "game.h"

void fn_80123254(s32, s32);
void fn_801236EC(s32, s32);
void fn_801238A0(s32, s32);
void *fn_80126350(s32, s32);

void fn_801231AC(void *arg0, void *arg1) {
    s32 temp_r9;
    void *temp_r28;
    void *temp_r3;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x56)) == 0) {
        fn_80123254(arg0, arg1);
        return;
    }
    temp_r28 = arg1 + 0x31AA;
    temp_r9 = (*(s32 *)((u8 *)arg1 + 0x3174)) + 3;
    (*(s32 *)((u8 *)arg1 + 0x3174)) = temp_r9;
    temp_r3 = fn_80126350(arg1, (s8) *(u8 *)((u8 *)temp_r28 + (*(u8 *)((u8 *)arg0 + 0x59))));
    if (temp_r3 != NULL) {
        (*(s8 *)((u8 *)temp_r3 + 0x1C)) = (u8) *(u8 *)((u8 *)temp_r28 + (*(u8 *)((u8 *)arg0 + 0x59)));
        fn_801236EC(arg0, arg1);
        (*(u8 *)((u8 *)temp_r3 + 0x1D)) = (u8) (*(u8 *)((u8 *)arg1 + 0x3));
        (*(u8 *)((u8 *)temp_r3 + 0x1E)) = (u8) (*(u8 *)((u8 *)arg0 + 0x59));
        (*(u8 *)((u8 *)temp_r3 + 0x1F)) = (u8) (*(u8 *)((u8 *)arg0 + 0x55));
        fn_801238A0(arg0, arg1);
    }
}
