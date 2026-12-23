#include "game.h"

s32 fn_80124870(void *);
s32 fn_80124934();
void fn_801249BC(void *);
void fn_80124DD8(void *);

void fn_8012453C(void *arg0) {
    if ((fn_80124934() == 0) && (fn_80124870(arg0) == 0)) {
        if ((s32) (*(u16 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0xC8)) + 0x146)) == 0) {
            fn_801249BC(arg0);
            return;
        }
        fn_80124DD8(arg0);
    }
}
