#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    struct Mover *moverD8;
} Ctl;

/* The entity the controller moves. game_entity.h does not name flags780. */
typedef struct Mover {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x780 - 0x190];
    u32 *flags780;
} Mover;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x524CC];
    GameVec3 base524CC;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_800C5430(int);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
int fn_80129E1C(Mover *, int, int);
s32 fn_80005378(s32, s32, f32);
void fn_8018A744(void *, s32);

/* A sequence keyed on state91: sets the camera and starts moverD8, raises it by 10 per call until it is 450
   above its valueA4, then waits 30 on timerA4, clears bit 1 of *flags780 and advances state90. */
void fn_80146E7C(Ctl *e) {
    Mover *mover = e->moverD8;

    switch (e->state91) {
    case 0:
        lbl_803381B0->flagsA80 |= 0xC0000;
        fn_800C5430(0x126);
        fn_800C5430(0x128);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(GAME_WORDS->base524CC.x + 2257.0f, GAME_WORDS->base524CC.y + -4500.0f,
                    GAME_WORDS->base524CC.z + 11495.0f, 0.15f, 3.84f, 640.0f);
        fn_80129E1C(mover, 0, 5);
        e->state91++;
        break;
    case 1:
        mover->position184.y += 10.0f;
        if (mover->position184.y >= mover->valueA4 + 450.0f) {
            mover->position184.y = mover->valueA4 + 450.0f;
            fn_80005378(2, 20, 20.0f);
            fn_80129E1C(mover, 2, 5);
            e->timerA4 = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            *mover->flags780 &= ~2;
            fn_8018A744(e, 0);
            e->state91 = 0;
            e->state90++;
        }
        break;
    }
}
