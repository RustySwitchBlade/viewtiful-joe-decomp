#include "game.h"

void DVDClose(s32);
void fn_80125978(s32);

void fn_801245A4(void *arg0) {
    s8 temp_r0;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x96)) == 0) {
        temp_r0 = (*(u8 *)((u8 *)arg0 + 0x9C));
        if ((s8) temp_r0 == 0) {
            DVDClose(arg0 + 0xD0);
            fn_80125978(arg0);
            (*(u8 *)((u8 *)arg0 + 0xB)) = (s8) temp_r0;
            (*(u8 *)((u8 *)arg0 + 0x9)) = 5;
        }
    }
}
