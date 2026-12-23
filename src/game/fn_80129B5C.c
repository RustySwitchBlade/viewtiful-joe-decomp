#include "game.h"

void fn_8011FD58(s32, s32);
void fn_80129C20(void);
extern s16 lbl_802D9608[];

void fn_80129B5C(void *arg0) {
    lbl_802D9608[0] = 0;
    fn_80129C20();
    fn_8011FD58(1, 0);
}
