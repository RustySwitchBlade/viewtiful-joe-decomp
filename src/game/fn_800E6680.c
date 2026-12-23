#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_80223B20[];
extern u8 lbl_80223C00[];
extern u8 lbl_80223C04[];
extern u8 lbl_80223DC4[];
void fn_800E7168(void *e, int a, int b, int c, void *d, void *f, int g, void *h, f32 x, f32 y, void *i, s32 j, int k);

void fn_800E6680(u8 *entity)
{
    if (AT(f32, entity, 0x78) > 1.0f) {
        fn_800E7168(entity, 9, 9, 4, lbl_80223B20, lbl_80223C00, 0, lbl_80223C04, 21.0f, -16.0f, lbl_80223DC4,
                    AT(s32, entity, 0x250), 2);
    } else {
        fn_800E7168(entity, 9, 9, 4, lbl_80223B20, lbl_80223C00, 8, lbl_80223C04, 21.0f, -16.0f, lbl_80223DC4,
                    AT(s32, entity, 0x250), 2);
    }
}
