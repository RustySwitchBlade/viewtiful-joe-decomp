#include "game.h"

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
s32 fn_8012083C(s32, s32);
void *fn_801265D4(s32, s32);

s32 fn_801207B0(s32 a, s32 b) {
    s32 level;
    s32 result;
    void *found;
    s32 ret;

    level = OSDisableInterrupts();
    result = fn_8012083C(a, b);
    OSRestoreInterrupts(level);
    if (result >= 0) {
        level = OSDisableInterrupts();
        found = fn_801265D4(a, b);
        OSRestoreInterrupts(level);
        ret = 0;
        if (found != 0) {
            ret = 1;
        }
    } else {
        ret = -1;
    }
    return ret;
}
