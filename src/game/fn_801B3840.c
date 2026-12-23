#include "types.h"

extern volatile u32 lbl_8024AFD0;
extern s32 lbl_80316B18;
void fn_801B353C(void);
void fn_801B3768(void);

/* Returns 0 when lbl_8024AFD0 is 0. Otherwise calls fn_801B3768 (value 5) or fn_801B353C
   (any other value) and returns lbl_80316B18. */
s32 fn_801B3840(void)
{
    if (lbl_8024AFD0 == 0) {
        return 0;
    }
    if (lbl_8024AFD0 == 5) {
        fn_801B3768();
    } else {
        fn_801B353C();
    }
    return lbl_80316B18;
}
