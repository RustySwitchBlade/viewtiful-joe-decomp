#include "game.h"

typedef struct Swing {
    u8 pad0[0x70];
    f32 angle;          /* 0x70 */
    u8 pad74[0x92 - 0x74];
    u8 state;           /* 0x92 */
    u8 step;            /* 0x93 */
    u8 pad94;
    u8 kind;            /* 0x95 */
    u8 pad96[0xA8 - 0x96];
    f32 limit;          /* 0xA8 */
    u8 padAC[0x26C - 0xAC];
    f32 speed;          /* 0x26C */
    u8 pad270[0x304 - 0x270];
    u32 *flags;         /* 0x304 */
    u8 pad308[0xA14 - 0x308];
    s32 flagsA14;       /* 0xA14 */
} Swing;

void fn_8007467C(Swing *e) {
    f32 speed;
    f32 angle;

    switch (e->step) {
    case 0:
        speed = e->speed;
        angle = e->angle - speed * 3.1415927f / 180.0f;
        e->angle = angle;
        if (angle < -e->limit * 3.1415927f / 180.0f) {
            e->step++;
            e->speed = speed * 0.125f;
            if (e->kind == 5 || e->flagsA14 < 0) {
                if (e->flags != NULL) {
                    *e->flags &= ~0x04000000;
                }
                e->step = 0;
                e->state = 5;
            }
        }
        break;
    case 1:
        if (e->limit != 0.0f) {
            e->speed -= 0.01f;
        }
        {
            f32 next = e->speed - 0.01f;
            e->speed = next;
            e->angle += next * 3.1415927f / 180.0f;
            if (next < 0.0f) {
                if (e->flags != NULL) {
                    *e->flags &= ~0x04000000;
                }
                e->state = 6;
                e->step = 0;
            }
        }
        break;
    }
}
