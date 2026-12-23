#include "game.h"

s32 fn_800DDBAC(s32 arg0, void *object, s16 *count, void **records);
s32 fn_800DE5C4(void *arg1, u32 arg0, void *arg2, void *arg3, void *arg4);

s32 fn_8018A114(void *object, s32 index) {
    s16 count;
    void *records;
    u8 *record;
    s32 result;
    fn_800DDBAC(7, 0, &records, &count);
    record = (u8 *)records + index * 0x60;
    if ((*(u32 *)record & 1) == 0) {
        result = 0;
        goto done;
    }
    result = (u8)fn_800DE5C4(object, *(u32 *)(record + 0x2C),
                              record + 4, record + 0x10, record + 0x1C);
done:
    return result;
}
