#include "game.h"
extern const f32 lbl_801FAB84[];
extern u8 lbl_80217B30[];
extern u8 lbl_80217B68[];
void fn_800DD9A0(GameEntity *, void *);
void fn_800FE8C0(GameEntity *, int, int);

void fn_80058B78(GameEntity *e) {
    *(u32 *)((u8 *)e + 0x8C) = (*(u32 *)((u8 *)e + 0x8C) & 0xFFFF68FB) | 0x00100000;
    *(f32 *)((u8 *)e + 0x2E8) = lbl_801FAB84[0];
    fn_800DD9A0(e, lbl_80217B30);
    fn_800DD9A0(e, lbl_80217B68);
    *(s16 *)((u8 *)e + 0xFAC) = 200;
    *(u32 *)((u8 *)e + 0x17C) &= 0xFBFFFFFF;
    fn_800FE8C0(e, 1, 1);
}
