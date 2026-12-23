#include "game.h"

void memset();

void fn_800054D8(void) {
    s16 var_r31;

    var_r31 = 0;
    do {
        memset((u8 *)lbl_803381B0 + ((var_r31 * 0x44) + 0x1CBC), 0, 0x44);
        var_r31 += 1;
    } while (var_r31 <= 3);
}
