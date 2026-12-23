#include "game.h"
void PSMTXMultVec(void *, void *, void *);
s32 fn_80189E50(s32, void *);
void fn_8013BB4C(void *object) {
    f32 delta[3];
    memset(delta, 0, sizeof(delta));
    *(f32 *)((u8 *)*(void **)((u8 *)object + 0x250) + 0x184) += *(f32 *)((u8 *)object + 0x7B8);
    *(f32 *)((u8 *)*(void **)((u8 *)object + 0x250) + 0x188) += *(f32 *)((u8 *)object + 0x7BC);
    *(f32 *)((u8 *)*(void **)((u8 *)object + 0x250) + 0x18C) -= *(f32 *)((u8 *)object + 0x7C0);
    PSMTXMultVec(*(void **)((u8 *)object + 0x250), (u8 *)object + 0x60, delta);
    if (fn_80189E50(0, delta)) *(u8 *)((u8 *)object + 0x91) = 2;
    if (fn_80189E50(1, delta)) *(u8 *)((u8 *)object + 0x92) = 1;
}
