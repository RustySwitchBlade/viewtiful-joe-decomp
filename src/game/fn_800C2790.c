#include "game.h"
#include "newlib_stdarg.h"

extern char lbl_80263680[];
extern char lbl_8021F630[]; /* "0123456789ABCDEF" */
extern char lbl_8021F641[]; /* "0123456789abcdef" */

char *fn_800C2ED4(char *, f32, s32, s32, s32);
void fn_800C3294(s32, s32, char *);

/* A small vsprintf: formats into lbl_80263680 and passes the text on to fn_800C3294 with the first two arguments.
   Conversions: s, c, d, x, X, b, f, v (four floats behind a pointer) and %%. */
void fn_800C2790(s32 x, s32 y, const char *format, va_list args)
{
    char *out;
    char *digits;
    s32 count = 0;
    s32 flags;
    s32 width;
    s32 precision;
    s32 i;
    s32 value;

    if (*format == 0) {
        return;
    }

    out = lbl_80263680;
    do {
        digits = lbl_8021F630;
        if (*format == '%') {
            count++;
            format++;
            flags = 0;
            i = 1;
            do {
                switch (*format) {
                    case '0':
                        flags |= 1;
                        format++;
                        break;
                    case '+':
                        flags |= 2;
                        format++;
                        break;
                    default:
                        i = 0;
                        break;
                }
            } while (i != 0);

            width = 0;
            while (*format >= '0' && *format <= '9') {
                width *= 10;
                width += *format++ - '0';
            }

            if (*format == '.') {
                format++;
                precision = *format++ - '0';
                if (precision > 6) {
                    precision = 6;
                }
            } else {
                precision = 2;
            }

            switch (*format++) {
                case 's':
                    value = va_arg(args, s32);
                    if (width != 0) {
                        do {
                            *out++ = (*(u8 *)value >= ' ' && *(u8 *)value <= 'z') ? *(u8 *)value : '.';
                            value++;
                        } while (--width != 0);
                    } else {
                        while (*(char *)value != 0) {
                            *out++ = *(char *)value;
                            value++;
                        }
                    }
                    break;
                case 'c':
                    value = va_arg(args, s32);
                    *out++ = value;
                    break;
                case 'd': {
                    s32 sign;
                    s32 length;
                    s32 pad;

                    value = va_arg(args, s32);
                    sign = 1;
                    if (value < 0) {
                        *out++ = '-';
                        sign = -1;
                        value = -value;
                    }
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
                                (*out)++; /* steps the character, not the pointer */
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
                    break;
                }
                case 'x':
                    digits = lbl_8021F641;
                    /* fall through */
                case 'X':
                    value = va_arg(args, u32);
                    if (width == 0) {
                        while (((u32)value >> (width++ * 4)) & ~0xF) {
                        }
                    }
                    width--;
                    do {
                        i = width * 4;
                        *out++ = digits[(u32)(value & (0xF << i)) >> i];
                    } while (width-- != 0);
                    break;
                case 'b':
                    value = va_arg(args, u32);
                    if (width == 0) {
                        while (((u32)value >> width++) & ~1) {
                        }
                    }
                    width--;
                    do {
                        *out++ = digits[((u32)value & (1 << width)) ? 1 : 0];
                        if ((width & 7) == 0) {
                            *out++ = ' ';
                        }
                    } while (width-- != 0);
                    break;
                case 'f':
                    out = fn_800C2ED4(out, va_arg(args, f64), width, precision, flags);
                    break;
                case 'v': {
                    f32 *vector = va_arg(args, f32 *);
                    for (i = 0; i < 4; i++) {
                        out = fn_800C2ED4(out, *vector++, width, precision, flags);
                        *out++ = ' ';
                    }
                    break;
                }
                case '%':
                    *out++ = '%';
                    break;
                default:
                    /* skips one argument per earlier conversion, then goes on reading at the loop counter used as an address */
                    count--;
                    for (i = 0; i < count; i++) {
                        va_arg(args, s32);
                    }
                    format = (const char *)i;
                    goto copy;
            }
        } else {
        copy:
            *out++ = *format++;
        }
    } while (*format != 0);

    *out = 0;
    fn_800C3294(x, y, lbl_80263680);
}
