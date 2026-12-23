#include "types.h"
#include "game_math.h"

/* The 0x38-byte table fn_800DD9A0 takes; fn_8003984C.c uses the same layout */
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
    u8 pad94[0x9C - 0x94];
    s16 index9C;
    u8 pad9E[0xF4 - 0x9E];
    f32 valueF4;
    u8 padF8[0x268 - 0xF8];
    GameVec3 offset268;
    u8 pad274[0x2D4 - 0x274];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795;
    u8 value796;
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    u8 pad7F0[0x10D2 - 0x7F0];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[2];
    f32 value10D8;
    u8 pad10DC[0x1100 - 0x10DC];
    f32 value1100;
} Player;

typedef struct LinkedEntity {
    u8 pad0[0x250];
    u32 link250;
} LinkedEntity;

typedef struct GameWork {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0xAA4 - 0x161];
    u32 flagsAA4;
    u8 padAA8[0x52484 - 0xAA8];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern HitTable lbl_80227198[];
extern HitTable lbl_802271D0[];

void fn_800DD9A0(Player *, void *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800EA618(void *, Player *, int);
LinkedEntity *fn_800F47C8(f32, int, int, int, int, int, f32, f32, f32, int, u8);
int fn_800FE750(Player *, u8, u8);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F73C(Player *, int, int);
void *fn_80129D10(int, int);

/*
 * State machine on state92, in three parts that each start animations with fn_800E348C and wait for fn_800E36CC:
 * states 0-1, states 2-3 (run again each time state93 is set) and states 4-5, which leave through
 * fn_800FE8C0/fn_800FE8D8. During set frame ranges of the first two parts it passes scaled copies of two hit tables
 * to fn_800DD9A0.
 */
void fn_80108C50(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;
    HitTable hit;
    LinkedEntity *other;
    u32 i;
    int id;

    e->transform.rotation.y = e->angle2EC;
    switch (e->state92) {
    case 0:
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (e->state7E7 != 0) {
            fn_800E348C(e, 0x66, 0, 0x10, 2);
        } else {
            fn_800E348C(e, 0x63, 0, 0x10, 2);
        }
        e->flags7A8 |= 0x10;
        fn_80129D10(0, 0x2E);
        if (lbl_8026E954[0] & 0x10001) {
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        }
        e->value10D2 = 0;
        e->value10D4 = 0;
        e->value10D8 = 0.0f;
        e->value796 = 0;
        fn_8010F73C(e, 0xB, 8);
        e->index9C = 0;
        e->state93 = 0;
        e->state92++;
    case 1:
        if (fn_800FE750(e, 0xF, 0x11) != 0 && e->value796 == 0) {
            for (i = 0; i < 2; i++) {
                if (i != 0) {
                    hit = lbl_80227198[0];
                } else {
                    hit = lbl_802271D0[0];
                }
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    hit.scale.x *= 3.2f;
                    hit.scale.y *= 3.2f;
                    hit.scale.z *= 3.2f;
                } else {
                    hit.scale.x *= 2.35f;
                    hit.scale.y *= 2.35f;
                    hit.scale.z *= 2.35f;
                }
                if (e->index9C > 1) {
                    hit.flags28 |= 0x800;
                    hit.flags34 |= 0x8000;
                }
                fn_800DD9A0(e, &hit);
            }
        }
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        e->value7EC = step * 0.9f;
        break;
    case 2:
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (e->state7E7 != 0) {
            fn_800E348C(e, 0x67, 0, 0x10, 0);
        } else {
            fn_800E348C(e, 0x64, 0, 0x10, 0);
        }
        fn_80129D10(0, 0x4A);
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
            fn_800EA618(&other->link250, e, 1);
        }
        e->value796 = 0;
        e->state92++;
    case 3:
        e->value7EC = step * 0.9f;
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (fn_800FE750(e, 0, 3) != 0 || fn_800FE750(e, 0x11, 0x17) != 0) {
            if (e->value796 == 0) {
                for (i = 0; i < 2; i++) {
                    if (i != 0) {
                        hit = lbl_80227198[0];
                    } else {
                        hit = lbl_802271D0[0];
                    }
                    if (lbl_803381B0->flagsAA4 & 0x40000000) {
                        hit.scale.x *= 3.2f;
                        hit.scale.y *= 3.2f;
                        hit.scale.z *= 3.2f;
                    } else {
                        hit.scale.x *= 2.35f;
                        hit.scale.y *= 2.35f;
                        hit.scale.z *= 2.35f;
                    }
                    if (e->index9C > 1) {
                        hit.flags28 |= 0x800;
                        hit.flags34 |= 0x8000;
                    }
                    fn_800DD9A0(e, &hit);
                }
            }
        } else if (e->valueF4 == 3.0f || e->valueF4 == 11.0f || e->valueF4 == 23.0f) {
            e->value796 = 0;
            e->index9C++;
        }
        if (e->valueF4 == 17.0f) {
            fn_80129D10(0, 0x4A);
        }
        if (fn_800E36CC(e) != 0) {
            if (e->state93 != 0) {
                e->index9C = 1;
                e->state92 = 2;
                e->state93 = 0;
            } else {
                e->state92 = 4;
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    case 4:
        if (e->state7E7 != 0) {
            fn_800E348C(e, 0x68, 0, 0x10, 0);
        } else {
            fn_800E348C(e, 0x65, 0, 0x10, 0);
        }
        e->state92++;
    case 5:
        e->value7EC = step * 0.9f;
        if (fn_800E36CC(e) != 0) {
            fn_8010F73C(e, 0xA, 7);
            e->flags7A8 &= ~0x10;
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        break;
    }
}
