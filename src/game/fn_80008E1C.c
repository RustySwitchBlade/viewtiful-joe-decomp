#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { u32 w[0x100]; } Block400;

extern u8 *lbl_80338100;
void DCInvalidateRange(void *, u32);
u32 fn_80009080(void *, u32);
int printf(const char *, ...);

s32 fn_80008E1C(void)
{
    u8 *buf;
    u32 sum;

    DCInvalidateRange(AT(u8 *, lbl_80338100, 0x58), 0x8000);
    buf = AT(u8 *, lbl_80338100, 0x58);
    sum = AT(u32, buf, 0x2400);
    AT(u32, buf, 0x2400) = 0;
    if (fn_80009080(buf + 0x2400, 0x400) == sum) {
        AT(u32, buf, 0x2400) = sum;
        return 1;
    }
    sum = AT(u32, buf, 0x5000);
    AT(u32, buf, 0x5000) = 0;
    if (fn_80009080(buf + 0x5000, 0x400) == sum) {
        AT(u32, buf, 0x5000) = sum;
        AT(Block400, buf, 0x2400) = AT(Block400, buf, 0x5000);
        printf("common:shadow_backup!\n");
        return 1;
    }
    return 0;
}
