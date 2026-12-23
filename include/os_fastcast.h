#ifndef OS_FASTCAST_H
#define OS_FASTCAST_H

#include "types.h"

/*
 * Two inline helpers of the Dolphin SDK, for the game's compiler. The SDK itself writes them in assembly
 * (OSInitFastCast is also in dolphin/os/OS.h, in the syntax of the SDK's own compiler).
 *
 * They put assembly into game code, which this project otherwise avoids. No version of
 * ProDG has an instruction pattern that writes a GQR. Its -mfast-cast option does use psq_st for float-to-u8
 * conversions, but only into a stack slot of its own, never through a pointer, and the functions around the only
 * user (fn_801AA158) match without that option. Use them only where the original has these exact instructions.
 */

/* Sets GQR2-5 up for fast conversions: u8, u16, s8 and s16 */
static inline void OSInitFastCast(void) {
    __asm__ volatile("li 3,4\n\t"
                     "oris 3,3,4\n\t"
                     "mtspr 914,3\n\t"
                     "li 3,5\n\t"
                     "oris 3,3,5\n\t"
                     "mtspr 915,3\n\t"
                     "li 3,6\n\t"
                     "oris 3,3,6\n\t"
                     "mtspr 916,3\n\t"
                     "li 3,7\n\t"
                     "oris 3,3,7\n\t"
                     "mtspr 917,3"
                     :
                     :
                     : "r3");
}

/* Stores *in as a u8, saturated to 0-255; needs OSInitFastCast's GQR2 */
static inline void OSf32tou8(f32* in, volatile u8* out) {
    __asm__ volatile("psq_st %0,0(%1),1,2" : : "f"(*in), "b"(out) : "memory");
}

#endif
