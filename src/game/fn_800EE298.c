#include "game.h"

void fn_800EE298(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFFB);
}
