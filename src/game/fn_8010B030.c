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
    u8 pad0[0x78];
    f32 value78;
    f32 value7C;
    f32 scale80;
    u8 pad84[0x250 - 0x84];
    u8 link250[0x7A8 - 0x250];
    u32 flags7A8;
} SpawnedObject;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0x2D4 - 0x94];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795[0x7E7 - 0x795];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    u8 pad7F0[0xFAC - 0x7F0];
    SpawnedObject *objectFAC;
    u8 padFB0[0x1080 - 0xFB0];
    Piece *piece1080; /* piece 0x4A, then the two digits of GameWork+0xFE */
    Piece *piece1084;
    Piece *piece1088;
    u8 pad108C[0x1100 - 0x108C];
    f32 value1100;
    u8 pad1104[0x1108 - 0x1104];
    f32 timer1108;
} Player;

typedef struct GameWork {
    u8 pad0[0xFE];
    s16 valueFE;
    u8 pad100[0xA8C - 0x100];
    u32 flagsA8C;
    u8 padA90[0x52484 - 0xA90];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

SpawnedObject *fn_8009F3C4(int, int, int, int, int, f32, f32, f32, f32, int, u8, u8);
Piece *fn_800C5228(s32, s32, GameVec3 *, s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800EA618(void *, Player *, int);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010EC3C(Piece *, s32);
void fn_8010F73C(Player *, int, int);
void *fn_80129D10(s32, s32);

/*
 * State machine on state92. State 0 creates objectFAC and takes one off the count at GameWork+0xFE: at 0 it lets
 * go of the count's three pieces, otherwise it replaces the digit pieces whose digit changed. State 3 waits for
 * objectFAC to be cleared or for bit 0x200 of GameWork+0xA8C. State 5 leaves through fn_800FE8C0/fn_800FE8D8.
 */
void fn_8010B030(Player *e)
{
    GameVec3 pos;
    Piece *piece;
    SpawnedObject *obj;
    u32 count;

    e->value7EC = lbl_803381B0->value52484 * e->value1100 * 0.9f;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x5D, 0, 0, 2);
        fn_80129D10(0, 0x1E);
        fn_80129D10(0, 0x1F);
        if (e->angle2EC < 1.5707964f) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        } else {
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        }
        fn_8010F73C(e, 0xB, 8);
        obj = fn_8009F3C4(-1, 0x2B707, 0x7E, 3, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, e->group794);
        if (obj != NULL) {
            fn_800EA618(obj->link250, e, -1);
            obj->flags7A8 &= ~1;
            obj->value78 = 0.75f;
            obj->value7C = 0.75f;
            obj->scale80 = 0.75f;
        }
        e->objectFAC = obj;
        lbl_803381B0->valueFE--;
        if (lbl_803381B0->valueFE <= 0) {
            piece = e->piece1080;
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
            }
            e->piece1080 = NULL;
            piece = e->piece1084;
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
            }
            e->piece1084 = NULL;
            piece = e->piece1088;
            if (piece != NULL) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
            }
            e->piece1088 = NULL;
            lbl_803381B0->valueFE = 0;
        } else {
            if (lbl_803381B0->valueFE > 99) {
                count = 99;
            } else {
                count = lbl_803381B0->valueFE;
            }
            piece = e->piece1084;
            if (piece != NULL && piece->value222 != count / 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 124.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count / 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                e->piece1084 = piece;
            }
            piece = e->piece1088;
            if (piece != NULL && piece->value222 != count % 10 + 0x7F) {
                piece->valueC9 = 1;
                piece->value226--;
                piece->stateA4 = 1;
                pos.x = 140.0f;
                pos.y = 426.0f;
                pos.z = 0.0f;
                piece = fn_800C5228(count % 10 + 0x7F, 8, &pos, 14);
                if (piece != NULL) {
                    fn_8010EC3C(piece, 1);
                    piece->value98 = 0.5f;
                }
                e->piece1088 = piece;
            }
        }
        lbl_803381B0->flagsA8C &= ~0x200;
        e->timer1108 = 0.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x5E, 0, 1, 0);
        lbl_803381B0->flagsA8C &= ~0x200;
        e->state93 = 0;
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state93++;
            if (e->state93 == 4) {
                if (e->state7E7 != 0) {
                    fn_80129D10(0, 0x12);
                } else {
                    fn_80129D10(0, 0x21);
                }
            }
        }
        if (e->objectFAC == NULL) {
            e->state92 = 5;
        }
        if (lbl_803381B0->flagsA8C & 0x200) {
            e->state92 = 4;
        }
        break;
    case 4:
        fn_800E348C(e, 0x5F, 0, 0, 0);
        lbl_803381B0->flagsA8C &= ~0x200;
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            fn_8010F73C(e, 0xA, 7);
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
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
