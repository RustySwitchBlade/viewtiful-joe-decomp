#include "types.h"

/* fn_801B36C0 and fn_801B3768 call through lbl_8024AFD4 with lbl_80316B18. */
typedef void (*Callback)(s32);

extern volatile u32 lbl_8024AFD0;
extern Callback lbl_8024AFD4;
extern u32 lbl_80316B00;
extern u32 lbl_80316B04;
extern volatile u32 lbl_80316B10;
extern volatile u32 lbl_80316B14;
s32 fn_801B3840(void);
void fn_801B3284(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

/* Returns -1 unless arg1 and arg2 are both multiples of 32. Otherwise calls
   fn_801B3840, stores the arguments in the globals around a call of
   fn_801B3284, sets lbl_8024AFD0 to 1 and returns 0. */
s32 fn_801B33F8(u32 arg0, u32 arg1, u32 arg2, Callback arg3, u32 arg4, u32 arg5) {
    if ((arg1 & 31) == 0 && (arg2 & 31) == 0) {
        fn_801B3840();
        lbl_80316B14 = arg5;
        lbl_8024AFD4 = arg3;
        fn_801B3284(arg0, arg1, arg2, arg4);
        lbl_80316B10 = arg2;
        lbl_80316B00 = arg0;
        lbl_80316B04 = arg1;
        lbl_8024AFD0 = 1;
        return 0;
    }
    return -1;
}
