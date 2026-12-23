#include "game.h"

extern volatile s32 lbl_802630A0[]; /* the first 0x20 bytes of the file fn_8000AD18.c is reading */

s32 fn_8000A99C(const char *path, void *buffer, s32 address, u32 flags);

/* Reads a file of up to two parts: the first goes to buffer, the second to address in ARAM. Marks both sizes, words 2
   and 4 of the header, as not known yet. Waits for the end unless async is 1. */
s32 fn_8000ACA4(const char *path, void *buffer, s32 address, s32 async)
{
    u32 flags = async == 1 ? 0x8001 : 0x8101;

    lbl_802630A0[2] = lbl_802630A0[4] = -1;
    return fn_8000A99C(path, buffer, address, flags);
}
