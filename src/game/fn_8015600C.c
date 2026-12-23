#include "game.h"

void fn_8015600C(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    if (arg0 != NULL) {
        (*(f32 *)((u8 *)arg0 + 0xA4)) = farg0;
        (*(f32 *)((u8 *)arg0 + 0xA8)) = farg1;
        (*(f32 *)((u8 *)arg0 + 0xAC)) = farg2;
    }
}
