/* A stage-script scene: fn_80154D28 waits for its start conditions and then calls fn_80154E90
   every time until fn_8018AC50 returns nonzero. fn_80154CAC sets value188 of the props of kind 0x42.
   The three share the pool 0x80209288..0x80209304. */
#include "game.h"

/* The stage-script controller's own fields. */
typedef struct Scene {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 timer9C;
    s16 timer9E;
    s16 timerA0;
    u8 padA2[0xD0 - 0xA2];
    union {
        s32 word;
        struct {
            s16 high, low;
        } halves;
    } handleD0;
    u8 padD4[0xD8 - 0xD4];
    GameEntity *doorA;
    GameEntity *doorB;
    GameEntity *gate;
    u8 padE4[0x198 - 0xE4];
    s32 fade198;
} Scene;

typedef struct Switch {
    u8 pad0[0x8C];
    u32 flags;
} Switch;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* One 0xA88-byte entry of the array at Game+0x8 (count at Game+0x3C). */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 kind94;
    u8 pad95[0x188 - 0x95];
    f32 value188;
    u8 pad18C[0x7B0 - 0x18C];
    f32 value7B0;
    u8 pad7B4[0xA88 - 0x7B4];
} PropA88;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x8];
    PropA88 *props;
    u8 padC[0x3C - 0xC];
    u32 propCount;
    u8 pad40[0x120 - 0x40];
    u32 flags120;
    u8 pad124[0x1AF4 - 0x124];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0xDF20 - 0x1B00];
    Marker markerDF20;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

GameEntity *fn_8009F844(s32);
void fn_8012A478(void);
void fn_8018A344(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80188D90(Scene *);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_8018B2E8(s32, s32);
void fn_800D75D4(s32);
s32 fn_8018AC50(Scene *e, GameVec3 *a, GameVec3 *b);
Switch *fn_8011C894(s32 id);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_80005378(s32, s32, f32);
void fn_80005490(s32);
void fn_8019C7CC(GameEntity *);
void fn_80154E90(Scene *e);

/* Sets value188 of every prop of kind 0x42 with bit 0 of flags8C set to value7B0 + 330, then sets a
   bit of flagsC5C. */
void fn_80154CAC(void) {
    s16 i;

    for (i = 0; i < GAME_WORDS->propCount; i++) {
        PropA88 *prop = &GAME_WORDS->props[i];

        if ((prop->flags8C & 1) && prop->kind94 == 0x42) {
            prop->value188 = prop->value7B0 + 330.0f;
        }
    }
    lbl_803381B0->flagsC5C |= 0x04000000;
}

/* Runs the scene's outer steps, keyed on state91; the last one runs fn_80154E90. */
void fn_80154D28(Scene *e) {
    GameEntity *actor;

    switch (e->state91) {
    case 0:
        actor = fn_8009F844(0x8C);
        if (actor != NULL && (actor->flagsA14 & 0x00400000)) {
            fn_8012A478();
            fn_8018A344(1, 0);
            lbl_803381B0->flagsA98 |= 0x200;
            lbl_803381B0->flagsA70 |= 8;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(761.0f, 290.0f, 10619.0f, 0.15f, 3.77f, 650.0f);
            e->state91++;
        }
        break;
    case 1:
        fn_80188D90(e);
        break;
    case 2:
        if ((lbl_803381B0->flagsA90 & 0x00100000) && fn_8012A4B0() != 0) {
            fn_8012A368(0x1A);
            fn_8018B2E8(0x426, 0x128);
            fn_800D75D4(0xD);
            e->state91++;
        }
        break;
    case 3:
        if (fn_8018AC50(e, NULL, NULL) != 0) {
            e->state90 = 2;
        } else {
            fn_80154E90(e);
        }
        break;
    }
}

/* The scene's inner steps, keyed on state93: moves the gate and the two doors, sets the camera
   and the marker, and sets state90 to 2 after the last one. */
void fn_80154E90(Scene *e) {
    GameVec3 pos = {256.0f, 224.0f, 0.0f};
    GameEntity *doorA = e->doorA;
    GameEntity *doorB = e->doorB;
    GameEntity *gate = e->gate;
    Marker *marker = &GAME_WORDS->markerDF20;
    Switch *sw;

    e->timerA0++;
    switch (e->state93) {
    case 0:
        if (++e->timerA0 == 0x100) {
            sw = fn_8011C894(0x21B);
            if (sw != NULL) {
                sw->flags &= ~4;
            }
            sw = fn_8011C894(0x21C);
            if (sw != NULL) {
                sw->flags |= 4;
            }
        }
        if (e->timerA0 > 0x250) {
            fn_8012A478();
            if (fn_8012A4B0() != 0) {
                fn_8012A368(0x17);
                e->state93++;
            }
        }
        break;
    case 1:
        lbl_803381B0->flagsA8C |= 0x02000000;
        e->fade198 = fn_800E28FC(0x04000000, 0, 0xFF, 0x1E, 0);
        e->timer9C = 0x78;
        doorA->valueA4 = (doorA->vector19C.z - 3300.0f) / e->timer9C;
        doorB->valueA4 = (doorB->vector19C.z - 2700.0f) / e->timer9C;
        e->state93++;
        break;
    case 2:
        if (fn_800E2A20(e->fade198) != 0) {
            fn_800E2A5C(e->fade198);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x1E, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(832.0f, 395.0f, 3270.0f, 0.39f, 4.89f, 1020.0f);
            e->handleD0.word = fn_80005378(2, -1, 10.0f);
            e->state93++;
        }
        break;
    case 3:
        gate->transform.position.y -= 7.0f;
        if (gate->transform.position.y < -1120.0f) {
            GAME_WORDS->flags120 |= 0x4000;
            lbl_803381B0->flagsA98 &= ~0x200;
            fn_80005490(e->handleD0.halves.low);
            fn_8019C7CC(gate);
            e->state93++;
        }
        break;
    case 4:
        lbl_803381B0->flagsA98 |= 0x100;
        marker->flags |= 1;
        marker->position = pos;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(2036.0f, 440.0f, 3023.0f, 0.08f, 4.82f, 740.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 0.3f;
        lbl_803381B0->value1C00 = 0.3f;
        e->state93++;
        break;
    case 5:
        if (e->timer9E > 0x3C) {
            lbl_803381B0->flagsA98 &= ~0x100;
            sw = fn_8011C894(0x194);
            if (sw != NULL) {
                sw->flags |= 4;
            }
            sw = fn_8011C894(0);
            if (sw != NULL) {
                sw->flags &= ~4;
            }
        }
        if (++e->timer9E > 0x50) {
            e->state93++;
        }
        break;
    case 6:
        GAME_WORDS->cameraTarget1AF4.y -= 10.0f;
        if (GAME_WORDS->cameraTarget1AF4.y < doorA->transform.position.y) {
            e->handleD0.word = fn_80005378(2, -1, 10.0f);
            e->state93++;
        }
        break;
    case 7:
        doorA->transform.position.z -= doorA->valueA4;
        doorB->transform.position.z -= doorB->valueA4;
        if (--e->timer9C < 0) {
            fn_80005490(e->handleD0.halves.low);
            e->state93++;
        }
        break;
    case 8:
        e->fade198 = fn_800E28FC(0x04000000, 0, 0xFF, 0x1E, 0);
        e->state93++;
        break;
    case 9:
        if (fn_800E2A20(e->fade198) != 0) {
            fn_800E2A5C(e->fade198);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x1E, 0);
            e->state90 = 2;
        }
        break;
    }
}
