#include "dolphin/types.h"

/* The startup code's pad check (0x800032B4), the one piece of it that comes out of a C compiler; the rest is
   src/libsn/crt0_start.s and crt0_registers.s. The SDK's __start.c has it as __check_pad3. */

#define PAD3_BUTTONS (*(u16*)0x800030E4) /* the fourth controller's buttons, left in low memory */
#define RESET_COMBINATION 0x0EEF

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);

/* Restarts the game (loads it from the disc again) when the combination is held on the fourth controller. */
#pragma scheduling off
__declspec(section ".init") void fn_800032B4(void) {
    if ((PAD3_BUTTONS & RESET_COMBINATION) == RESET_COMBINATION) {
        OSResetSystem(0, 0, FALSE);
    }
}
#pragma scheduling reset
