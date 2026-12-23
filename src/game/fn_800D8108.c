#include "game.h"

void DCStoreRangeNoSync(s32 *, s32);
void *fn_800E2DF8(s32, s32);
void memcpy();

void *fn_800D8108(void) {
    s32 temp_r28;
    s32 temp_r29;
    void *temp_r31;
    void *temp_r3;
    void *temp_r9;

    temp_r31 = (*(s32 *)((u8 *)lbl_803381B0 + 0xC90));
    temp_r9 = temp_r31 + 0x14;
    temp_r29 = (*(s32 *)((u8 *)temp_r31 + 0x4)) * 0x1C;
    (*(s32 *)((u8 *)temp_r31 + 0x8)) = temp_r9;
    temp_r28 = temp_r29 + ((*(s32 *)((u8 *)temp_r31 + 0xC)) * 0x10);
    temp_r3 = fn_800E2DF8(0x400, (temp_r28 + 0x27) & 0xFFFFFFE0);
    if (temp_r3 != NULL) {
        *(s32 *)(*(s32 *)((u8 *)temp_r3 + 0xC)) = (*(s32 *)((u8 *)temp_r31 + 0x4));
        memcpy((*(s32 *)((u8 *)temp_r3 + 0xC)) + 4, (*(s32 *)((u8 *)temp_r31 + 0x8)), temp_r29);
        (*(s32 *)((u8 *)((*(s32 *)((u8 *)temp_r3 + 0xC)) + temp_r29) + 0x4)) = (s32) (*(s32 *)((u8 *)temp_r31 + 0xC));
        memcpy((*(s32 *)((u8 *)temp_r3 + 0xC)) + temp_r29 + 8, (*(s32 *)((u8 *)temp_r31 + 0x10)), (*(s32 *)((u8 *)temp_r31 + 0xC)) * 0x10);
        DCStoreRangeNoSync((*(s32 *)((u8 *)temp_r3 + 0xC)), temp_r28 + 8);
    }
    return temp_r3;
}
