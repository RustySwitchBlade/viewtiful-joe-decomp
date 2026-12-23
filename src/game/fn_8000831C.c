#include "game.h"

void fn_80008264(s32, s32);
extern void *lbl_80338100;

typedef struct View0 { u8 pad0[0x3]; u8 v3; u8 pad4[0xC]; s32 v10; u8 pad14[0x20]; s32 v34; } View0;
s32 fn_8000831C(void) {
    ((View0 *)lbl_80338100)->v34 = 1;
    ((View0 *)lbl_80338100)->v10 = 0;
    ((View0 *)lbl_80338100)->v3 = 0;
    fn_80008264(3, 0);
    __asm__ volatile("" ::: "memory");
    return 0;
}
