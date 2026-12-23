#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xD8 - 0x92];
    struct Mover *moverD8;
    u8 padDC[0xE0 - 0xDC];
    struct Mover *moverE0;
} Ctl;

/* What fn_8000583C returns; only its first word is used here. */
typedef struct {
    u32 flags0;
} Record;

/* The entities the controller makes. game_entity.h does not name record780. */
typedef struct Mover {
    u8 pad0[0xA4];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x184 - 0xAC];
    GameVec3 position184;
    u8 pad190[0x780 - 0x190];
    Record *record780;
} Mover;

/* Fields of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x144];
    u32 flags144;
    u8 pad148[0x524C0 - 0x148];
    GameVec3 base524C0;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

Record *fn_8000583C(s32, f32, f32, f32, f32, f32);
Mover *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_8019CF9C(void *);

/* While state91 is 0: makes moverD8 (id 0xC6) and moverE0 (id 0xD1) at offsets from base524C0, stores moverD8's
   height in its valueA4, raises it by 450 and advances state90. In mode 4 with bit 28 of flags144 set, it puts
   moverD8 back at that height and passes the controller to fn_8019CF9C. */
void fn_801472A8(Ctl *e) {
    Mover *mover;
    GameVec3 angle;
    GameVec3 offset;

    if (e->state91 == 0) {
        if (lbl_803381B0->modeC8C == 4) {
            angle.y = -0.09f;
            offset.z = -15.0f;
        } else {
            angle.y = 0.0f;
            offset.z = 0.0f;
        }
        mover = fn_800F47C8(-1, 0x40007, 0xC6, 0, 0xFF, angle.y, GAME_WORDS->base524C0.x + -190.0f,
                            GAME_WORDS->base524C0.y + -5110.0f, GAME_WORDS->base524C0.z + 17697.0f + offset.z,
                            0x01000202, 0);
        e->moverD8 = mover;
        mover->record780 = fn_8000583C(0, mover->position184.z, 1000.0f, 1000.0f, mover->position184.y + 500.0f,
                                        mover->position184.y - 500.0f);
        mover->valueA4 = mover->position184.y;
        mover->position184.y += 450.0f;
        mover->record780->flags0 &= ~2;
        mover = fn_800F47C8(-1, 0x40007, 0xD1, 0, 0xFF, 0.0f, 0.0f, GAME_WORDS->base524C0.y + -5410.0f,
                            GAME_WORDS->base524C0.z + 17789.0f, 0x202, 0);
        e->moverE0 = mover;
        if (mover != NULL) {
            mover->valueA4 = 100.0f;
            mover->valueA8 = 90.0f;
        }
        e->state91 = 0;
        e->state90++;
    }
    if (lbl_803381B0->modeC8C == 4 && (GAME_WORDS->flags144 & 0x10000000)) {
        mover = e->moverD8;
        mover->position184.y = mover->valueA4;
        mover->record780->flags0 |= 2;
        fn_8019CF9C(e);
    }
}
