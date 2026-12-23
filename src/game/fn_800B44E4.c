#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 pad0[0xC];
    u32 valueC;
} Resource;

/* The Game field at 0x5AC, which game.h does not name. */
typedef struct {
    u8 pad0[0x5AC];
    Resource *resource5AC;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

extern void (*lbl_8021E524[])(GameEntity *);
void fn_800A1B68(GameEntity *);
void fn_800B33B8(GameEntity *);

/* Swaps bit 0x10 of flags8C for 0x9700 and makes sure 0x8000 is set, clears timer7DC and two bits of flags7A8, sets
 * value168 from Game+0x5AC and calls the handler for state91. */
void fn_800B44E4(GameEntity *e)
{
    if (e->flags8C & 0x10) {
        e->flags8C |= 0x9700;
        e->flags8C &= ~0x10;
    }
    if (!(e->flags8C & 0x8000)) {
        e->flags8C |= 0x8000;
    }
    if (e->state1041 == 1) {
        fn_800B33B8(e);
    }
    e->timer7DC = 0.0f;
    fn_800A1B68(e);
    e->flags7A8 &= ~0x100;
    e->flags7A8 &= ~0x20;
    e->value168 = GAME->resource5AC->valueC;
    lbl_8021E524[e->state91](e);
}
