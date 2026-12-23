#include "movie.h"

int MovieIsActive(void) {
    int i = 0;
    MovieSlot* slot = lbl_80337674->slots;
    for (i = 0; i < 1; i++, slot++) {
        if (slot->flags & 1) {
            return 1;
        }
    }
    return 0;
}
