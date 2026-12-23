#include "game.h"

void fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);

void fn_8015D97C(void *arg0) {
    fn_8018A344(1, 0);
    fn_80129D10(1, 0xC);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
