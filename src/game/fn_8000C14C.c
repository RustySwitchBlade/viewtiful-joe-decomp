#include "game.h"

void OSGetFontTexel(s32, s32, s32, s32, s32);
s32 memset();

void fn_8000C14C(s32 arg0, s32 arg1, s32 arg2) {
    memset(arg1, 0, 0x120);
    OSGetFontTexel(arg0, arg1, 0, 6, arg2);
}
