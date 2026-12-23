#include "types.h"

void fn_801B3AB4(void);
void fn_801B3AD4(void);

/* Calls fn_801B3AB4, writes six words to 0xCC006008..0xCC00601C (the argument goes to
   0xCC006014), then calls fn_801B3AD4. */
void fn_801B3AF8(s32 value)
{
    fn_801B3AB4();
    *(volatile u32 *)0xCC006008 = 0x12000000;
    *(volatile u32 *)0xCC00600C = 0;
    *(volatile u32 *)0xCC006010 = 0x20;
    *(volatile u32 *)0xCC006018 = 0x20;
    *(volatile u32 *)0xCC006014 = value;
    *(volatile u32 *)0xCC00601C = 3;
    fn_801B3AD4();
}
