#include "game.h"

void fn_8019D208(s32);
void memset();

void fn_8019D378(void *arg0) {
    s32 temp_r28;
    s32 temp_r29;
    u16 temp_r27;

    temp_r29 = (*(s32 *)((u8 *)arg0 + 0x784));
    temp_r28 = (*(s32 *)((u8 *)arg0 + 0x788));
    temp_r27 = (*(u16 *)((u8 *)arg0 + 0x98));
    memset(arg0, 0, 0xA88);
    (*(s32 *)((u8 *)arg0 + 0x784)) = temp_r29;
    (*(s32 *)((u8 *)arg0 + 0x788)) = temp_r28;
    (*(u16 *)((u8 *)arg0 + 0x98)) = temp_r27;
    (*(u8 *)((u8 *)arg0 + 0x97)) = 4;
    (*(s32 *)((u8 *)arg0 + 0x10C)) = (void *) (arg0 + 0x888);
    (*(s32 *)((u8 *)arg0 + 0x110)) = 0x10;
    fn_8019D208(arg0);
}
