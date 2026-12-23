#include "game.h"
extern u8 lbl_8023AFCC[];
u8* fn_8011B87C(int v) {
    u8* table = lbl_8023AFCC;
    int i;
    for (i = 0; i < 0x2D; i++) {
        if (v == *(s8*)(table + i * 8)) return table + i * 8;
    }
    return 0;
}
