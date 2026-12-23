#include "game.h"

void fn_800DAD44();
void fn_800DAF24();
void fn_800DF928();

void fn_800DAB60(void) {
    fn_800DF928();
    fn_800DAD44();
    if (!(lbl_803381B0->flagsA70 & 0x08000000) && !(lbl_803381B0->flagsA78 & 0x01000000)) {
        fn_800DAF24();
    }
}
