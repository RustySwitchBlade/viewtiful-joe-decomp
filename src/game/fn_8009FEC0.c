#include "game.h"
typedef struct {
    u8 pad[0x52508];
    s16 b[16];
    s16 a[16];
    s32 c[16];
    s16 count;
} FEC0Work;
void fn_8009FEC0(s16 value0, s16 value1, s32 value2) {
    FEC0Work *g = (FEC0Work *)lbl_803381B0;
    *(u32 *)((u8 *)g + 0xA70) |= 0x88;
    if (g->count > 15) return;
    g->a[g->count] = value0;
    g->b[g->count] = value1;
    g->c[g->count] = value2;
    g->count++;
}
