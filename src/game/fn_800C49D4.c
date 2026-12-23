#include "game.h"

extern void fn_800C4AE4(GameEntity *, u16, u8);
extern s32 fn_8019D630(void);

void fn_800C49D4(GameEntity *e) {
    s32 random;
    u8 phase;
    s32 range;
    fn_800C4AE4(e, *(u16 *)((u8 *)e + 0x222), *(u8 *)((u8 *)e + 0x10A));
    phase = *(u8 *)((u8 *)e + 0x24D);
    *(u8 *)((u8 *)e + 0xD7) = phase;
    random = fn_8019D630();
    range = (s32)*(u8 *)((u8 *)e + 0x24E) + 1;
    phase = *(u8 *)((u8 *)e + 0xD7);
    *(u8 *)((u8 *)e + 0xD7) = phase + random % range;
}
