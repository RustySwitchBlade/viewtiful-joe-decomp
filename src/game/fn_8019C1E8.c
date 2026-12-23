#include "game.h"

void fn_8019C174(void *);

void fn_8019C1E8(void *arg0) {
    void *temp_r30;
    void *var_r30;

    var_r30 = arg0;
    if (var_r30 != NULL) {
        do {
            temp_r30 = (*(s32 *)((u8 *)var_r30 + 0x84));
            fn_8019C174(var_r30);
            var_r30 = temp_r30;
        } while (var_r30 != NULL);
    }
}
