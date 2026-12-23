#include "game.h"

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
s32 fn_80120748(s32);
void *fn_8012658C(s32);

/* Returns -1 if fn_80120748 rejects the id, else whether fn_8012658C finds a voice in use with it. */
s32 fn_801206C8(s32 id) {
    s32 level;
    s32 result;
    void *found;
    s32 ret;

    level = OSDisableInterrupts();
    result = fn_80120748(id);
    OSRestoreInterrupts(level);
    if (result >= 0) {
        level = OSDisableInterrupts();
        found = fn_8012658C(id);
        OSRestoreInterrupts(level);
        ret = 0;
        if (found != NULL) {
            ret = 1;
        }
    } else {
        ret = -1;
    }
    return ret;
}
