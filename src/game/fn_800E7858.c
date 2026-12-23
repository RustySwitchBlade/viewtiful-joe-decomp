#include "movie.h"

void* memset(void* ptr, int value, u32 size);

MovieHandle* fn_800E7858(const char* path, MovieOpenArgs* args) {
    MovieHandle* handle;
    MovieReader* reader;
    handle = lbl_803381DC(0x140);
    if (handle) {
        memset(handle, 0, 0x140);
        reader = fn_800E858C(path, args ? args->blockSize : 0, args ? args->blockCount : 0);
        handle->decoder = reader;
        if (reader) {
            fn_800E8700(reader);
            return handle;
        }
    }
    fn_800E78F8(handle);
    return 0;
}
