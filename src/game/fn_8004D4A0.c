#include "game.h"
#include "game_entity.h"

typedef void (*GameCallback)(GameEntity *);
extern GameCallback volatile lbl_802170DC[];

void fn_8004D4A0(GameEntity *arg0) {
    GameEntity *e = arg0;
    if (e->flags8C & 0x10)
        e->flags8C = (e->flags8C | 0x9700) & ~0x10;
    e->flags7A8 &= ~0x100;
    e->flags7A8 &= ~0x20;
    lbl_802170DC[e->state91](e);
}
