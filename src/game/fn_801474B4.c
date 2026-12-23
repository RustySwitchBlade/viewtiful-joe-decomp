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
    u8 padDC[0xE0 - 0xDC];
    struct Effect *effectE0;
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

/* The second entity the controller holds. */
typedef struct Effect {
    u8 pad0[0x8C];
    u32 flags8C;
} Effect;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x524CC];
    GameVec3 base524CC;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
int fn_80129E1C(Mover *, int, int);
s32 fn_80005378(s32, s32, f32);
void fn_8018A744(void *, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_8018B180(s32, s32);
void fn_8019CF9C(void *);

/* A sequence keyed on state91. It waits for bit 22 of the game's flagsAB0, sets the camera, lowers moverD8 by 10
   per call down to its valueA4, waits 30 on timerA4, sets bit 1 of effectE0's flags8C and passes the controller to
   fn_8019CF9C. */
void fn_801474B4(Ctl *e) {
    Mover *mover = e->moverD8;

    switch (e->state91) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x400000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(GAME_WORDS->base524CC.x + 2300.0f, GAME_WORDS->base524CC.y + -5100.0f,
                        GAME_WORDS->base524CC.z + 14128.0f, 0.36f, 5.55f, 640.0f);
            fn_80129E1C(mover, 0, 5);
            e->state91++;
        }
        break;
    case 1:
        mover->position184.y -= 10.0f;
        if (mover->position184.y <= mover->valueA4) {
            mover->position184.y = mover->valueA4;
            fn_80005378(2, 20, 20.0f);
            fn_80129E1C(mover, 2, 5);
            e->timerA4 = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            *mover->flags780 |= 2;
            fn_8018B180(0x200, 1);
            lbl_803381B0->flagsA90 |= 0x40000000;
            e->effectE0->flags8C |= 2;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}
