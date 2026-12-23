#include "game.h"

void fn_800E36CC();

void fn_800B575C(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0x9D2)) = 1;
    fn_800E36CC();
}
