#include "types.h"

extern s32 lbl_8024AFE0;
extern s32 lbl_8024AD1C;

/* When the argument is -0x8000 (0xFFFF8000), stores it in lbl_8024AFE0 and clears
   lbl_8024AD1C. Any other argument does nothing. */
void fn_801B3F8C(s32 value) {
    if (value == -0x8000) {
        lbl_8024AFE0 = value;
        lbl_8024AD1C = 0;
    }
}
