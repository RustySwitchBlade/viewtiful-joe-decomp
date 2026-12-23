#include "game.h"

void fn_800F1E14(void *arg0) {
    void *temp_r11;
    void *temp_r9;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x73) {
        (*(u16 *)((u8 *)arg0 + 0x9E)) = 1;
    } else {
        (*(u16 *)((u8 *)arg0 + 0xA0)) = 1;
    }
    *(GameVec3 *)((u8 *)arg0 + 0x7AC) = *(GameVec3 *)((u8 *)arg0 + 0x60);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    (*(u8 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x304)) + 0x5)) = 1;
}
