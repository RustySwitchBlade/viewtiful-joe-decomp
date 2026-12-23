#include "types.h"

/* Writes 0xCC00601E to the data address breakpoint register (DABR, special-purpose register 1013).
   The value goes through a volatile local, which gives the store to the stack and the reload.
   Returning it is what makes the compiler reload it into r3 (a void function gets r9);
   no caller uses the result. */
u32 fn_801B3AD4(void)
{
    volatile u32 slot = 0xCC00601E;
    u32 value = slot;

    /* Neither instruction can be written in C: a move to a special-purpose register, and isync. */
    __asm__ volatile("mtspr 1013,%0\n\tisync" : : "r"(value));
    return value;
}
