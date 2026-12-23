#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_8021E88C[];
s32 fn_80129D10(s32, u16);
u8 *fn_800C513C(s32, s32, void *);
void fn_800DD9A0(void *, void *);

void fn_800B7FA8(u8 *entity)
{
    switch (entity[0x92]) {
    case 0: {
        u8 *effect;
        AT(u32, entity, 0x8C) &= ~4;
        fn_80129D10(0, 0x70);
        effect = fn_800C513C(0x2FC, 1, entity + 0x19C);
        if (effect != 0) {
            AT(u32, effect, 0xD0) |= 0x2000;
            AT(f32, effect, 0x98) = 1.5f;
        }
        AT(f32, entity, 0x6C) = 1.5707963705062866f;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        fn_800DD9A0(entity, lbl_8021E88C);
        entity[0x92]++;
        break;
    case 12:
        AT(u32, entity, 0x7A8) |= 0x80000000;
        break;
    }
}
