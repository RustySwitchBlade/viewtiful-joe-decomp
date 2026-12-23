#include "game.h"

extern u8 lbl_80261D80[];
void fn_8000B3CC(void);
void fn_800E32FC(s32, void (*)(void));
void fn_8000B8B8(void);

void fn_8000B650(void) {
    u8 *state = lbl_80261D80;
    u8 *object;

    if (*(u32 *)(state + 0x10) == 0) {
        object = *(u8 **)(state + 0x14);
        if (object != 0) {
            *(u8 **)(state + 0x10) = object;
            *(u32 *)(state + 0x14) = *(u32 *)(object + 0x48);
            fn_800E32FC(1, fn_8000B3CC);
        }
    }
    fn_8000B8B8();
}
