#include "types.h"

/* lbl_80316B04 is not volatile: its load sits between the load and the store of the
   volatile counter lbl_8024AFD8. lbl_8024AFD4 is read once for the test and the call. */
extern volatile s32 lbl_8024AFD0;
extern void (*lbl_8024AFD4)(s32);
extern volatile s32 lbl_8024AFD8;
extern u32 lbl_80316B04;
extern volatile s32 lbl_80316B08;
extern volatile s32 lbl_80316B0C;
extern volatile s32 lbl_80316B10;
extern volatile s32 lbl_80316B14;
extern s32 lbl_80316B18;
void fn_801B2E6C(u32 address, s32 size);

/* The handler that fn_801B3A44 installs for interrupt 0x10. It counts the call in
   lbl_8024AFD8 and writes 0x88 to 0xCC006828. While lbl_8024AFD0 is not 0 it passes the
   next piece to fn_801B2E6C: a whole block at lbl_80316B04 (0x200 bytes when lbl_8024AFD0
   is 4, else 0x400) while lbl_80316B08 counts blocks, then the remainder lbl_80316B0C.
   With nothing left it writes 0 to 0xCC006828 and moves lbl_8024AFD0 on: to 1 when
   lbl_80316B10 is not 0 (unless it is 4), to 5 when lbl_80316B14 is not 0, else to 0,
   clearing lbl_80316B18 and calling the callback lbl_8024AFD4 once with 0. */
void fn_801B3908(void)
{
    u32 address = lbl_80316B04;
    s32 size;

    lbl_8024AFD8++;
    *(volatile u32 *)0xCC006828 = 0x88;
    if (lbl_8024AFD0 == 0) {
        return;
    }
    if (lbl_80316B08 != 0) {
        if (lbl_8024AFD0 == 4) {
            lbl_80316B04 = address + 0x200;
            size = 0x200;
        } else {
            lbl_80316B04 = address + 0x400;
            size = 0x400;
        }
        lbl_80316B08--;
    } else if (lbl_80316B0C != 0) {
        size = lbl_80316B0C;
        lbl_80316B0C = 0;
    } else {
        *(volatile u32 *)0xCC006828 = 0;
        if (lbl_80316B10 != 0) {
            if (lbl_8024AFD0 != 4) {
                lbl_8024AFD0 = 1;
            }
        } else if (lbl_80316B14 != 0) {
            lbl_8024AFD0 = 5;
        } else {
            lbl_8024AFD0 = 0;
            lbl_80316B18 = 0;
            if (lbl_8024AFD4 != NULL) {
                lbl_8024AFD4(0);
                lbl_8024AFD4 = NULL;
            }
        }
        return;
    }
    fn_801B2E6C(address, size);
}
