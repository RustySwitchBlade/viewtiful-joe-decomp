#include "types.h"

extern u8 lbl_80316B60[0x20];
extern s32 lbl_80316B80;
extern s32 lbl_80316B84;
extern s32 lbl_80316B88;
void fn_801B3AF8(s32 value);
void fn_801B3B80(void);

/* Rounds the argument up to a multiple of 32 and compares it with lbl_80316B88.
   Equal: clears lbl_80316B80, adds the rounded size to lbl_80316B84 and passes the address
   of lbl_80316B60 to fn_801B3AF8. Otherwise: sets lbl_80316B84 to -1 and lbl_80316B80 to
   0x31100 and calls fn_801B3B80. */
void fn_801B3BC4(s32 size)
{
    size = (size + 31) & ~31;
    if (size == lbl_80316B88) {
        lbl_80316B80 = 0;
        lbl_80316B84 += size;
        fn_801B3AF8((s32)lbl_80316B60);
    } else {
        lbl_80316B84 = -1;
        lbl_80316B80 = 0x31100;
        fn_801B3B80();
    }
}
