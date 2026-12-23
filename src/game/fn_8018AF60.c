#include "game.h"

s32 fn_8012A4B0(void);
void fn_800E2A5C(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);

s32 fn_8018AF60(void *object, u32 flags) {
    if ((flags & 4) == 0 && fn_8012A4B0() == 0) return 1;
    if (*(s32 *)((u8 *)object + 0x198) != 0) {
        fn_800E2A5C(*(s32 *)((u8 *)object + 0x198));
    }
    *(s32 *)((u8 *)object + 0x198) = 0;
    if ((flags & 8) == 0) fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
    return 0;
}
