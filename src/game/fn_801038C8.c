#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x268 - 0x93];
    GameVec3 offset268;
    u8 pad274[0x2D4 - 0x274];
    f32 referenceY;
    u8 pad2D8[0x796 - 0x2D8];
    u8 value796;
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x830 - 0x7F4];
    u8 state830;
    u8 pad831[0x10D2 - 0x831];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[0x10D8 - 0x10D6];
    f32 value10D8;
    u8 pad10DC[0x10FC - 0x10DC];
    u16 value10FC;
    u16 value10FE;
    u8 pad1100[0x28A0 - 0x1100];
    f32 value28A0;
    u16 value28A4;
    u8 count28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    u16 value28F6;
} Player;

typedef struct GameWork {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0xA80 - 0xA7C];
    u32 flagsA80;
    u8 padA84[0x52484 - 0xA84];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void *fn_80129D10(s32, s32);

/*
 * State handler. State 0 resets a run of fields and clears one bit in each of two flag words of the work area. State 1
 * picks the next state with fn_800FE8C0 or fn_800FE8D8 when fn_800E36CC returns nonzero, and raises value7EC.
 */
void fn_801038C8(Player *e)
{
    f32 time = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x47, 0, 0x10, 2);
        fn_80129D10(0, 0x17);
        fn_800FE634(e, 0);
        e->state7E7 = 0;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->value10FC = 0;
        e->state830 = 0;
        e->value10FE = 0;
        e->value10D2 = 0;
        e->value10D4 = 0;
        e->value10D8 = 0.0f;
        e->value28F6 = 1;
        e->value28A4 = 0;
        e->value28A0 = 1.0f;
        e->count28A6 = 0;
        e->value28A7 = 0;
        lbl_803381B0->flagsA78 &= ~0x40000000;
        lbl_803381B0->flagsA80 &= ~0x10000000;
        e->flags7A8 &= ~0x10;
        e->value796 = 0;
        e->state830 = 0;
        e->value7EC = 0.0f;
        e->state92++;
    case 1:
        if (e->transform.position.y > e->referenceY + 20.0f) {
            if (e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
        }
        if (fn_800E36CC(e) != 0) {
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (e->value7EC > 0.0f) {
            e->value7EC += time * 1.4f;
        } else {
            e->value7EC += time * 0.7f;
        }
        break;
    }
}
