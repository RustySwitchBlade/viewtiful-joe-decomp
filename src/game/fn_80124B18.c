#include "game.h"

typedef void (*ARQCallback)(u32 request);
typedef struct ARQRequest ARQRequest;
void ARQPostRequest(ARQRequest *task, u32 owner, u32 type, u32 priority, u32 source, u32 destination,
                    u32 length, ARQCallback callback);
#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80124CEC(u32 request);

void fn_80124B18(u8 *s)
{
    u8 n = AT(u8, s, 0x9D);
    u8 *src;
    s32 off;

    if (n != 0 && AT(u8, s, 0x9C) == 0 && (AT(u8, s, 0x9B) != 1 || AT(u8, s, 0x96) == 0)) {
        AT(u8, s, 0x9D) = n - 1;
        src = AT(u8 *, s, 0x14);
        src += AT(s8, s, 0x9A) * AT(s32, s, 0x68);
        off = AT(s8, s, 0x9E) * AT(s32, s, 0x60);
        if (AT(u32, s, 0x1C) & 1) {
            ARQPostRequest((ARQRequest *)(s + 0x10C), 0, 0, 1, (u32)src, AT(u32, s, 0x6C) + off,
                           AT(u32, s, 0x60), NULL);
            ARQPostRequest((ARQRequest *)(s + 0x12C), 0, 0, 1, (u32)(src + 0x2000), AT(u32, s, 0x70) + off,
                           AT(u32, s, 0x60), fn_80124CEC);
        } else {
            ARQPostRequest((ARQRequest *)(s + 0x10C), 0, 0, 1, (u32)src, AT(u32, s, 0x6C) + off,
                           AT(u32, s, 0x60), fn_80124CEC);
        }
        AT(u8, s, 0x9C) = 1;
        if (AT(u8, s, 0x9E) == 0) {
            AT(u16, s, 0xBC) = src[0];
            if (!(AT(u32, s, 0x1C) & 2)) {
                AT(u16, s, 0xBE) = src[0x2000];
            }
        }
    }
}
