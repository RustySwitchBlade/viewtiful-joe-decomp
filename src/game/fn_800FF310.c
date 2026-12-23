#include "game.h"
#include "game_entity.h"
#include "game_math.h"

typedef struct {
    u8 pad0[0x28];
    f32 value28;
} Sub;

typedef struct {
    u8 pad0[0x70];
    f32 rotY;
    u8 pad74[0x8C - 0x74];
    u32 flags8C;
    u8 pad90[2];
    u8 state92;
    u8 pad93;
    u8 state94;
    u8 pad95[0xCC - 0x95];
    Sub subCC;
    u8 padF8[0x2EC - 0xF8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x10FC - 0x797];
    s16 value10FC;
    s16 value10FE;
    f32 value1100;
    u8 pad1104[0x28A0 - 0x1104];
    f32 value28A0;
} Player;

typedef struct {
    u8 pad0[0xF4];
    s32 flagsF4;
    u8 padF8[0xAA4 - 0xF8];
    u32 flagsAA4;
    u8 padAA8[0x52484 - 0xAA8];
    f32 value52484;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

typedef struct {
    u8 pad0[4];
    u8 triggerLeft;
    u8 triggerRight;
    u8 pad6[0x14 - 0x6];
    u32 held;
    u32 pressed;
} PadState;
extern PadState lbl_8026E940;

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FE808(Player *, f32, f32);
f32 fn_800E93E8(f32, f32, f32);
void fn_8010F614(Player *, s32, s32, s32);

void fn_800FF310(Player *p)
{
    f32 speed;
    u32 i;

    speed = GW->value52484 * p->value1100 * p->value28A0;
    p->flags8C |= 0x800;
    if (p->value1100 < 1.0f) {
        speed *= 0.9f;
    }
    p->rotY += fn_800E93E8(p->rotY, p->angle2EC, speed * 0.41887903f);
    while (p->rotY >= 3.1415927f) {
        p->rotY -= 6.2831855f;
    }
    while (p->rotY <= -3.1415927f) {
        p->rotY += 6.2831855f;
    }
    if (p->state92 == 0) {
        if (GW->flagsAA4 & 0x08000000) {
            fn_800E348C(p, 3, 0, 1, 2);
        } else {
            fn_800E348C(p, 2, 0, 1, 4);
        }
        fn_8010F614(p, 0, 0, 0);
        p->value10FC = 0;
        p->value10FE = 0;
        p->value796 = 0;
        p->state92 = 1;
    }
    if (GW->flagsAA4 & 0x04000000) {
        fn_800E348C(p, 3, 0, 1, 2);
    } else if (GW->flagsAA4 & 0x02000000) {
        fn_800E348C(p, 2, 0, 1, 2);
    }
    fn_800E36CC(p);
    if (p->state94 == 4) {
        Sub *s = &p->subCC;
        if (GW->flagsAA4 & 0x08000000) {
            fn_800FE808(p, speed * 3.5f, p->rotY);
        } else if ((s->value28 >= 0.0f && s->value28 <= 19.0f)
            || (s->value28 >= 30.0f && s->value28 <= 50.0f)) {
            fn_800FE808(p, speed * 3.5f, p->rotY);
        }
    } else {
        fn_800FE808(p, speed * 4.5f, p->rotY);
    }
    if ((GW->flagsAA4 & 0x40000000) && (GW->flagsF4 & 1)) {
        if (lbl_8026E940.triggerRight > 0x50 || (lbl_8026E940.held & 0x20)) {
            for (i = 0; i < 3; i++) {
                fn_800E36CC(p);
            }
            fn_800FE808(p, speed * 4.5f * 3.0f, p->rotY);
        }
    } else if (p->state94 == 6) {
        fn_800E36CC(p);
        fn_800FE808(p, speed * 4.5f, p->rotY);
    }
}
