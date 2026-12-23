#include "game.h"
s32 fn_8019CAC0(s32);
void fn_8011B2FC(s32 *p) {
    s32 i;
    for (i = 0; i < 15; i++) {
        if (p[i] != 0) {
            fn_8019CAC0(p[i]);
            p[i] = 0;
        }
    }
}
