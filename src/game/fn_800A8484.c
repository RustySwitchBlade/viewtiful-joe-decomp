#include "game.h"

void fn_800A8484(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 0) {
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) {
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFCF);
        }
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x9000);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    }
}
