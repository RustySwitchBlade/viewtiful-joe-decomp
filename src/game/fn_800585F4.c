#include "game.h"
extern const f32 lbl_801FAB5C[];
void *fn_800C503C(int a, int b, u32 c, int d);
void fn_800FE8C0(GameEntity *e, int a, int b);

void fn_800585F4(GameEntity *e) {
    switch (e->state92) {
    case 0:
        e->state830 = 0x10;
        fn_800C503C(0x124, 0, e->value84, 0);
        e->state92 = 1;
        /* fall through */
    case 1: {
        u32 raw;
        u32 z;
        __asm__("" : "=r"(raw) : "0"((u32)e->state830));
        z = (u8)raw;
        if (z != 0) {
            e->state830 = raw - 1;
        } else {
            e->state830 = z;
            e->transform.position.y = e->referenceY + lbl_801FAB5C[0];
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
    }
}
