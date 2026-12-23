#include "types.h"

extern s32 lbl_8024AFE0;
extern u8 lbl_80316B90;
extern u8 lbl_80316B91;

void fn_801B3AB4(void);
void fn_801B3AD4(void);

/* Returns 0 unless lbl_8024AFE0 holds -0x8000. Otherwise command 0 or 1 is stored in
   lbl_80316B91; command 2 clears lbl_80316B90 and calls fn_801B3AB4; command 3 sets
   lbl_80316B90 and calls fn_801B3AD4. The result is lbl_80316B90 << 8 | lbl_80316B91,
   with the top bit set after command 2 or 3. */
u32 fn_801B4028(s32 command) {
    u32 result = 0;

    if (lbl_8024AFE0 != -0x8000) return 0;
    switch (command) {
    case 0:
        lbl_80316B91 = 0;
        break;
    case 1:
        lbl_80316B91 = 1;
        break;
    case 2:
        lbl_80316B90 = 0;
        fn_801B3AB4();
        result = 0x80000000;
        break;
    case 3:
        lbl_80316B90 = 1;
        fn_801B3AD4();
        result = 0x80000000;
        break;
    }
    return result | (lbl_80316B90 << 8) | lbl_80316B91;
}
