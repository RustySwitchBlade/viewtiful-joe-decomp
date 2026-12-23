#include "types.h"
#include "game_math.h"

/* The 0x38-byte table fn_800DD9A0 takes; fn_80108C50.c uses the same layout */
typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 flags28;
    u32 value2C;
    u32 value30;
    u32 flags34;
} HitTable;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0xF4 - 0x94];
    f32 valueF4;
    u8 padF8[0x2EC - 0xF8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795;
    u8 value796;
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    u8 pad7AC[0x7EC - 0x7AC];
    f32 value7EC;
} Player;

typedef struct LinkedEntity {
    GameTransform transform;
    GameVec3 scale78;
    u8 pad84[0x250 - 0x84];
    u32 link250;
} LinkedEntity;

typedef struct GameWork {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0x52484 - 0x161];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern HitTable lbl_80227128[];

void fn_800DD9A0(Player *, void *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800EA618(void *, Player *, int);
LinkedEntity *fn_800F47C8(f32, int, int, int, int, int, f32, f32, f32, int, u8);
int fn_800FE750(Player *, u8, u8);
void fn_800FE8C0(Player *, int, int);
void *fn_80109480(Player *, int);
void *fn_80129D10(int, int);

/*
 * State machine on state92, in three parts that each start an animation with fn_800E348C and wait for fn_800E36CC:
 * states 0-1, states 2-3 (run again each time state93 is set) and states 4-5, which leave through fn_800FE8C0.
 * During set frame ranges of the second part it passes two copies of a hit table to fn_800DD9A0, offset to either side.
 */
void fn_80109998(Player *e)
{
    HitTable hit;
    LinkedEntity *other;
    int id;

    e->value7EC = lbl_803381B0->value52484 * 1.8f;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x60, 0, 1, 2);
        e->flags7A8 |= 0x10;
        e->value796 = 0;
        e->transform.rotation.x = 0.0f;
        e->transform.rotation.y = e->angle2EC = 0.0f;
        e->transform.rotation.z = 0.0f;
        e->state92++;
        e->state93 = 0;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x61, 0, 1, 0);
        fn_80129D10(1, 0x2A);
        fn_80129D10(1, 0x2B);
        fn_80109480(e, 0);
        fn_80109480(e, 1);
        e->flags7A8 |= 0x10;
        e->value796 = 0;
        e->transform.rotation.y = e->angle2EC = 0.0f;
        e->transform.rotation.x = 0.0f;
        e->state92++;
        e->state93 = 0;
    case 3:
        if (fn_800E36CC(e) != 0) {
            if (e->state93 != 0) {
                e->state92 = 2;
            } else {
                e->state92 = 4;
            }
            break;
        }
        if (fn_800FE750(e, 1, 5) != 0 || fn_800FE750(e, 8, 0xC) != 0 || fn_800FE750(e, 0x11, 0x15) != 0) {
            if (e->value796 == 0) {
                hit = lbl_80227128[0];
                hit.offset.x = 85.0f;
                hit.offset.y = 0.0f;
                hit.offset.z = -20.0f;
                fn_800DD9A0(e, &hit);
                hit = lbl_80227128[0];
                hit.offset.x = -85.0f;
                hit.offset.y = 0.0f;
                hit.offset.z = -20.0f;
                fn_800DD9A0(e, &hit);
            }
        } else if (e->valueF4 == 5.0f || e->valueF4 == 12.0f || e->valueF4 == 21.0f) {
            e->value796 = 0;
        }
        if (e->valueF4 == 1.0f || e->valueF4 == 11.0f) {
            if (lbl_803381B0->value160 == 6) {
                id = 0xFC;
            } else if (lbl_803381B0->value160 == 7) {
                id = 0x11;
            } else if (lbl_803381B0->value160 == 8) {
                id = 6;
            } else {
                id = 0xD;
            }
            other = fn_800F47C8(0.0f, -1, 7, id, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, e->group794);
            if (other != NULL) {
                other->scale78.x = 1.6f;
                other->scale78.y = 1.6f;
                other->scale78.z = 1.6f;
                fn_800EA618(&other->link250, e, 1);
            }
        }
        break;
    case 4:
        fn_800E348C(e, 0x62, 0, 1, 2);
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            e->flags7A8 &= ~0x10;
            e->transform.rotation.x = 0.0f;
            fn_800FE8C0(e, 1, 0x17);
        }
        break;
    }
}
