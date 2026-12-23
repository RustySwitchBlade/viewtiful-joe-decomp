#include "game.h"

void fn_800E2288(void);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void fn_801A9BEC(s32, s32, s32, s32);
extern void *lbl_80338248;

typedef struct View0 { u8 pad0[0xC4]; s32 vC4; u8 padC8[0x4]; u8 vCC; } View0;
void fn_801AA610(void) {
    void *held;
    held = lbl_80338248;
    ((View0 *)held)->vC4 = (void *) (lbl_80338248 + 0x21A0);
    ((View0 *)held)->vCC = 0x40;
    fn_801A9BEC(4, lbl_80338248 + 0x4C, 0x805C8000, 0);
    fn_801A94E0();
    fn_801A9614(3, -1, 1, 0, 1, 0x10);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
    fn_800E2288();
}
