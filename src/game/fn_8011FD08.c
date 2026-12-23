#include "types.h"

typedef struct FxSlot {
    u16 flags;
    s16 bus;
    s16 type;
    u8 pad6[0x6A8 - 6];
} FxSlot;

extern FxSlot lbl_802D9664[];

/* Clears both slots, then sets each one's bus to its index. */
void fn_8011FD08(void) {
    FxSlot *slot;
    u8 *p;
    u32 i, j;

    for (i = 0; i < 2; i++) {
        slot = &lbl_802D9664[i];
        p = (u8 *)slot;
        for (j = 0; j < sizeof(FxSlot); j++) {
            *p++ = 0;
        }
        slot->bus = i;
        slot->type = 0;
    }
}
