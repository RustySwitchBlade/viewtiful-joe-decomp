#include "game.h"
extern u8 lbl_80261D0C[];
extern void* lbl_80338100;
void* memset(void* ptr, int value, u32 size);
void CARDInit(void);
void fn_80009194(void) {
    u8* p = lbl_80261D0C;
    lbl_80338100 = p;
    memset(p, 0, 0x6C);
    CARDInit();
}
