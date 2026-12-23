#include "game.h"
#include "movie.h"

int fn_800E58E8(MovieSlot* slot, void* buffer);
int fn_800E518C(MovieSlot* slot, void* buffer);

int fn_800E5104(void* buffer) {
    int result;
    /* Preserve the observed ProDG accumulator allocation. */
    register int copied __asm__("r30") = 0;
    int count = 1;
    MovieSlot* slot = lbl_80337674->slots;
    for (count = 1; count; count--, slot++) {
        if (slot->flags & 1) {
            if (lbl_803381B4 & 0x1000) {
                result = fn_800E58E8(slot, buffer);
            } else {
                result = fn_800E518C(slot, buffer);
            }
            if (result == 0) {
                copied++;
            }
        }
    }
    return copied;
}
