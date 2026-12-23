#include "game.h"
#include "newlib_stdarg.h"

void fn_800C2770(s16, s16, s32, s8, s32);
void fn_800C2790(s32, s32, const char *, va_list);

void fn_800C2610(s16 x, s16 y, s32 c, s8 d, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    fn_800C2770(x, y, c, d, 0);
    fn_800C2790(8, 0xE, format, args);
}
