#include "game.h"

typedef struct GameTimers {
    u8 pad0[0x524AC];
    s32 timer524AC;
} GameTimers;
#define TIMERS ((GameTimers *)lbl_803381B0)

void fn_8018996C(void *, u32);
u32 fn_8019D630(void);

/* Counts timer524AC down. Once it is below zero, calls fn_8018996C for the player with 15 and then 14, and
   restarts the timer at 10 to 69 (the 3 to 7 written between the two calls is overwritten). */
void fn_80189B14(void)
{
    GameEntity *player = &lbl_802C6280;

    if (--TIMERS->timer524AC < 0) {
        fn_8018996C(player, 15);
        TIMERS->timer524AC = (u8)(fn_8019D630() % 5) + 3;
        fn_8018996C(player, 14);
        TIMERS->timer524AC = (u8)(fn_8019D630() % 60) + 10;
    }
}
