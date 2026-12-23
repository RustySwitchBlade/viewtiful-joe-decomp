#include "game.h"

void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetChanMatColor(s32, s32 *);
void GXSetNumChans(s32);

void fn_801A71E4(void *arg0) {
    s32 sp8;

    sp8 = (*(s32 *)((u8 *)arg0 + 0x274));
    GXSetChanMatColor(4, &sp8);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumChans(1);
}
