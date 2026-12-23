#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Listener {
    u16 active;
    u8 pad2[2];
    s32 id;
    u8 pad8[2];
    u8 type;
    u8 padB[0x14 - 0xB];
    void *target;
    u8 pad18[0x20 - 0x18];
} Listener;

extern Listener lbl_802DB7B4[0x40];
extern void (*lbl_8023B824[])(void *, void *, s32);

void fn_80121018(u8 *message)
{
    s32 i;
    for (i = 0; i <= 0x3F; i++) {
        Listener *listener = &lbl_802DB7B4[i];
        void *target;
        if (listener->active != 0 && listener->id == AT(s32, message, 0xC) && listener->type == 1
            && (target = listener->target) != 0) {
            s32 j;
            u16 bit = 2;
            for (j = 1; j <= 8; j++) {
                if (AT(u16, message, 0x14) & bit) lbl_8023B824[j](target, message, bit);
                bit <<= 1;
            }
        }
    }
}
