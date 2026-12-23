#include "game.h"

typedef struct Descriptor {
    s16 count;
    u8 *source;
} Descriptor;

extern Descriptor lbl_80213FD8[];
extern u8 *lbl_80263340[];
extern u8 lbl_80263390[][0x24];
void OSLoadFont(void *, void *);
u8 *fn_8000C14C(u8 *, u8 *, u8 *);
void DCFlushRange(void *, u32);

void fn_8000C078(void) {
    u8 *dst = (u8 *)0x804E0000;
    Descriptor *d;
    u32 i;
    u8 scratch[4];

    OSLoadFont((void *)0x808D0000, (void *)0x80960F00);
    d = lbl_80213FD8;
    for (i = 0; i <= 12; d++, i++) {
        u8 *src = d->source;
        s32 j;
        lbl_80263340[i] = dst;
        for (j = 0; j < d->count; j++) {
            src = fn_8000C14C(src, dst, scratch);
            DCFlushRange(dst, 0x120);
            dst += 0x120;
            lbl_80263390[i][j] = scratch[3];
        }
    }
}
