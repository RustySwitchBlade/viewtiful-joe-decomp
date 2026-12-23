#include "types.h"

extern s32 lbl_8024AFE0;
extern s32 lbl_80316B40;
extern s32 lbl_80316B80;
extern s32 lbl_80316B84;
extern s32 lbl_80316B8C;
extern u8 lbl_80316B90;
extern u8 lbl_80316B91;

void fn_801B3AD4(void);
void fn_801B3C64(void);
void __OSSetExceptionHandler(s32 exception, void (*handler)(void));

/* When lbl_8024AFE0 holds -0x8000: resets six of this file's variables, calls
   fn_801B3AD4 and installs fn_801B3C64 as the handler of exception 2. */
void fn_801B3FAC(void) {
    if (lbl_8024AFE0 == -0x8000) {
        lbl_80316B40 = 0;
        lbl_80316B80 = 0;
        lbl_80316B84 = -1;
        lbl_80316B8C = 0;
        lbl_80316B91 = 1;
        lbl_80316B90 = 1;
        fn_801B3AD4();
        __OSSetExceptionHandler(2, fn_801B3C64);
    }
}
