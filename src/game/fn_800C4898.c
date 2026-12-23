#include "game.h"

extern void fn_800C490C(void *, void *, u16, void *);

void fn_800C4898(void *base, void *arg1) {
    u8 *record = base;
    if (*(u16 *)record != 0xFFFF) {
        do {
            u16 tag = *(u16 *)record;
            void *left = (u8 *)base + *(u32 *)(record + 4);
            void *right = (u8 *)base + *(u32 *)(record + 8);
            fn_800C490C(left, right, tag, arg1);
            record += 0x10;
        } while (*(u16 *)record != 0xFFFF);
    }
}
