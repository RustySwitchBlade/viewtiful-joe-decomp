#include "game.h"

/* The fields of the first object this file touches. */
typedef struct {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x780 - 0x190];
    void *value780;
} Obj;

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xD8 - 0x92];
    Obj *entityD8;
    GameEntity *entityDC;
    GameEntity *entityE0;
} Ctl;

/* A position in the main work area that game.h does not name. */
typedef struct {
    u8 pad0[0x524C0];
    GameVec3 position524C0;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

Obj *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void *fn_8000583C(s32, f32, f32, f32, f32, f32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);

/* In state 0, creates three objects at offsets from the position at Game+0x524C0 (the last two at x 0), stores them
   in the controller and advances state90. The second object's z depends on modeC8C. */
void fn_801468B0(Ctl *e) {
    Obj *entity;

    switch (e->state91) {
    case 0:
        entity = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0xFF, 0.0f, GAME_WORDS->position524C0.x + -180.0f,
                             GAME_WORDS->position524C0.y + -4500.0f, GAME_WORDS->position524C0.z + 15284.0f, 0x1000202, 0);
        e->entityD8 = entity;
        entity->value780 = fn_8000583C(0, entity->position184.z, 1000.0f, 1000.0f,
                                        entity->position184.y + 500.0f, entity->position184.y - 500.0f);
        entity->valueA4 = entity->position184.y;
        if (lbl_803381B0->modeC8C == 4) {
            e->entityDC = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 8, 0.0f, 0.0f, GAME_WORDS->position524C0.y + -4700.0f,
                                      GAME_WORDS->position524C0.z + 14850.0f, 0x1000202, 0xFF, 0);
            e->entityE0 = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 8, 0.0f, 0.0f, GAME_WORDS->position524C0.y + -4700.0f,
                                      GAME_WORDS->position524C0.z + 15150.0f, 0x1000202, 0xFF, 0);
        } else {
            e->entityDC = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 8, 0.0f, 0.0f, GAME_WORDS->position524C0.y + -4700.0f,
                                      GAME_WORDS->position524C0.z + 15000.0f, 0x1000202, 0xFF, 0);
            e->entityE0 = fn_8009F3C4(-1, 0x10160007, 0x9F, 0, 8, 0.0f, 0.0f, GAME_WORDS->position524C0.y + -4700.0f,
                                      GAME_WORDS->position524C0.z + 15150.0f, 0x1000202, 0xFF, 0);
        }
        e->state91 = 0;
        e->state90++;
        break;
    }
}
