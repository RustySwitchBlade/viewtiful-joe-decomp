#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0x2D4 - 0x93];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    u8 pad7AC[0x7B0 - 0x7AC];
    f32 startY;
    u8 pad7B4[0x7E7 - 0x7B4];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x10FC - 0x7F4];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x52484];
    f32 value52484;
} GameWork;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800DD14C(Player *, GameVec3 *, f32 *, u32 *, s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800F9D48(Player *);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
s32 fn_80104FE0(Player *);
void *fn_80129D10(s32, s32);

/*
 * State machine on state92. State 0 sets the entity up, records its y in startY and sets bit 0x40 of flags7A8. State 1
 * sets angle2EC from the held buttons, raises speed7F0 up to 4.5f while any of 0x30003 is held and passes both to
 * fn_800FE808. While bit 0x40 is set, fn_800DD14C updates referenceY; the bit is cleared once y is 70 or more under
 * startY, unless flags8C has 0x400000. The exit goes through fn_800FE8C0.
 */
void fn_80103BAC(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;
    GameVec3 offset;
    u32 value;

    e->transform.rotation.y = e->angle2EC;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 5, 0, 0, 4);
        e->startY = e->transform.position.y;
        e->flags7A8 |= 0x40;
        e->flags7E8 = 0x80000000;
        e->value7EC = -1.8f;
        e->state7E7 = 1;
        e->speed7F0 = 0.0f;
        e->value10FC = 0;
        e->value10FE = 0;
        fn_800F9D48(e);
        e->value796 = 0;
        fn_80129D10(0, 0x13);
        fn_80129D10(0, 0x5B);
        offset.x = 0.0f;
        offset.y = -70.0f;
        offset.z = 0.0f;
        fn_800DD14C(e, &offset, &e->referenceY, &value, 0);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (lbl_8026E940.held & 0x10001) {
            e->angle2EC = 3.1415927f;
        } else if (lbl_8026E940.held & 0x20002) {
            e->angle2EC = 0.0f;
        }
        if (lbl_8026E940.held & 0x30003) {
            e->speed7F0 += step * 0.42f;
        }
        if (e->speed7F0 > 4.5f) {
            e->speed7F0 = 4.5f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->angle2EC);
        if (e->flags7A8 & 0x40) {
            offset.x = 0.0f;
            offset.y = -70.0f;
            offset.z = 0.0f;
            fn_800DD14C(e, &offset, &e->referenceY, &value, 0);
        }
        if (e->startY - 70.0f >= e->transform.position.y && !(e->flags8C & 0x400000)) {
            e->flags7A8 &= ~0x40;
        }
        if (fn_80104FE0(e) == 0) {
            if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
                if (!(e->flags7A8 & 0x40)) {
                    fn_80129D10(0, 0x5A);
                    fn_800FE8C0(e, 1, 5);
                }
            } else if (e->value7EC > 0.0f) {
                e->value7EC += step * 1.4f;
            } else {
                e->value7EC += step * 0.7f;
            }
        }
        break;
    }
}
