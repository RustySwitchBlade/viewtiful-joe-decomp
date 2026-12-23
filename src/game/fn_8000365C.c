#include "game.h"

void fn_8000365C(void *arg) {
    register Game *game __asm__("r29") = lbl_803381B0;
    register void *value __asm__("r28") = arg;
    register volatile u8 *state __asm__("r30") = (volatile u8 *)game + 0x1CA0;
    register u32 three __asm__("r0");
    register u32 zero __asm__("r9");

    memset(state, 0, 0x10);
    three = 3;
    zero = 0;
    *(volatile u32 *)(state + 0) = three;
    *(volatile u8 *)(state + 0xC) = (u8)zero;
    *(void * volatile *)(state + 8) = value;
    *(volatile u32 *)(state + 4) = zero;
}
