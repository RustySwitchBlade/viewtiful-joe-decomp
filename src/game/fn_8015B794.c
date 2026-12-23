#include "game.h"

void fn_8015B7CC();
void fn_8015BA88();

void fn_8015B794(void) {
    if (!((*(s32 *)((u8 *)lbl_803381B0 + 0x124)) & 8)) {
        fn_8015B7CC();
        return;
    }
    fn_8015BA88();
}
