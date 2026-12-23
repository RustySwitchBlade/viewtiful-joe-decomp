#include "game.h"

void fn_8019C05C(void *);

void fn_8019C1A8(void *arg0) {
    void *temp_r30;
    void *var_r30;

    var_r30 = arg0;
    if (var_r30 != NULL) {
        do {
            temp_r30 = (*(s32 *)((u8 *)var_r30 + 0xC));
            fn_8019C05C(var_r30);
            var_r30 = temp_r30;
        } while (var_r30 != NULL);
    }
}
