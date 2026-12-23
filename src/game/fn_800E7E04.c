#include "movie.h"

int fn_800E8AF4(MovieReader* reader, void* destination, u32 length);

int fn_800E7E04(MovieHandle* handle) {
    u8* h = (u8*)handle;
    register MovieReader* reader __asm__("r9") = handle->decoder;
    void* buffer = h + 0x50;
    if (*(u16*)(h + 0x6A) != 0) {
        return 1;
    }
    if (fn_800E8AF4(reader, buffer, 0x14) == 0) {
        return 0;
    }
    *(u16*)(h + 0x66) = *(u16*)(h + 0x68);
    return 1;
}
