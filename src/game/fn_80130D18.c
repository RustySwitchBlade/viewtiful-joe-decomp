/* A stage script, keyed on the controller's state90 and state93. State 2 runs fn_80131090 every
   frame; state 4 puts the object objD8 at a fixed position, creating it if it isn't there; state 6
   sets the player's angle to 0 and the object's to pi. */
#include "game.h"

/* The entity fields this file touches, by offset: the player and the spawned object. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x184 - 0x90];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x2D4 - 0x19C];
    f32 value2D4;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x9EC - 0x7AC];
    f32 value9EC;
    u8 pad9F0[0xA14 - 0x9F0];
    u32 flagsA14;
} Actor;

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0xA0 - 0x94];
    s16 handleA0;
    u8 padA2[0xD8 - 0xA2];
    Actor *objD8;
    u8 padDC[0x1A0 - 0xDC];
    s16 handle1A0;
} Ctl;

/* The words of Game this file touches, by offset. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xA88 - 0xA74];
    u32 flagsA88;
    u8 padA8C[0xA98 - 0xA8C];
    u32 flagsA98;
    u8 padA9C[0xAC0 - 0xA9C];
    u32 flagsAC0;
    u8 padAC4[0xC5C - 0xAC4];
    u32 flagsC5C;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void fn_8018A344(s32, s32);
void fn_8012A1C0(s32);
void fn_8009F65C(s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_80131090(Ctl *);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_80005490(s32);
void fn_801208B0(s32);
void fn_8009FC80(void);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

void fn_80130D18(Ctl *e) {
    GameVec3 pos = {0.0f, 440.0f, 25400.0f};
    Actor *p = PLAYER;

    switch (e->state90) {
    case 0:
        fn_8018A344(1, 0);
        e->state90++;
        fn_8012A1C0(0);
        fn_8009F65C(1);
        GW->flagsA70 |= 8;
        if (p->value2D4 != p->position184.y) {
            fn_800F93A4(p, 5, 0, 0, 10);
        }
        break;
    case 1:
        if (p->value2D4 == p->position184.y) {
            e->state90++;
        }
        break;
    case 2:
        if (fn_8018AC50(e, NULL, NULL)) {
            e->state90 = 4;
            break;
        }
        switch (e->state93) {
        case 0:
            if (fn_8012A200(0)) {
                e->state93++;
            }
            break;
        case 1:
            fn_8012A0E4(0, 9);
            e->state93++;
            break;
        }
        fn_80131090(e);
        break;
    case 4:
        if (e->objD8 != NULL) {
            e->objD8->position184 = pos;
        } else {
            e->objD8 = fn_8009F3C4(-1, 0x86B747, 0x18, 0, 0xFF, -3.1415927f, pos.x, pos.y, pos.z, 0x300201, 0xFF, 0);
        }
        fn_800FE8C0(e->objD8, 1, 8);
        e->objD8->value9EC = 15.0f;
        fn_80005490(e->handleA0);
        GW->flagsA88 |= 0x80000;
        GW->flagsA98 &= ~0x80000000;
        e->state90 = 6;
        break;
    case 6:
        if (e->handle1A0 != 0) {
            fn_801208B0(e->handle1A0);
        }
        GW->flagsA88 |= 0x80000;
        e->objD8->flags8C |= 0x2000;
        p->angle2EC = p->rotation190.y = 0.0f;
        e->objD8->angle2EC = e->objD8->rotation190.y = 3.1415927f;
        e->objD8->rotation190.x = 0.69813174f;
        e->objD8->flags7A8 &= ~0x20;
        e->objD8->flagsA14 &= ~0x10000000;
        fn_800FE8C0(e->objD8, 1, 9);
        GW->flagsC5C |= 0x01000000;
        GW->flagsAC0 &= ~0x4000;
        fn_8009FC80();
        fn_8018A744(e, 0);
        e->state90 = 5;
        break;
    case 5:
        switch (e->state93) {
        case 0:
            if (fn_8012A200(0)) {
                e->state93++;
            }
            break;
        case 1:
            fn_8012A0E4(0, 9);
            e->state93++;
            break;
        case 2:
            fn_8019CF9C(e);
            break;
        }
        break;
    }
}
