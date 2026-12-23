#include "game.h"

void memset();

void fn_80005490(s16 arg0) {
    if (arg0 <= 3U) {
        memset((u8 *)lbl_803381B0 + ((arg0 * 0x44) + 0x1CBC), 0, 0x44);
    }
}
