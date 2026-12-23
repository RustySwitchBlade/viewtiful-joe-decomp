#include "game.h"
void fn_800CCE00(void *arg0) {
    u8 *work = (u8 *)arg0 + 0x114;
    s16 index = *(s16 *)(work + 0x2C);
    u8 *table = *(u8 **)((u8 *)lbl_803381B0 + 0x30);
    u8 *entry = table + index * 288;
    s16 value = *(s16 *)(entry + 0xB4);
    s16 result = (s16)((value % 1000));
    result = (s16)(result / 100);
    if (*(s16 *)(work + 0x26) == result)
        return;
    if (*(u8 *)((u8 *)arg0 + 0xA7) == 0)
        *(u8 *)((u8 *)arg0 + 0xA7) = 1;
}
