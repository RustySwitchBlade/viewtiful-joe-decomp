#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern s16 lbl_8030BAB0[][3];
extern s16 lbl_8030BAC8[][3];
u32 fn_8019D630(void);

void fn_80133FF4(void *thing)
{
    s16 i, j;
    for (i = 0; i <= 3; i++) {
        for (j = 0; j <= 2; j++) {
            lbl_8030BAB0[j][i] = (fn_8019D630() & 0x28) + 0x28;
            lbl_8030BAC8[j][i] = (fn_8019D630() & 0x28) + 0x28;
        }
    }
    AT(u8, thing, 0x90) = 1;
}
