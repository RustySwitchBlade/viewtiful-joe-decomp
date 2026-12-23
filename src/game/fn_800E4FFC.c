#include "movie.h"

void* memset(void* ptr, int value, u32 size);

void fn_800E4FFC(int index) {
    int i;
    MovieSlot* slot = lbl_80337674->slots;
    for (i = 0; i < 1; i++, slot++) {
        if (!(slot->flags & 1)) {
            memset(slot, 0, 0x18);
            slot->index = index;
            slot->flags |= 1;
            return;
        }
    }
}
