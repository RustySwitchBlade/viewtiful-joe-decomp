#include "game.h"

s32 fn_80124934();
void fn_80124974(void *);
void fn_801249FC(void *);
void fn_80124A30(void *);
void fn_80124B18(void *);
void fn_80124DD8(void *);
void fn_80125904(void *);

void fn_80124604(void *arg0) {
    if (fn_80124934() == 0) {
        fn_801249FC(arg0);
        if (!((*(u16 *)((u8 *)arg0 + 0x0)) & 0x8000)) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x25)) == 2) {
                fn_80124974(arg0);
                return;
            }
            (*(u8 *)((u8 *)arg0 + 0x9)) = (u8) (*(u8 *)((u8 *)arg0 + 0xA));
            fn_80125904(arg0);
            fn_80124DD8(arg0);
            goto block_5;
        }
block_5:
        fn_80124A30(arg0);
        fn_80124B18(arg0);
    }
}
