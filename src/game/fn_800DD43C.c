#include "game.h"

s32 fn_800DDBAC(s32, s32, void **, s16 *);
void memset(void *, s32, s32);

void fn_800DD43C(void) {
    Game *game = lbl_803381B0;
    s16 count0;
    s16 count1;
    void *buf0;
    void *buf1;
    u8 flag;

    if (*((u8 *)game + 0x1F00) != 0) {
        *((u8 *)game + 0x1F00) = 0;
    } else {
        *((u8 *)game + 0x1F00) = 1;
    }
    fn_800DDBAC(0, 0, &buf0, &count0);
    fn_800DDBAC(1, 0, &buf1, &count1);
    memset(buf0, 0, count0 * 0x60);
    memset(buf1, 0, count1 * 0x60);
}
