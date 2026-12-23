#include "game.h"

s32 fn_80124870(void *);
s32 fn_80124934();
void fn_80124974(void *);
void fn_80124A30(void *);
void fn_80124B18(void *);
void fn_80124DD8(void *);
void fn_80125CD0(void *);

void fn_801244B0(void *arg0) {
    if ((fn_80124934() == 0) && (fn_80124870(arg0) == 0)) {
        fn_80124DD8(arg0);
        if ((*(u16 *)((u8 *)arg0 + 0x0)) & 0x8000) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x25)) == 1) {
                fn_80124974(arg0);
                return;
            }
            fn_80125CD0(arg0);
            return;
        }
        fn_80124A30(arg0);
        fn_80124B18(arg0);
    }
}
