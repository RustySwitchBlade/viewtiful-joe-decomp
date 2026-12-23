#include "game.h"

void fn_801252E4(void *);
void fn_8012532C(void *);
void fn_80125390(void *);
s32 fn_80125648();

s32 fn_80125254(void *arg0) {
    if (fn_80125648() == 1) {
        return 1;
    }
    (*(s32 *)((u8 *)arg0 + 0xA4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x74)) + 2);
    (*(s32 *)((u8 *)arg0 + 0xA8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x78)) + 2);
    if ((*(u8 *)((u8 *)arg0 + 0x27)) & 1) {
        fn_8012532C(arg0);
    } else {
        fn_801252E4(arg0);
    }
    (*(s32 *)((u8 *)arg0 + 0x7C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA4)) - (*(s32 *)((u8 *)arg0 + 0x74)));
    fn_80125390(arg0);
    return 0;
}
