#include "game.h"

void fn_80098A30(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
}
