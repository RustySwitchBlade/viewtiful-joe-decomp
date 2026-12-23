#include "types.h"

void fn_801B3AB4(void);
void fn_801B3AD4(void);

/* Calls fn_801B3AB4, writes 0 to 0xCC006008 and 1 to 0xCC00601C, then calls fn_801B3AD4. */
void fn_801B3B80(void)
{
    fn_801B3AB4();
    *(volatile u32 *)0xCC006008 = 0;
    *(volatile u32 *)0xCC00601C = 1;
    fn_801B3AD4();
}
