#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_80218BE0[];
void fn_800DD9A0(void *, void *);
void fn_80129E1C(void *, s32, s32);
void fn_800FE8C0(void *, s32, s32);

void fn_8006AB60(u8 *entity)
{
    switch (entity[0x92]) {
    case 0:
        entity[0x796] = 0;
        AT(f32, entity, 0x7EC) = -60.0f;
        entity[0x92]++;
    case 1:
        if (entity[0x796] != 0) goto retreat;
        fn_800DD9A0(entity, lbl_80218BE0);
        if (AT(f32, entity, 0x64) <= AT(f32, entity, 0x2D4) + 70.0f) {
            fn_80129E1C(entity, 0, 0);
            AT(u32, entity, 0x7A8) &= ~0x10;
            if (entity[0x95] == 2) {
            retreat:
                fn_800FE8C0(entity, 3, 0);
            } else {
                fn_800FE8C0(entity, 1, 2);
            }
        }
        break;
    }
}
