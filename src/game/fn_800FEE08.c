#include "game.h"

typedef struct {
    u8 pad0[0x70];
    f32 rotY;
    u8 pad74[0x8C - 0x74];
    u32 flags8C;
    u8 pad90[2];
    u8 state92;
    u8 pad93[0x2EC - 0x93];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x10E4 - 0x797];
    u8 value10E4;
    u8 pad10E5[0x10FC - 0x10E5];
    s16 value10FC;
    s16 value10FE;
    f32 value1100;
} Player;

typedef struct {
    u8 pad0[0x160];
    u8 value160;
    u8 pad161[0x5244E - 0x161];
    u8 value5244E;
    u8 pad5244F[0x52484 - 0x5244F];
    f32 value52484;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
void fn_8010F614(Player *, s32, s32, s32);

/* Turns rotY toward angle2EC, wraps it to one turn, then steps the state machine in state92. */
void fn_800FEE08(Player *p)
{
    f32 speed = GW->value52484 * p->value1100;

    p->flags8C |= 0x800;
    p->rotY += fn_800E93E8(p->rotY, p->angle2EC, speed * 0.41887903f);
    while (p->rotY >= 3.1415927f) {
        p->rotY -= 6.2831855f;
    }
    while (p->rotY <= -3.1415927f) {
        p->rotY += 6.2831855f;
    }
    switch (p->state92) {
    case 0:
        if (p->value10E4 == 0) {
            fn_8010F614(p, 0, 1, 0);
            fn_800E348C(p, 0x37, 0, 1, 3);
            p->state92 = 2;
        } else if (GW->value5244E > 1) {
            fn_8010F614(p, 0, 0, 0);
            if (GW->value160 == 7) {
                fn_800E348C(p, 0x51, 0, 0, 3);
            } else {
                fn_800E348C(p, 0x51, 0, 1, 3);
            }
            p->state92 = 3;
        } else {
            fn_8010F614(p, 0, 0, 0);
            fn_800E348C(p, 0, 0, 1, 3);
            p->state92 = 1;
        }
        p->value10FC = 0;
        p->value10FE = 0;
        p->value796 = 0;
        fn_800E36CC(p);
        break;
    case 1:
        fn_800E36CC(p);
        if (p->value10E4 == 0) {
            p->state92 = 0;
        }
        if (GW->value5244E > 1) {
            p->state92 = 0;
        }
        break;
    case 2:
        fn_800E36CC(p);
        if (p->value10E4 != 0) {
            p->state92 = 0;
        }
        if (GW->value5244E > 1) {
            p->state92 = 0;
        }
        break;
    case 3:
        fn_800E36CC(p);
        if (GW->value5244E <= 1) {
            p->state92 = 0;
        }
        break;
    }
}
