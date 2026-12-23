/* A controller's three steps, keyed on its state92. 0: spawns two entities of type 0x6B707, offset from
   the player's position184, and keeps their indices. 1: for each of the two, counts frames while bit 0 of
   its flags8C is clear, with the calls on frames 1, 5, 9 and 13, and sets its index to -1 after 35; also
   turns the entity fn_8009F844 returns to PI when its kind90 is 1. 2: waits until fn_8009F844 returns
   nothing. */
#include "game.h"

#define PI 3.1415927f

/* The owner block an entity's 0x774 points at. */
typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
} Owner;

/* The entity fields this function touches: the player and the 0x1270-byte entries of the
   stage's cast. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x98 - 0x91];
    s16 index98;
    u8 pad9A[0xA2 - 0x9A];
    s16 valueA2;
    u8 padA4[0x178 - 0xA4];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    u8 pad190[4];
    f32 angle194;
    u8 pad198[0x2C4 - 0x198];
    u32 flags2C4;
    u8 pad2C8[0x2EC - 0x2C8];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    Owner *owner774;
    u8 pad778[0x7A8 - 0x778];
    u32 flags7A8;
    u8 pad7AC[0x832 - 0x7AC];
    s16 value832;
    u8 pad834[0xFAC - 0x834];
    s16 valueFAC;
    u8 padFAE[0x1270 - 0xFAE];
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xA0 - 0x93];
    s16 timerA0;
    s16 timerA2;
    u8 padA4[0x1A0 - 0xA4];
    s16 index1A0; /* -1 when done, as index1A2 */
    s16 index1A2;
} Ctl;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    Actor *entities4; /* 0x1270-byte entries */
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F844(s32);
s32 fn_80129D10(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800FC5E0(s32);

void fn_80198C6C(Ctl *e) {
    Actor *p = PLAYER;
    Actor *target = NULL;
    Actor *o;

    switch (e->state92) {
    case 0:
        o = fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0xFF, 0.0f, 0.0f, p->position184.y + 270.0f,
                        p->position184.z - 50.0f, 0x202, 0xFF, 0);
        if (o != NULL) {
            o->flags178 |= 0x10000;
            o->valueA2 = 1;
            o->flags2C4 |= 0x40000;
            o->flags7A8 &= ~1;
            o->position184.x = 300.0f;
            e->index1A0 = o->index98;
            o->owner774->flagsD0 |= 0x1000;
        }
        o = fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0xFF, 0.0f, 0.0f, p->position184.y + 400.0f,
                        p->position184.z + 500.0f, 0x202, 0xFF, 0);
        if (o != NULL) {
            o->flags178 |= 0x10000;
            o->valueA2 = 1;
            o->flags2C4 |= 0x40000;
            o->flags7A8 &= ~1;
            o->position184.x = 800.0f;
            e->index1A2 = o->index98;
            o->owner774->flagsD0 |= 0x1000;
        }
        e->timerA0 = 0;
        e->state92++;
        break;
    case 1:
        o = fn_8009F844(0);
        if (o != NULL) {
            if (e->index1A0 != -1) {
                target = &GW->entities4[e->index1A0];
                if (!(target->flags8C & 1)) {
                    GAME->flagsA80 |= 0x02800000;
                    if (e->timerA0 == 1 || e->timerA0 == 5 || e->timerA0 == 9 || e->timerA0 == 13) {
                        if (e->timerA0 == 1) {
                            fn_80129D10(0, 0x86);
                        }
                        fn_800E28FC(0x14000000, 0, -1, 4, 0);
                    }
                    e->timerA0++;
                }
                if (e->timerA0 > 35) {
                    e->index1A0 = -1;
                    GAME->flagsA80 &= ~0x02000000;
                    GAME->flagsA80 &= ~0x00800000;
                }
                if (o->kind90 == 1) {
                    o->flags8C |= 0x18000;
                    fn_800FE8C0(o, 6, 0);
                    fn_800E348C(o, 0, 0, 1, 15);
                    o->value832 = 150;
                    o->valueFAC = 500;
                    o->angle194 = PI;
                    o->angle2EC = PI;
                }
            }
            if (e->index1A2 != -1) {
                target = &GW->entities4[e->index1A2];
                if (!(target->flags8C & 1)) {
                    GAME->flagsA80 |= 0x02800000;
                    if (e->timerA2 == 1 || e->timerA2 == 5 || e->timerA2 == 9 || e->timerA2 == 13) {
                        if (e->timerA0 == 1) { /* timerA0 here too, not timerA2 */
                            fn_80129D10(0, 0x86);
                        }
                        fn_800E28FC(0x14000000, 0, -1, 4, 0);
                    }
                    e->timerA2++;
                }
                if (e->timerA2 > 35) {
                    e->index1A2 = -1;
                    GAME->flagsA80 &= ~0x02000000;
                    GAME->flagsA80 &= ~0x00800000;
                }
                o->value832 = 150;
                o->valueFAC = 500;
                if (o->kind90 == 1) {
                    o->flags8C |= 0x18000;
                    fn_800FE8C0(o, 6, 0);
                    fn_800E348C(o, 0, 0, 1, 15);
                    o->value832 = 150;
                    o->valueFAC = 500;
                    o->angle194 = PI;
                    o->angle2EC = PI;
                }
            }
            if (o->kind90 != 3) {
                if (o->kind90 == 1) {
                    o->flags8C |= 0x18000;
                    fn_800FE8C0(o, 6, 0);
                    fn_800E348C(o, 0, 0, 1, 15);
                    o->angle194 = PI;
                    o->angle2EC = PI;
                }
            }
        } else {
            e->state91++;
        }
        break;
    case 2:
        if (fn_8009F844(0) == NULL) {
            e->state91++;
        }
        break;
    }
    fn_800FC5E0(0);
}
