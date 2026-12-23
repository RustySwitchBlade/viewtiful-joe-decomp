/* A stage script, keyed on the controller's state byte 0xCC. It counts the timer at 0xA0 down and, at fixed
   values of it, calls fn_8018B2E8 with the ids 0x412 to 0x41E and fn_800F93A4 on lbl_802C6280 with the
   numbers 0x7A to 0x82, advancing the state as it goes; the last state advances state91. */
#include "game.h"

/* The entity field this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x17C];
    u32 flags17C;
} Actor;

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92;
    u8 state93;
    u8 pad94[0xA0 - 0x94];
    s16 timerA0;
    u8 padA2[0xCC - 0xA2];
    u8 stateCC;
    u8 padCD[0x1A0 - 0xCD];
    s16 value1A0;
    u8 pad1A2[0x1A4 - 0x1A2];
    s16 value1A4;
    u8 pad1A6[0x1A8 - 0x1A6];
    s16 value1A8;
} Ctl;

/* The field of the main work area (lbl_803381B0) used here. */
typedef struct {
    u8 pad0[0x118];
    u32 flags118;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_801899D0(void);
void fn_8018B2E8(s32, s32);
void fn_8018B3E4(s32, s32, s32, s32);

void fn_80139440(Ctl *self)
{
    Actor *player = (Actor *)&lbl_802C6280;

    switch (self->stateCC) {
    case 0:
        if (self->state93 > 4) {
            fn_8018B3E4(0x480, 200, 0, 0);
            self->timerA0 = 200;
            self->stateCC++;
        }
        break;
    case 1:
        if (--self->timerA0 < 0) {
            self->stateCC++;
        }
    case 2:
        if (self->state93 > 5) {
            self->stateCC++;
        }
        break;
    case 3:
        if (--self->timerA0 < 0) {
            self->value1A0 = 0;
            self->value1A4 = 0;
            self->timerA0 = 900;
            self->stateCC++;
        }
        break;
    case 4:
        if (self->value1A0 == 0) {
            fn_8018B2E8(0x412, 500);
            self->value1A0 = 1;
        }
        if (self->timerA0 == 700) {
            fn_8018B2E8(0x413, 500);
            self->stateCC++;
        }
    case 5:
        if (self->timerA0 == 420) {
            fn_8018B2E8(0x414, 380);
            self->stateCC++;
        }
        self->timerA0--;
        break;
    case 6:
        if (--self->timerA0 == 25) {
            self->value1A0 = 0;
            GAME->flags118 |= 0x10000000;
            self->timerA0 = 620;
            self->stateCC++;
        }
        break;
    case 7:
        if (self->value1A0 == 0) {
            fn_800F93A4(player, 0x7A, 0, 0, 5);
            player->flags17C &= ~0x01F80000;
            player->flags17C |= 0x00900000;
            self->value1A0 = 1;
        }
        if (self->timerA0 == 600) {
            fn_8018B2E8(0x415, 300);
            self->value1A8 = 1;
        }
        if (self->timerA0 == 440) {
            fn_800F93A4(player, 0x7B, 0, 0, 5);
            fn_8018B2E8(0x416, 300);
            self->stateCC++;
        }
    case 8:
        if (self->timerA0 == 280) {
            fn_800F93A4(player, 0x7C, 0, 0, 5);
        }
        if (self->timerA0 == 260) {
            fn_8018B2E8(0x417, 260);
            self->stateCC++;
        }
    case 9:
        if (self->timerA0 == 20) {
            player->flags17C &= ~0x00800000;
            player->flags17C |= 0x01100000;
            fn_800F93A4(player, 0x7D, 0, 0, 5);
        }
        if (self->timerA0 == 5) {
            player->flags17C &= ~0x01000000;
            player->flags17C |= 0x00900000;
            fn_800F93A4(player, 0x7E, 0, 0, 5);
        }
        if (--self->timerA0 < -35) {
            self->timerA0 = 220;
            fn_800F93A4(player, 0x7F, 0, 0, 0);
            self->stateCC++;
        }
        break;
    case 10:
        if (self->timerA0 == 80) {
            GAME->flags118 &= ~0x10000000;
            fn_801899D0();
        }
        if (self->timerA0 == 200) {
            fn_8018B2E8(0x418, 340);
            self->value1A8 = 2;
        }
        if (self->timerA0 == 135) {
            player->flags17C &= ~0x00800000;
            player->flags17C &= ~0x00100000;
            player->flags17C |= 0x01200000;
            fn_800F93A4(player, 0x80, 0, 0, 5);
        }
        if (self->timerA0 == 91) {
            fn_800F93A4(player, 0x81, 0, 1, 5);
        }
        if (--self->timerA0 < 0) {
            self->value1A0 = 0;
            self->timerA0 = 1620;
            self->stateCC++;
        }
        break;
    case 11:
        if (self->timerA0 == 1540) {
            player->flags17C |= 0x00900000;
            player->flags17C &= ~0x01000000;
            player->flags17C &= ~0x00200000;
            fn_800F93A4(player, 0x82, 0, 1, 60);
        }
        if (self->value1A0 == 0) {
            self->value1A0 = 1;
        }
        if (self->timerA0 == 1590) {
            fn_8018B2E8(0x419, 340);
        }
        if (self->timerA0 == 1380) {
            fn_8018B2E8(0x41A, 350);
            self->stateCC++;
        }
    case 12:
        if (self->timerA0 == 1080) {
            fn_8018B2E8(0x41B, 310);
            self->stateCC++;
        }
    case 13:
        if (self->timerA0 == 650) {
            fn_8018B2E8(0x41C, 340);
            self->stateCC++;
        }
    case 14:
        if (self->timerA0 == 380) {
            fn_8018B2E8(0x41D, 340);
            self->stateCC++;
        }
    case 15:
        if (self->timerA0 == 260) {
            fn_8018B2E8(0x41E, 60);
        }
        if (--self->timerA0 < 140) {
            self->state91++;
        }
        break;
    }
}
