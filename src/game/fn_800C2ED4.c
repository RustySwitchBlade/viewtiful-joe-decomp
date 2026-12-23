#include "game.h"

extern char lbl_8021F630[]; /* "0123456789ABCDEF" */
extern f64 lbl_8021F658[];  /* half a unit of the last printed digit, by precision */

/* Writes a float at out as decimal text, the part before the point padded to width (flag 1: with zeros) and the whole
   rounded to precision digits after the point. Returns the end of the text. */
char *fn_800C2ED4(char *out, f32 x, s32 width, s32 precision, s32 flags)
{
    char *digits = lbl_8021F630;
    s32 sign = 1;
    u32 length;
    s32 pad;
    s32 i;
    u32 value;

    if (x < 0.0f) {
        *out++ = '-';
        sign = -1;
        x = -x;
    }
    x += (f32)lbl_8021F658[precision];
    if (x > 100000000.0f) {
        x = 100000000.0f;
    }
    value = x;
    length = 1;
    i = 1;
    while (value / i > 9) {
        i *= 10;
        length++;
    }
    if (length < width) {
        pad = width - length;
        if (sign == -1) {
            width--;
            pad--;
            while (pad > 0) {
                *out = '-';
                if (flags & 1) {
                    out[-1] = '0';
                } else {
                    out[-1] = ' ';
                }
                out++;
                width--;
                pad--;
            }
        } else {
            while (pad > 0) {
                if (flags & 1) {
                    *out = '0';
                } else {
                    *out = ' ';
                }
                out++;
                width--;
                pad--;
            }
        }
        while (width != 0) {
            *out++ = digits[value / i % 10];
            value %= i;
            i /= 10;
            width--;
        }
    } else {
        do {
            *out++ = digits[value / i % 10];
            value %= i;
            i /= 10;
        } while (--length != 0);
    }
    if (precision != 0) {
        *out++ = '.';
        i = 10;
        do {
            value = x * (f64)i;
            *out++ = digits[value % 10];
            i *= 10;
        } while (--precision != 0);
    }
    return out;
}
