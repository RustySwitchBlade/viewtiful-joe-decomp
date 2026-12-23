#include "game.h"

void fn_8009F65C(s32);
void fn_8012A478();
void fn_8018A344(s32, s32);

void fn_8014148C(void *arg0) {
    fn_8018A344(1, 0);
    fn_8009F65C(1);
    fn_8012A478();
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
