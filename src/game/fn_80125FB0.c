#include "game.h"

void OSReport(const char *, ...);

/* 128 levels, rising from -904 to 0. */
extern s32 lbl_8023B870[];

/* Converts a level to a volume from 0 to 127: the index of the first entry that is not below it. */
s32 fn_80125FB0(s32 level) {
    s32 i;

    if (level <= -904) {
        return 0;
    }
    for (i = 1; i < 128; i++) {
        if (level <= lbl_8023B870[i]) {
            return i;
        }
    }
    OSReport("SND Volume Error !!\n");
    return -1;
}
