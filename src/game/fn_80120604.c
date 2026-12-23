#include "game.h"

void *fn_801268AC(void);

s32 fn_80120604(s32 arg0, s16 arg1, s8 arg2) {
    void *temp_r3;

    temp_r3 = fn_801268AC();
    if (temp_r3 == NULL) {
        return 1;
    }
    (*(u8 *)((u8 *)temp_r3 + 0x4)) = 3;
    (*(u16 *)((u8 *)temp_r3 + 0x0)) = 1;
    (*(u16 *)((u8 *)temp_r3 + 0x6)) = 1;
    (*(s32 *)((u8 *)temp_r3 + 0xC)) = arg0;
    (*(u16 *)((u8 *)temp_r3 + 0x14)) = arg1;
    if (arg1 == 2) {
        (*(u8 *)((u8 *)temp_r3 + 0x1B)) = arg2;
    }
    if (arg1 == 4) {
        (*(u8 *)((u8 *)temp_r3 + 0x1C)) = arg2;
    }
    if (arg1 == 8) {
        (*(u8 *)((u8 *)temp_r3 + 0x1D)) = arg2;
    }
    if (arg1 == 0x10) {
        (*(u8 *)((u8 *)temp_r3 + 0x1E)) = arg2;
    }
    if (arg1 == 0x20) {
        (*(u8 *)((u8 *)temp_r3 + 0x1F)) = arg2;
    }
    if (arg1 == 0x40) {
        (*(u8 *)((u8 *)temp_r3 + 0x20)) = arg2;
    }
    if (arg1 == 0x80) {
        (*(u16 *)((u8 *)temp_r3 + 0x22)) = (s16) arg2;
    }
    if (arg1 == 0x100) {
        (*(u16 *)((u8 *)temp_r3 + 0x24)) = (s16) arg2;
    }
    return 0;
}
