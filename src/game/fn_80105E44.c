#include "types.h"
#include "game_math.h"

/* The display pieces fn_800C5228 returns. */
typedef struct Piece {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xA4 - 0x9C];
    u8 stateA4;
    u8 padA5[0xC9 - 0xA5];
    u8 valueC9;
    u8 padCA[0x222 - 0xCA];
    u16 value222;
    u8 pad224[2];
    u16 value226;
} Piece;

typedef struct SpawnedObject {
    u8 pad0[0x250];
    u8 link250[4];
} SpawnedObject;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93;
    u8 kind94;
    u8 pad95[0x17C - 0x95];
    u32 flags17C;
    u8 pad180[0x2D4 - 0x180];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795;
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    u8 pad7F0[0x1074 - 0x7F0];
    Piece *piece1074; /* piece 0x4F, then the two digits of GameWork+0xFC */
    Piece *piece1078;
    Piece *piece107C;
    u8 pad1080[0x10D2 - 0x1080];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[0x10E7 - 0x10D6];
    u8 flags10E7;
    u8 pad10E8[0x10FC - 0x10E8];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
    f32 timer1104;
} Player;

typedef struct GameWork {
    u8 pad0[0xFC];
    s16 valueFC;
    u8 padFE[0x160 - 0xFE];
    s8 value160;
    u8 pad161[0x52484 - 0x161];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];

Piece *fn_800C5228(s32, s32, GameVec3 *, s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800EA618(void *, Player *, int);
SpawnedObject *fn_800F47C8(int, int, int, int, int, f32, f32, f32, f32, int, u8);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010EC3C(Piece *, s32);
void fn_8010F614(Player *, s32, s32, s32);
void *fn_80129D10(s32, s32);

/*
 * State machine on state92. State 4 takes one off the count at GameWork+0xFC: at 0 it lets go of the count's
 * three pieces, otherwise it replaces the digit pieces whose digit changed. State 5 leaves through
 * fn_800FE8C0/fn_800FE8D8.
 */
void fn_80105E44(Player *e)
{
    GameVec3 pos;
    Piece *piece;
    SpawnedObject *obj;
    u32 count;
    f32 step;

    step = lbl_803381B0->value52484 * e->value1100;
    e->value7EC = step * 0.9f;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x10, 0, 1, 3);
        fn_80129D10(0, 0xB);
        if (lbl_8026E954[0] & 0x10001) {
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        }
        e->value10FC = 0;
        e->value10FE = 0;
        e->value10D2 = 0;
        e->value10D4 = 0;
        e->value796 = 0;
        fn_8010F614(e, 0, 2, 2);
        e->flags17C &= ~0x10000000;
        if (e->kind94 == 4) {
            obj = fn_800F47C8(-1, 7, 0xF7, 0, 0xFF, 0.0f, 0.0f, 18.5f, 28.0f, 0x202, e->group794);
        } else if (lbl_803381B0->value160 == 6) {
            obj = fn_800F47C8(-1, 7, 0xF4, 0, 0xFF, 0.0f, 0.0f, 18.5f, 28.0f, 0x202, e->group794);
        } else if (lbl_803381B0->value160 == 7) {
            obj = fn_800F47C8(-1, 7, 0xF3, 0, 0xFF, 0.0f, 0.0f, 18.5f, 28.0f, 0x202, e->group794);
        } else if (lbl_803381B0->value160 == 8) {
            obj = fn_800F47C8(-1, 7, 0xF8, 0, 0xFF, 0.0f, 0.0f, 18.5f, 28.0f, 0x202, e->group794);
        } else {
            obj = fn_800F47C8(-1, 7, 2, 0, 0xFF, 0.0f, 0.0f, 18.5f, 28.0f, 0x202, e->group794);
        }
        if (obj != NULL) {
            fn_800EA618(obj->link250, e, 4);
        }
        e->flags10E7 = 0;
        e->timer1104 = 0.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x11, 0, 1, 3);
        e->state92++;
    case 3:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(e) != 0) {
            e->flags10E7 |= 1;
        }
        break;
    case 4:
        fn_800E348C(e, 0x12, 0, 1, 3);
        e->transform.rotation.y = e->angle2EC;
        lbl_803381B0->valueFC--;
        if (lbl_803381B0->valueFC <= 0) {
            piece = e->piece1074;
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
            }
            e->piece1074 = NULL;
            piece = e->piece1078;
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
            }
            e->piece1078 = NULL;
            piece = e->piece107C;
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
            }
            e->piece107C = NULL;
            lbl_803381B0->valueFC = 0;
        } else {
            if (lbl_803381B0->valueFC > 99) {
                count = 99;
            } else {
                count = lbl_803381B0->valueFC;
            }
            piece = e->piece1078;
            if (piece != NULL && piece->value222 != count / 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 92.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                e->piece1078 = piece;
            }
            piece = e->piece107C;
            if (piece != NULL && piece->value222 != count % 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 108.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                e->piece107C = piece;
            }
        }
        e->flags10E7 |= 2;
        e->state92++;
    case 5:
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (fn_800E36CC(e) != 0) {
            fn_8010F614(e, 0, 0, 0);
            e->flags17C |= 0x10000000;
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}
