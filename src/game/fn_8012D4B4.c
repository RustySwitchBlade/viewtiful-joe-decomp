/* A stage script's steps, keyed on state91. Step 1 zeroes two of the player's angles and makes a fixed
   list of calls; step 2 runs the four functions that follow this one until fn_8018AC50 returns non-zero;
   step 3 restores the actor of kind 6 (or spawns one) and calls fn_8019C7CC for each type 0x87/0x88 actor
   in the array; steps 4 and 5 wait for fn_8012A4B0 and then call fn_8019CF9C. */
#include "game.h"

/* The script controller's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 state93;
} Script;

/* The fields the player and the other actors share; the array at 0x8 of the main work area has this size. */
typedef struct Actor {
    u8 pad0[0x94];
    u8 type94;
    u8 pad95[0x17C - 0x95];
    u32 flags17C;
    u8 pad180[0x184 - 0x180];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 angle194;
    u8 pad198[0x2C4 - 0x198];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0xA88 - 0x7AC];
} Actor;

/* The fields of the main work area this file touches. */
typedef struct Work {
    Actor *actor0;
    u8 pad4[8 - 4];
    Actor *actors8;
    u8 padC[0x3C - 0xC];
    s32 count3C;
    u8 pad40[0x114 - 0x40];
    u32 flags114;
    u8 pad118[0xA8C - 0x118];
    u32 flagsA8C;
    u8 padA90[0xC5C - 0xA90];
    u32 flagsC5C;
    u8 padC60[0x52488 - 0xC60];
    void *object52488;
} Work;

#define WORK ((Work *)lbl_803381B0)

Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
Actor *fn_8009F844(s32);
void fn_8009FC80(void);
void fn_8009FEC0(s32, s32, s32);
void fn_800E0744(s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
s32 fn_8012A2E8(s32, s32, s32);
s32 fn_8012A32C(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012D8AC(Script *);
void fn_8012DB98(Script *);
void fn_8012DC84(Script *);
void fn_8012DE08(Script *);
void fn_80188D90(Script *);
void fn_8018A744(Script *, s32);
s32 fn_8018AC50(Script *, GameVec3 *, GameVec3 *);
void fn_8019C7CC(Actor *);
void fn_8019CAC0(void *);
void fn_8019CF9C(Script *);

void fn_8012D4B4(Script *script)
{
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *actor;
    Actor *object;

    switch (script->state91) {
    case 0:
        fn_80188D90(script);
        if (script->state91 == 1) {
            fn_8009F65C(1);
        }
        break;
    case 1:
        script->state91++;
        fn_8009F65C(1);
        player->angle2EC = player->angle194 = 0.0f;
        WORK->flagsA8C |= 0x02000000;
        fn_800FE8C0(player, 6, 0);
        player->flags17C |= 0x10000;
        player->flags17C &= ~0x4000;
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x88, 4, 6);
        fn_8009FEC0(0x87, 4, 6);
        fn_8009FEC0(0xEA, 4, 6);
        fn_8009FEC0(0xEB, 4, 6);
        fn_8012A368(0x13);
        fn_8012A2E8(0, 1200, 0);
        break;
    case 2:
        if (fn_8018AC50(script, NULL, NULL)) {
            script->state91 = 3;
            break;
        }
        switch (script->state93) {
        case 0:
            if (fn_8012A32C(0)) {
                fn_8012A1C0(0);
                script->state93++;
            }
            break;
        case 1:
            if (fn_8012A200(0)) {
                fn_8012A0E4(0, 9);
                script->state93++;
            }
            break;
        }
        fn_8012D8AC(script);
        fn_8012DE08(script);
        fn_8012DB98(script);
        fn_8012DC84(script);
        break;
    case 3:
        fn_8019CAC0(WORK->object52488);
        actor = fn_8009F844(6);
        if (actor != NULL) {
            actor->position184.y = actor->referenceY;
        }
        WORK->flagsC5C |= 0x20000000;
        fn_8018A744(script, 0);
        actor = fn_8009F844(6);
        if (actor != NULL) {
            actor->flags7A8 &= ~0x20;
            actor->flags2C4 &= ~0x40000;
            fn_800FE8C0(actor, 1, 0);
        } else {
            fn_8009F3C4(-1, 0x6B707, 6, 0, 0xFF, 3.1415927f, 0.0f, 53.0f,
                        player->position184.z + 400.0f, 0x100201, 0xFF, 0);
        }
        actor = fn_8009F844(8);
        if (actor != NULL) {
            fn_800FE8C0(actor, 1, 0);
        }
        player->flags2C4 &= ~0x40000;
        WORK->actor0->flags2C4 &= ~0x40000;
        for (object = WORK->actors8; object < WORK->actors8 + WORK->count3C; object++) {
            if (object->type94 == 0x87 || object->type94 == 0x88) {
                fn_8019C7CC(object);
            }
        }
        fn_8009FC80();
        WORK->flagsA8C &= ~0x02000000;
        if (script->state93 <= 1) {
            fn_8012A1C0(0);
        }
        fn_8012A478();
        fn_800E0744(0);
        WORK->flags114 |= 0x08000000;
        script->state91++;
        break;
    case 4:
        if (fn_8012A4B0()) {
            if (script->state93 <= 1) {
                if (!fn_8012A200(0)) {
                    break;
                }
                fn_8012A0E4(0, 9);
            }
            script->state91++;
        }
        break;
    case 5:
        fn_8019CF9C(script);
        break;
    }
}
