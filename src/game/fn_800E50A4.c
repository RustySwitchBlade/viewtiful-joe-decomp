#include "movie.h"


void fn_800E50A4(int frames) {
    MovieSlot* slot;
    int count;
    if (frames < 0) {
        frames = 30;
    }
    slot = lbl_80337674->slots;
    count = 1;
    do {
        if (slot->flags & 1) {
            fn_800E8584(slot->handle, frames);
        }
        slot++;
        count--;
    } while (count != 0);
}
