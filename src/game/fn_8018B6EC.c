#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct {
    u32 id;
    f32 x, y, z;
    u8 pad10[0x28 - 0x10];
} Spot;

extern Spot lbl_80249A44[];
u32 fn_8019D630(void);

void fn_8018B6EC(u8 *obj, s32 index)
{
    Spot *spot = &lbl_80249A44[index];
    if (AT(u32, obj, 0x790) & 0x10) {
        AT(u8, obj, 0x105E) = index;
        AT(f32, obj, 0x184) += spot->x;
        AT(f32, obj, 0x188) += spot->y;
        AT(f32, obj, 0x18C) += spot->z;
        if (index == 6) {
            if (fn_8019D630() & 1) {
                AT(f32, obj, 0x184) += 270.0f;
                AT(s16, obj, 0xA2) = 0;
                AT(f32, obj, 0x18C) += 200.0f;
            } else {
                AT(f32, obj, 0x184) += 280.0f;
                AT(s16, obj, 0xA2) = 1;
                AT(f32, obj, 0x18C) -= 200.0f;
            }
        }
    }
    AT(f32, obj, 0x2D4) = AT(f32, obj, 0x188);
}
