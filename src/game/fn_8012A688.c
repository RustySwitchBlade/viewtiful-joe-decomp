#include "game.h"
s32 fn_801206C8(void);
s32 fn_8012A0C4(u16, s32);
s32 fn_80129E1C(void *, s32, s32);
void fn_8012A688(s32 *out, s32 value, void *object, s32 arg3, s32 flags) {
    register s32 current __asm__("r3") = *out;
    if ((current == 0 || fn_801206C8() == 0) &&
        (!(flags & 0x40) || fn_8012A0C4((u16)*(s8 *)((u8 *)object + 0x795), value) == 0)) {
        *out = fn_80129E1C(object, value, arg3);
    }
}
