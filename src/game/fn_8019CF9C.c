#include "game.h"

void memset();

void fn_8019CF9C(void *arg0) {
    if (arg0 != NULL) {
        memset(arg0, 0, 0x208);
        (*(s8 *)((u8 *)arg0 + 0xCF)) = -1;
    }
}
