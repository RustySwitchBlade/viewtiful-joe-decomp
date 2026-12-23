#include "game.h"

s32 fn_8019D630();

u16 fn_8019D66C(void) {
    s32 temp_r30;

    temp_r30 = (fn_8019D630() << 8) & 0xFF00;
    return (u16) (temp_r30 | fn_8019D630());
}
