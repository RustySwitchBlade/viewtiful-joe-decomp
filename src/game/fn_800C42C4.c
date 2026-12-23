#include "game.h"

typedef struct Attached {
    u8 pad0[0x8C];
    s32 parent;              /* address of a matrix, or a small number */
    u8 pad90[0xD4 - 0x90];
    u16 countD4;
} Attached;

void fn_800C4358(Attached *e);

/* Counts countD4 down by 10 * value52484 and, at 0, calls fn_800C4358. Does nothing if countD4 is 0xFFFF, or if parent
   is 0, has the low byte 0xFD, or is already the matrix at 0x1988 of the game state. */
void fn_800C42C4(Attached *e)
{
    f32 step = lbl_803381B0->value52484;

    if (e->parent == (s32)((u8 *)lbl_803381B0 + 0x1988)) return;
    if ((e->parent & 0xFF) == 0xFD || e->parent == 0) return;
    if (e->countD4 == 0xFFFF) return;
    if (e->countD4 != 0) {
        e->countD4 -= (s32)(step * 10.0f);
    } else {
        fn_800C4358(e);
    }
}
