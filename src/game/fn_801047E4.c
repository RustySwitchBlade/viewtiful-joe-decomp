#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0xA4 - 0x94];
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
    u8 pad7F0[0x10D2 - 0x7F0];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[0x10E4 - 0x10D6];
    u8 value10E4;
    u8 pad10E5[0x10F8 - 0x10E5];
    f32 value10F8;
    u16 value10FC;
    u16 value10FE;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0x52484 - 0x161];
    f32 value52484;
} GameWork;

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
extern const Table lbl_80226EF8;

s32 fn_80005378(s32, s32, f32);
void fn_800DD9A0(Player *, const Table *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E9F74(f32, int);
void fn_800EA618(void *, Player *, int);
LinkedEntity *fn_800F47C8(f32, int, int, int, int, int, f32, f32, f32, int, u8);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void *fn_80129D10(s32, s32);

/*
 * State machine on state92. State 0 sets up the timers. State 1 passes lbl_80226EF8 to fn_800DD9A0 each time timerA4
 * reaches 2.0f, and sets value7EC to -80.0f until the entity is at or below referenceY with state7E7 clear. State 3
 * counts timerA4 up to 30.0f. The exits go through fn_800FE8C0/fn_800FE8D8.
 */
void fn_801047E4(Player *e)
{
    f32 dt = lbl_803381B0->value52484;
    LinkedEntity *other;
    int id;

    e->transform.rotation.y = e->angle2EC;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x35, 0, 0, 0);
        fn_80129D10(0, 0x2D);
        fn_80129D10(0, 0x4A);
        e->value10FC = 0;
        e->value10FE = 0;
        e->value10D2 = 0;
        e->value10D4 = 0;
        e->value796 = 0;
        e->value10F8 = e->transform.position.y;
        e->timerA4 = 10.0f;
        e->timerA8 = 30.0f;
        e->state92++;
        e->state93 = 0;
    case 1:
        fn_800E36CC(e);
        if (e->state93 == 2) {
            if (lbl_803381B0->value160 == 6) {
                id = 0xFA;
            } else if (lbl_803381B0->value160 == 7) {
                id = 0xE;
            } else if (lbl_803381B0->value160 == 8) {
                id = 4;
            } else {
                id = 0xB;
            }
            other = fn_800F47C8(0.0f, -1, 7, id, 0, 0xFF, 0.0f, -100.0f, 0.0f, 0x202, e->group794);
            if (other != NULL) {
                fn_800EA618(&other->link250, e, 1);
            }
        }
        if (++e->state93 > 2) {
            e->state93 = 3;
        }
        e->timerA4 += dt;
        if (e->timerA4 >= 2.0f) {
            fn_800DD9A0(e, &lbl_80226EF8);
            e->timerA4 = 0.0f;
        }
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
        } else {
            e->value7EC = -80.0f;
        }
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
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
    case 2:
        fn_800E348C(e, 0x36, 0, 0, 2);
        fn_80129D10(0, 0x96);
        fn_80129D10(0, 0x97);
        e->timerA4 = 0.0f;
        if (lbl_803381B0->value160 == 6) {
            id = 0xFB;
        } else if (lbl_803381B0->value160 == 7) {
            id = 0xF;
        } else if (lbl_803381B0->value160 == 8) {
            id = 5;
        } else {
            id = 0xA;
        }
        fn_800F47C8(0.0f, -1, 0x40007, id, 0, 0xFF, 0.0f, e->transform.position.y, e->transform.position.z, 0x202, 0);
        e->state92++;
    case 3:
        fn_800E36CC(e);
        if (e->timerA4 == 3.0f) {
            fn_80005378(2, (s16)e->timerA8, 20.0f);
        }
        e->timerA4 = fn_800E9F74(e->timerA4 + dt, 2);
        if (e->timerA4 >= 30.0f) {
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}
