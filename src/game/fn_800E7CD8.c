#include "movie.h"

int fn_800E8AA4(MovieReader* reader);
int fn_800E7E04(MovieHandle* handle);
int fn_800E7E6C(MovieHandle* handle);
int fn_800E7F68(MovieHandle* handle);
int fn_800E80D8(MovieHandle* handle);
int fn_800E8C98(MovieReader* reader);

int fn_800E7CD8(MovieHandle* handle) {
    MovieReader* reader = handle->decoder;
    u8* h = (u8*)handle;
    u32 v;

    fn_800E8AA4(reader);
    if (!fn_800E7E04(handle)) return 0;
    if (handle->flags & 4) {
        if (!fn_800E7E6C(handle)) return 0;
    } else {
        if (!fn_800E7E6C(handle)) return 0;
        if (!fn_800E7E6C(handle)) return 0;
    }
    if (!fn_800E7F68(handle)) return 0;
    if (!fn_800E80D8(handle)) return 0;

    v = *(u16*)(h + 0x6A) + 1;
    *(u16*)(h + 0x68) += 1;
    *(u16*)(h + 0x6A) = v;
    if ((s32)(u16)v == (s32)*(u32*)(h + 0x58))
        *(u16*)(h + 0x6A) = 0;
    if ((s32)*(u16*)(h + 0x68) == (s32)handle->frameCount)
        handle->state = 2;
    if ((s32)*(u16*)(h + 0x68) == 3)
        handle->flags |= 2;
    fn_800E8C98(reader);
    return handle->state == 2;
}
