#include "game.h"

void fn_800F8268(void *arg0) {
    void *temp_r11;
    void *temp_r9;

    *(GameVec3 *)((u8 *)arg0 + 0x7AC) = *(GameVec3 *)((u8 *)arg0 + 0x60);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
