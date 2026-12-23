#include "movie.h"

typedef void (*AudioCallback)(void);
AudioCallback AIRegisterDMACallback(AudioCallback callback);

void fn_800E5E2C(MovieSlot* slot) {
    if (slot == lbl_80337674->slots) {
        if (lbl_80337674->slots[0].flags & 2) {
            AIRegisterDMACallback(slot->previousAudioCallback);
        }
    }
}
