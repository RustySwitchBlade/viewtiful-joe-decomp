#include "movie.h"

void* fn_800E842C(void* handle, u32* length);
void DCFlushRange(void* address, u32 length);
void AIInitDMA(void* address, u32 length);

void fn_800E5DC4(void) {
    u32 length;
    void* buffer;
    MovieSlot* slot = lbl_80337674->slots;
    if (fn_800E8564(slot->handle) != 0) {
        buffer = fn_800E842C(slot->handle, &length);
        if (buffer) {
            DCFlushRange(buffer, length);
            AIInitDMA(buffer, length);
        }
    }
}
