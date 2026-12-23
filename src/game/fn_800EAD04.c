#include "game.h"

/* The player object, as far as this file reads it. */
typedef struct Player {
    u8 pad0[0x10E4];
    u8 value10E4;
} Player;

#define PLAYER ((Player *)&lbl_802C6280)

void fn_8019C7CC(void *);

/* Calls fn_8019C7CC when the condition that state95 selects holds: 0 value5244E is 0, 1 bit 0x08000000 of flagsA70
   is clear, 3 the player's value10E4 is set. */
void fn_800EAD04(GameEntity *e) {
    Player *player = PLAYER;

    switch (e->state95) {
    case 0:
        if (lbl_803381B0->value5244E == 0) {
            fn_8019C7CC(e);
        }
        break;
    case 1:
        if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
            fn_8019C7CC(e);
        }
        break;
    case 2:
        break;
    case 3:
        if (player->value10E4 != 0) {
            fn_8019C7CC(e);
        }
        break;
    }
}
