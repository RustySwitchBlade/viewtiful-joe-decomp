#include "game.h"

void fn_80120FA8();
void fn_80121018();

void fn_80120F74(void *arg0) {
    if ((s32) (*(u16 *)((u8 *)arg0 + 0x6)) == 0) {
        fn_80120FA8();
        return;
    }
    fn_80121018();
}
