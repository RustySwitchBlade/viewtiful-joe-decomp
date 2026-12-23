#include "types.h"

extern volatile u32 lbl_8024AFD0;
extern u32 lbl_80316B04;
extern volatile u32 lbl_80316B08;
extern volatile u32 lbl_80316B0C;
extern volatile u32 lbl_80316B10;
void fn_801B2EDC(u32 address, u32 size);
void fn_801B349C(void);
void fn_801B3768(void);

/* Calls fn_801B349C first if lbl_8024AFD0 is 1, then waits for bit 0 of 0xCC006834 to clear.
   After that it passes to fn_801B2EDC, from the address in lbl_80316B04, lbl_80316B08 blocks
   of 0x400 bytes and then the lbl_80316B0C bytes that remain, and clears 0xCC006828. As long
   as lbl_80316B10 is not zero it calls fn_801B349C and does the same again. It ends in
   fn_801B3768. */
void fn_801B353C(void)
{
    if (lbl_8024AFD0 == 1) {
        fn_801B349C();
    }
    while (*(volatile u32 *)0xCC006834 & 1) {
    }
    while (lbl_80316B08--) {
        fn_801B2EDC(lbl_80316B04, 0x400);
        lbl_80316B04 += 0x400;
    }
    if (lbl_80316B0C != 0) {
        fn_801B2EDC(lbl_80316B04, lbl_80316B0C);
        lbl_80316B0C = 0;
    }
    *(volatile u32 *)0xCC006828 = 0;
    while (lbl_80316B10 != 0) {
        fn_801B349C();
        while (lbl_80316B08--) {
            fn_801B2EDC(lbl_80316B04, 0x400);
            lbl_80316B04 += 0x400;
        }
        if (lbl_80316B0C != 0) {
            fn_801B2EDC(lbl_80316B04, lbl_80316B0C);
            lbl_80316B0C = 0;
        }
        *(volatile u32 *)0xCC006828 = 0;
    }
    fn_801B3768();
}
