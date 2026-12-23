#include "game.h"

s32 fn_80124934();
void fn_80124974(void *);
void fn_801249FC(void *);
void fn_80124A30(void *);
void fn_80124B18(void *);

void fn_80124434(void *arg0) {
    if (fn_80124934() == 0) {
        if ((*(u16 *)((u8 *)arg0 + 0x0)) & 0x8000) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x25)) != 1) {
                fn_801249FC(arg0);
                goto block_4;
            }
            goto block_5;
        }
block_4:
        if ((*(s32 *)((u8 *)arg0 + 0x20)) & 8) {
block_5:
            fn_80124974(arg0);
            return;
        }
        fn_80124A30(arg0);
        fn_80124B18(arg0);
    }
}
