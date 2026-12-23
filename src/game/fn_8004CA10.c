#include "game.h"

extern void (*lbl_8021708C[])(GameEntity *);

void fn_8004CA10(GameEntity *e) {
    lbl_8021708C[e->state91](e);

    if (e->valueFAC <= 0xF9) {
        e->index9B8 = 2;
    } else if (e->valueFAC <= 0x299) {
        e->index9B8 = 1;
    } else {
        e->index9B8 = 0;
    }
}
