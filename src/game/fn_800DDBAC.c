#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Bank { u8 data[0x3000]; } Bank;

typedef struct Banks {
    u8 pad0[0x1DD8];
    void *list1DD8;
    void *list1DDC;
    void *list1DE0;
    u8 pad1DE4[0x1F00 - 0x1DE4];
    u8 current;
    u8 pad1F01[3];
    Bank banks[4];
} Banks;

#define B ((Banks *)lbl_803381B0)

s32 fn_800DDBAC(s32 kind, u8 *obj, void **data, u16 *count)
{
    switch (kind) {
    case 0:
        *data = &B->banks[B->current];
        *count = 0x80;
        break;
    case 1:
        *data = &B->banks[B->current + 2];
        *count = 0x80;
        break;
    case 6:
        *data = B->list1DD8;
        *count = 0x10;
        break;
    case 7:
        *data = B->list1DDC;
        *count = 0x40;
        break;
    case 3:
        *data = obj + 0x584;
        *count = 1;
        break;
    case 4:
        *data = obj + 0x344;
        *count = 6;
        break;
    case 5:
        if (AT(u8 *, obj, 0x770) == 0) {
            return 1;
        }
        *data = AT(u8 *, obj, 0x770) + 0x60;
        *count = 0x10;
        break;
    case 8:
        *data = B->list1DE0;
        *count = 0x10;
        break;
    }
    return 0;
}
