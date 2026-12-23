#include "game.h"

void fn_800A39E0(void *);
void fn_800C53F8(void *);
void fn_801208B0(s32);
void fn_8019C5C0(void *);
void fn_801A8DA8(void *);

void fn_800A402C(void *arg0) {
    fn_801208B0((*(s32 *)((u8 *)arg0 + 0x7FC)));
    fn_800A39E0(arg0);
    fn_801A8DA8(arg0);
    fn_800C53F8(arg0);
    fn_8019C5C0(arg0);
}
