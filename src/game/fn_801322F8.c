#include "game.h"

/* The entity fields this function touches, by offset: the player and the entities fn_8009F844 returns. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x184 - 0x90];
    GameVec3 position184;
    GameVec3 vector190;
    GameVec3 vector19C;
    u8 pad1A8[0x1B4 - 0x1A8];
    GameVec3 position1B4;
    u8 pad1C0[0x1D8 - 0x1C0];
    GameVec3 vector1D8;
    u8 pad1E4[0x2D4 - 0x1E4];
    f32 referenceY;
    u8 pad2D8[0x7EC - 0x2D8];
    f32 value7EC;
} Actor;

/* The controller's own fields. */
typedef struct Ctl {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x9C - 0x91];
    s16 timer9C;
} Ctl;

/* The words of Game this function touches, by offset; game.h names only some of them. */
typedef struct GameWords {
    u8 pad0[0x114];
    u32 flags114;
    u8 pad118[0xA78 - 0x118];
    u32 flagsA78;
    u8 padA7C[0xA80 - 0xA7C];
    u32 flagsA80;
    u8 padA84[0xA90 - 0xA84];
    u32 flagsA90;
    u8 padA94[0x1AF4 - 0xA94];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    f32 value1B0C;
    f32 value1B10;
    u8 pad1B14[0x1BFC - 0x1B14];
    f32 value1BFC;
    f32 value1C00;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
Actor *fn_8009F844(s32);
void fn_8009FC80(void);
void fn_8009FEC0(s32, s32, s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A634(void *, s32);
void fn_8018A744(void *, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_8019CF9C(void *);

/* A four-state controller on state90 that runs while bit 0x100000 of flagsA90 is set and bit 0x200000 is clear.
   State 0 waits for bit 0x80000000 of flagsA90, then sets the player and the camera; state 1 lasts until the
   player's position184.y equals referenceY, and runs state 2's code on every call as well; state 2 counts timer9C
   down; state 3 puts the player at a fixed position, clears bit 0x200000 of flagsA90, sets bit 0x200000 of flags114
   and calls fn_8019CF9C on the controller. */
void fn_801322F8(Ctl *e) {
    Actor *p = PLAYER;
    GameVec3 position = { 0.0f, -100.0f, 13000.0f };
    GameVec3 vector = { 0.0f, 0.0f, 0.0f };
    Actor *o;
    Actor *other;

    if (!(GW->flagsA90 & 0x100000)) {
        return;
    }
    if (GW->flagsA90 & 0x200000) {
        return;
    }
    switch (e->state90) {
    case 0:
        if (GW->flagsA90 & 0x80000000) {
            o = fn_8009F844(0x8F);
            if (o != NULL) {
                p->flags8C |= 0x10000;
                if (GW->flagsA90 & 0x200000) {
                    p->flags8C &= ~0x1000;
                }
                fn_8018A344(1, 3);
                fn_8009FEC0(0, 3, 4);
                fn_8009FEC0(0x4C, 3, 4);
                fn_8009FEC0(0x80, 3, 6);
                fn_8009FEC0(0x43, 3, 6);
                fn_8009FEC0(0x8F, 3, 6);
                fn_8009FEC0(0x73, 4, 6);
                fn_8018A634(p, 1);
                GW->value1C00 = GW->value1BFC = 0.4f;
                GW->flagsA78 |= 0x08000000;
                fn_80003480();
                fn_800050EC(0, 0, 1);
                GW->cameraTarget1AF4 = o->vector19C;
                GW->cameraPos1B00 = o->vector19C;
                GW->cameraTarget1AF4.y = 20.0f;
                GW->cameraPos1B00.y = 200.0f;
                GW->value1B10 = 3.72f;
                GW->flagsA80 |= 0xC00000;
                e->timer9C = 0x118;
                e->state90++;
            }
        }
        break;
    case 1:
        p->value7EC += 0.8f;
        if (p->position184.y == p->referenceY) {
            fn_800F93A4(p, 0, 0, 1, 5);
            e->state90++;
        } else {
            fn_800F93A4(p, 5, 0, 1, 5);
        }
        /* fall through */
    case 2:
        if (fn_8018AC50(e, &position, &vector)) {
            fn_800FE8C0(e, 3, 0);
            break;
        }
        if (e->timer9C < 0xDC) {
            GW->flagsA80 &= ~0xC00000;
            if (GW->flagsA90 & 0x200000) {
                fn_8009FC80();
                fn_8009FEC0(0, 3, 4);
                fn_8009FEC0(0x4C, 3, 4);
                o = fn_8009F844(0x80);
                if (o != NULL) {
                    if (o->value7EC == 0.0f) {
                        fn_8009FEC0(0x80, 3, 6);
                    } else {
                        fn_8009FEC0(0x80, 3, 4);
                    }
                }
                fn_8009FEC0(0x43, 3, 6);
                fn_8009FEC0(0x8F, 3, 6);
                fn_8009FEC0(0x73, 4, 6);
            }
        }
        if (--e->timer9C < 0) {
            e->state90++;
        }
        break;
    case 3:
        fn_8018A744(e, 0);
        p->flags8C &= ~0x10000;
        p->flags8C |= 0x1000;
        fn_8009FC80();
        p->position184 = p->position1B4 = position;
        p->referenceY = p->position184.y;
        p->vector190 = p->vector1D8 = vector;
        o = fn_8009F844(0x80);
        other = fn_8009F844(0x8F);
        if (o != NULL && other != NULL) {
            o->position184.z = o->position.z = other->position184.z;
        }
        GW->flagsA90 &= ~0x200000;
        GW->flags114 |= 0x200000;
        fn_8019CF9C(e);
        break;
    }
}
