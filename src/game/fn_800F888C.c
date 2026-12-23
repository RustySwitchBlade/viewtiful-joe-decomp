#include "game.h"

void fn_800F888C(void *arg0) {
    u16 temp_r10;

    temp_r10 = (*(u16 *)((u8 *)arg0 + 0x9C));
    (*(u8 *)((u8 *)arg0 + 0x277)) = (u8) (*(u8 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x250)) + 0x277));
    switch ((s16) temp_r10) {
    case 0:
        (*(u16 *)((u8 *)arg0 + 0x9C)) = (u16) (temp_r10 + 1);
        (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x17C)) | 0x80000000) & 0x9FFFFFFF);
        return;
    case 1:
        (*(u16 *)((u8 *)arg0 + 0x9C)) = (u16) (temp_r10 + 1);
        (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x7FFFFFFF) | 0x40000000) & 0xDFFFFFFF);
        return;
    case 2:
        (*(u16 *)((u8 *)arg0 + 0x9C)) = 0U;
        (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x3FFFFFFF) | 0x20000000);
        return;
    }
}
