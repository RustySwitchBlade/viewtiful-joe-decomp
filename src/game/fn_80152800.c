#include "game.h"

void fn_80153DAC(void);
extern u8 lbl_80240C84[];

void fn_80152800(void *arg0) {
    if ((u8) (*(u8 *)((u8 *)arg0 + 0x90)) <= 1U) {
        fn_80153DAC();
    }
    ((void (**)(void *))lbl_80240C84)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
