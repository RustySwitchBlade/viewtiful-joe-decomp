#include "game.h"

/* The entity fields this function touches, by offset: the player and the entity fn_8009F3C4 creates. */
typedef struct Actor {
    u8 pad0[0x190];
    GameVec3 vector190;
    GameVec3 vector19C;
    u8 pad1A8[0x105E - 0x1A8];
    u8 value105E;
    u8 pad105F[0x10E4 - 0x105F];
    u8 value10E4;
} Actor;

/* The controller's own fields. */
typedef struct Ctl {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x9C - 0x91];
    s16 timer9C;
    u8 pad9E[0xD8 - 0x9E];
    Actor *objectD8;
} Ctl;

/* The words of Game this function touches, by offset; game.h names only some of them. */
typedef struct GameWords {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xC5C - 0xA74];
    u32 flagsC5C;
    u8 padC60[0x1AF4 - 0xC60];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_800FC5E0(s32);
void fn_800FE8D8(Actor *, s32, s32, s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* A three-state controller on state90. State 0 calls fn_800FE8D8 and fn_800F93A4 on the player, sets the camera and
   creates an object with fn_8009F3C4; state 1 waits until timer9C runs out, then sets the camera and creates an object
   again with other positions; state 2 waits for timer9C once more, sets bit 0x01000000 of flagsC5C, returns state90
   to 0 and calls fn_8019CF9C on the controller. */
void fn_80131FA8(Ctl *e) {
    GameVec3 out;
    GameVec3 position = { 0.0f, 200.0f, 0.0f };
    GameVec3 rotation = { 0.0f, 0.0f, 0.0f };
    Actor *p = PLAYER;
    Actor *o = NULL;

    switch (e->state90) {
    case 0:
        fn_800FC5E0(1);
        GW->flagsA70 |= 0x08000000;
        fn_800FE8D8(p, 6, 0, 0, 0);
        if (p->value10E4 == 0) {
            fn_800F93A4(p, 0x37, 0, 1, 0);
        } else {
            fn_800F93A4(p, 0, 0, 1, 0);
        }
        fn_80003480();
        fn_800050EC(0, 0, 1);
        position.z = 24500.0f;
        fn_800067D0(0, 0x80000, &position, &p->vector190, NULL, &out, NULL, 0);
        GW->cameraTarget1AF4 = out;
        GW->cameraPos1B00 = p->vector19C;
        GW->cameraPos1B00.y += 200.0f;
        o = fn_8009F3C4(-1, 0x6B707, 8, 0, 0xFF, 0.0f, -300.0f, 0.0f, 24400.0f, 0x100211, 0xFF, 0);
        e->objectD8 = o;
        if (o != NULL) {
            o->value105E = 0;
        }
        e->timer9C = 0x3C;
        e->state90++;
        break;
    case 1:
        if (--e->timer9C < 0) {
            fn_800050EC(0, 0, 1);
            position.z = 25250.0f;
            fn_800067D0(0, 0x80000, &position, &rotation, NULL, &out, NULL, 0);
            GW->cameraTarget1AF4 = out;
            GW->cameraPos1B00 = p->vector19C;
            GW->cameraPos1B00.y += 200.0f;
            o = fn_8009F3C4(-1, 0x6B707, 8, 0, 0xFF, 0.0f, -300.0f, 0.0f, 25250.0f, 0x100211, 0xFF, 0);
            e->objectD8 = o;
            if (o != NULL) {
                o->value105E = 0;
            }
            e->timer9C = 0x3C;
            e->state90++;
        }
        break;
    case 2:
        if (--e->timer9C < 0) {
            GW->flagsC5C |= 0x01000000;
            fn_8018A744(e, 0);
            e->state90 = 0;
            fn_8019CF9C(e);
        }
        break;
    }
}
