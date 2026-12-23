#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 count9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 timerA4;
    f32 timerA8;
    u8 padAC[0x2D4 - 0xAC];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795;
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x10D2 - 0x7F4];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[0x10E4 - 0x10D6];
    u8 value10E4;
    u8 pad10E5[0x10FC - 0x10E5];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0x52484 - 0x161];
    f32 value52484;
} GameWork;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

/* The 0x38-byte table fn_800DD9A0 takes. */
typedef struct Table {
    u32 words0[10];
    u32 flags28;
    u32 words2C[3];
} Table;

typedef struct LinkedEntity {
    u8 pad0[0x250];
    u32 link250;
} LinkedEntity;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;
extern const Table lbl_80226EC0;

void fn_800DD9A0(Player *, const Table *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
f32 fn_800E9F74(f32, int);
void fn_800EA618(void *, Player *, int);
LinkedEntity *fn_800F47C8(f32, int, int, int, int, int, f32, f32, f32, int, u8);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
s32 fn_80104FE0(Player *);
void *fn_80129D10(s32, s32);

/*
 * State machine on state92. State 0 sets angle2EC from the held buttons, if any of 0x30003 is held, and records that
 * in state93. State 2 starts value7EC at 17.0f + 5.04f. State 3 runs until value7EC is 0 or less and passes a copy of
 * lbl_80226EC0 to fn_800DD9A0 at most 12 times. States 4 to 7 turn the entity towards angle2EC. The exits go through
 * fn_800FE8C0/fn_800FE8D8.
 */
void fn_80104020(Player *e)
{
    f32 dt = lbl_803381B0->value52484;
    f32 step = dt * e->value1100;
    LinkedEntity *other;
    int id;

    if (e->state92 <= 4) {
        e->transform.rotation.y = e->angle2EC;
    }
    switch (e->state92) {
    case 0:
        if (lbl_8026E940.held & 0x30003) {
            fn_800E348C(e, 0x32, 0, 0, 3);
            if (lbl_8026E940.held & 0x10001) {
                e->transform.rotation.y = e->angle2EC = 3.1415927f;
            } else {
                e->transform.rotation.y = e->angle2EC = 0.0f;
            }
            e->state93 = 1;
        } else {
            fn_800E348C(e, 0x2F, 0, 0, 3);
            e->state93 = 0;
        }
        fn_80129D10(0, 2);
        e->value10FC = 0;
        e->value10FE = 0;
        e->value10D2 = 0;
        e->value10D4 = 0;
        e->value796 = 0;
        if (lbl_803381B0->value160 == 6) {
            id = 0xF9;
        } else if (lbl_803381B0->value160 == 7) {
            id = 7;
        } else if (lbl_803381B0->value160 == 8) {
            id = 3;
        } else {
            id = 9;
        }
        other = fn_800F47C8(0.0f, -1, 7, id, 0, 0xFF, 0.0f, -100.0f, 0.0f, 0x202, e->group794);
        if (other != NULL) {
            fn_800EA618(&other->link250, e, 1);
        }
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_80129D10(0, 0x3A);
        if (e->state93 != 0) {
            fn_800E348C(e, 0x33, 0, 5, 2);
            e->flags7E8 |= 1;
        } else {
            fn_800E348C(e, 0x30, 0, 5, 2);
            e->flags7E8 &= ~1;
        }
        e->value7EC = 17.0f;
        e->value7EC += 5.04f;
        e->state7E7 = 1;
        e->timerA4 = 6.5f;
        e->timerA8 = 0.0f;
        e->count9C = 0;
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            fn_80129D10(0, 0x3A);
        }
        if (e->value7EC <= 0.0f) {
            e->state92++;
        }
        if (e->timerA4 > 0.0f && e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        if (e->flags7E8 & 1) {
            fn_800FE808(e, e->value7EC * step, e->angle2EC);
        }
        if (e->timerA4 >= 0.0f) {
            e->timerA4 = fn_800E9F74(e->timerA4 - dt, 2);
        }
        e->timerA8 += dt;
        if (e->timerA8 >= 2.0f && e->count9C < 12) {
            Table table = lbl_80226EC0;

            if (e->count9C > 10) {
                table.flags28 |= 0x800;
            }
            fn_800DD9A0(e, &table);
            e->timerA8 = 0.0f;
            e->count9C++;
        }
        if (e->value10E4 == 0) {
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    case 4:
        if (e->state93 != 0) {
            fn_800E348C(e, 0x34, 0, 0, 3);
        } else {
            fn_800E348C(e, 0x31, 0, 0, 3);
        }
        e->speed7F0 = 0.0f;
        e->state92++;
    case 5:
    case 6:
    case 7:
        if (e->state92 == 6) {
            fn_800E348C(e, 5, 0, 0, 4);
            e->state92 = 7;
        } else if (fn_800E36CC(e) != 0 && e->state92 == 5) {
            e->state92 = 6;
        }
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->angle2EC);
        if (fn_80104FE0(e) == 0) {
            if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
                fn_80129D10(0, 0x5A);
                fn_800FE8C0(e, 1, 1);
            } else if (e->state92 == 5) {
                e->value7EC = step * 1.8f;
            } else {
                e->value7EC += step * 1.4f;
            }
        }
        break;
    }
}
