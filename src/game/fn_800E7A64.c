#include "movie.h"

void fn_800E8AA4(MovieReader* reader);
int fn_800E8AF4(MovieReader* reader, void* destination, u32 length);
void fn_800E7ADC(MovieHandle* handle);
void fn_800E7BE8(MovieHandle* handle);
void fn_800E8C98(MovieReader* reader);

int fn_800E7A64(MovieHandle* handle) {
    MovieReader* reader = handle->decoder;
    u8* header = (u8*)handle + 0xC;
    fn_800E8AA4(reader);
    if (fn_800E8AF4(reader, header, 0x44)) {
        fn_800E7ADC(handle);
        fn_800E7BE8(handle);
        fn_800E8C98(reader);
        handle->state = 1;
        return 1;
    }
    return 0;
}
