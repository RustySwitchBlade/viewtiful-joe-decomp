#include "game.h"

extern void *fn_80007034(void *, s32, s32);
extern void *fn_800D8108(void);
extern void *lbl_8026E910[];

typedef struct D7F10Data {
    u8 pad0[4];
    s32 count;
    volatile u8 * volatile records;
    u8 padC[4];
    void *input;
} D7F10Data;

void fn_800D804C(s32 index) {
    D7F10Data *data;
    s32 i;
    void *result;

    data = *(D7F10Data **)((u8 *)lbl_803381B0 + 0xC90);
    data->records = (u8 *)data + 0x14;
    for (i = 0; i < data->count; i = (s16)(i + 1)) {
        data->records[i * 0x1C + 0x15] = 0;
        data->records[i * 0x1C + 0x14] = 0;
    }
    data->records[0xD8] = 1;
    data->records[0xD9] = 1;
    data->records[0x1B9] = 1;
    fn_80007034(data->input, 0x10, 7);
    result = fn_800D8108();
    lbl_8026E910[index] = result;
}
