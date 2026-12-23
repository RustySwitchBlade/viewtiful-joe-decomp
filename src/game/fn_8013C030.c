#include "game.h"

void fn_8019C7CC(s32);

void fn_8013C030(void *arg0) {
    fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x250)));
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
}
