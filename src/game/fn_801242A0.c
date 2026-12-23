#include "game.h"

s32fn_80125A48();

s32 fn_801242A0(void) {
    s16 var_r3;
    void *temp_r3;

    temp_r3 = fn_80125A48();
    if (temp_r3 != NULL) {
        var_r3 = 1;
        if ((((*(s32 *)((u8 *)temp_r3 + 0x20)) & 0xE) | ((*(u16 *)((u8 *)temp_r3 + 0x0)) & 0x100)) == 0) {
            return 0;
        }

        return var_r3;
    }
    var_r3 = -1;
    return var_r3;
}
