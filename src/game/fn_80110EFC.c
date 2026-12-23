#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x184 - 0x93];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 angle194;
    u8 pad198[0x2D4 - 0x198];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7B4 - 0x7AC];
    f32 value7B4;
    GameVec3 target7B8;
    u8 pad7C4[0x7E7 - 0x7C4];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x820 - 0x7F4];
    GameVec3 target820;
    u8 pad82C[0x830 - 0x82C];
    u8 state830;
    u8 pad831[0x10FC - 0x831];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
    u8 pad1104[0x111A - 0x1104];
    s16 value111A;
    s16 value111C;
} Player;

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_80111244(Player *, f32 distance, f32 angle);
void fn_801118C4(void);
s32 fn_80129D10(s32, s32);

/* A state machine on state92, called by fn_80110140. After every step it turns angle194 towards angle2EC and moves
   position184 along angle2EC by value7B4, which rises to 0. Returns 1 once state 5 has finished, else 0. */
s32 fn_80110EFC(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    switch (e->state92) {
    case 0:
        fn_80129D10(0, 0xC4);
        e->flags7A8 &= ~0x20;
        fn_800E348C(e, 0x45, 0, 4, 1);
        if (e->position184.z >= e->target820.z) {
            e->angle2EC = 3.1415927f;
        } else {
            e->angle2EC = 0.0f;
        }
        e->flags7E8 = 0x80000100;
        e->state7E7 = 1;
        e->value7EC = 13.0f;
        e->speed7F0 = 0.0f;
        e->value10FE = e->value10FC = 0;
        e->state830 = 0x80;
        e->flags8C &= ~0xA000;
        e->value7B4 = -12.0f;
        e->target7B8 = e->position184;
        e->state92++;
    case 1:
        e->value7EC += step * 0.9f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x46, 0, 4, 1);
        e->state92++;
    case 3:
        fn_800E36CC(e);
        if ((e->position184.y <= e->target7B8.y || e->position184.y <= e->referenceY) && e->state7E7 == 0) {
            e->state92++;
        }
        break;
    case 4:
        fn_80129D10(0, 0x4B);
        fn_800E348C(e, 0x38, 0, 4, 1);
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            fn_801118C4();
            fn_80129D10(0, 0xBE);
            e->value111A = 180;
            e->value111C = 0;
            e->flags7A8 |= 0x10000010;
            return 1;
        }
        break;
    }
    e->angle194 += fn_800E93E8(e->angle194, e->angle2EC, step * 1.2566371f);
    while (e->angle194 >= 3.1415927f) {
        e->angle194 -= 6.2831855f;
    }
    while (e->angle194 <= -3.1415927f) {
        e->angle194 += 6.2831855f;
    }
    e->value7B4 += step * 0.2f;
    if (e->value7B4 > 0.0f) {
        e->value7B4 = 0.0f;
    }
    fn_80111244(e, e->value7B4 * step, e->angle2EC);
    return 0;
}
