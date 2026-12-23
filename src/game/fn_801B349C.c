#include "types.h"

extern u32 lbl_80316B04;
extern volatile u32 lbl_80316B08;
extern volatile u32 lbl_80316B0C;
s32 fn_801B289C(void);
void fn_801B3310(void);
void fn_801B2E1C(void);
void fn_801B2EDC(u32 data, u32 length);

/* Waits until fn_801B289C returns nonzero, then does what fn_801B336C does,
   with fn_801B2EDC as the last call instead of fn_801B2E6C. */
void fn_801B349C(void) {
    u32 data = lbl_80316B04;
    u32 length;

    while (fn_801B289C() == 0) {
    }
    *(volatile u32 *)0xCC003000 = 0x1000;
    fn_801B3310();
    if (lbl_80316B08 != 0) {
        length = 0x400;
        lbl_80316B04 += 0x400;
        lbl_80316B08--;
    } else {
        length = lbl_80316B0C;
        lbl_80316B0C = 0;
    }
    fn_801B2E1C();
    fn_801B2EDC(data, length);
}
