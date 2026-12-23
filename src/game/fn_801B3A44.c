#include "types.h"

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32 state);
void __OSSetInterruptHandler(s32 interrupt, void *handler);
void __OSUnmaskInterrupts(u32 mask);
void fn_801B3908(void);

/* With interrupts off: installs fn_801B3908 as the handler of interrupt 0x10, unmasks
   0x8000, then sets bit 3 and clears bit 2 of 0xCC006828. */
void fn_801B3A44(void)
{
    s32 state = OSDisableInterrupts();

    __OSSetInterruptHandler(0x10, fn_801B3908);
    __OSUnmaskInterrupts(0x8000);
    *(volatile u32 *)0xCC006828 |= 8;
    *(volatile u32 *)0xCC006828 &= ~4;
    OSRestoreInterrupts(state);
}
