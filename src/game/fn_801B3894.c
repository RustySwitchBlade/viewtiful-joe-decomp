#include "types.h"

extern volatile s32 lbl_8024AFDC;
void fn_801B336C(void);
void fn_801B36C0(void);

/* Dispatches on its argument: 1 calls fn_801B336C, 2 and 4 count in lbl_8024AFDC, 5 calls
   fn_801B36C0, and everything else does nothing. */
void fn_801B3894(u32 kind)
{
    switch (kind) {
    case 1:
        fn_801B336C();
        break;
    case 2:
    case 4:
        lbl_8024AFDC++;
        break;
    case 3:
        /* Empty, but a case of its own: the original's compare tree has a node for 3. */
        break;
    case 5:
        fn_801B36C0();
        break;
    }
}
