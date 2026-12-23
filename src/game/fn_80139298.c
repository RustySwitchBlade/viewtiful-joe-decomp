/* A stage script, keyed on the controller's state byte 0xCD. It calls fn_800F93A4 on the player with the numbers 0x74
   and 0x76, moves the player's position184.z down to 4400 in steps of 1.2, sets bit 0x40000000 of flags118, and
   in state 5 sets that z to 4525 while the state byte 0xCE is 4 and the player's angle194 to PI once value1A8 is 2.
   States 3, 5 and 6 wait for a field to change, state 7 does nothing, and state 8 advances state91. */
#include "game.h"

/* The part of the player at 0xCC. */
typedef struct PlayerPart {
    u8 pad0[0x38];
    f32 value38;
} PlayerPart;

/* The player fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0xCC];
    PlayerPart partCC;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
} Actor;

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92;
    u8 state93;
    u8 pad94[0xA0 - 0x94];
    s16 timerA0;
    u8 padA2[0xCD - 0xA2];
    u8 stateCD;
    u8 stateCE;
    u8 padCF[0x1A8 - 0xCF];
    s16 value1A8;
} Ctl;

/* The field of the main work area (lbl_803381B0) used here. */
typedef struct {
    u8 pad0[0x118];
    u32 flags118;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

void fn_800F93A4(Actor *, s32, s32, s32, s32);

void fn_80139298(Ctl *self)
{
    Actor *player = (Actor *)&lbl_802C6280;
    PlayerPart *part = &player->partCC;

    switch (self->stateCD) {
    case 0:
        fn_800F93A4(player, 0x74, 0, 1, 5);
        part->value38 = 0.6f;
        self->stateCD++;
        break;
    case 1:
        if (player->position184.z >= 4400.0f) {
            player->position184.z -= 1.2f;
        } else {
            self->stateCD++;
        }
        break;
    case 2:
        GAME->flags118 |= 0x40000000;
        self->stateCD++;
        break;
    case 3:
        if (self->state93 != 0) {
            fn_800F93A4(player, 0x76, 0, 0, 10);
            part->value38 = 1.0f;
            self->stateCD++;
        }
        break;
    case 4:
        self->stateCD++;
        /* fall through */
    case 5:
        if (self->stateCE == 4) {
            player->position184.z = 4525.0f;
        }
        if (self->value1A8 == 2) {
            self->stateCD++;
            player->angle194 = GAME_PI;
        }
        break;
    case 6:
        if (self->timerA0 < 90) {
            self->stateCD++;
        }
        break;
    case 7:
        break;
    case 8:
        self->state91++;
        break;
    }
}
