#include "game.h"

extern void *lbl_802C6184[0x38];
extern void *lbl_802C60A4[];
void fn_800A1520(void *);

void fn_800EBA14(void *object, u8 *owner)
{
    u32 i;
    void **slots;
    void *current;
    for (i = 0; i < 0x38; i++) lbl_802C6184[i] = 0;
    slots = (void **)(owner + 0x2940);
    for (i = 0; i < 5; i++) slots[i] = 0;
    current = object;
    for (i = 0; i <= 4; i++) {
        lbl_802C6184[i] = current;
        fn_800A1520(current);
        if (lbl_802C60A4[0] != 0) {
            current = lbl_802C60A4[0];
            slots[i] = current;
        }
    }
}
