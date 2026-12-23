#include "types.h"

/* Returns -1. Its one caller, at 0x801B2590, loads r3-r8 before the call and
 * stores the result; nothing in this function reads those registers. */
s32 fn_801B327C(void) {
    return -1;
}
