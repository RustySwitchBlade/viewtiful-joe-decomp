#include "game.h"
int fn_80121F00(void);
void fn_801220D0(void* e) {
    if (fn_80121F00() == 1) {
        *(u8*)((u8*)e + 0x78) = *(u8*)((u8*)e + 0x77);
    } else {
        *(u8*)((u8*)e + 0x78) = 0x7F;
    }
}
