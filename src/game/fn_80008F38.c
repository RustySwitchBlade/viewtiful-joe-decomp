#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { u32 w[0x100]; } Block400;

extern u8 *lbl_80338100;
u32 fn_80009080(void *, u32);
int printf(const char *, ...);

s32 fn_80008F38(s32 slot)
{
    u8 *buf = AT(u8 *, lbl_80338100, 0x58);
    u8 *s = buf + (slot << 10);
    u32 sum;

    sum = AT(u32, s, 0x2808);
    AT(u32, s, 0x2808) = 0;
    if (fn_80009080(buf + ((slot << 10) + 0x2800), 0x400) == sum) {
        AT(u32, s, 0x2808) = sum;
        return 1;
    }
    sum = AT(u32, s, 0x5408);
    AT(u32, s, 0x5408) = 0;
    if (fn_80009080(buf + ((slot << 10) + 0x5400), 0x400) == sum) {
        AT(u32, s, 0x5408) = sum;
        AT(Block400, s, 0x2800) = AT(Block400, s, 0x5400);
        printf("single %d:shadow_backup!\n", slot);
        return 1;
    }
    return 0;
}
