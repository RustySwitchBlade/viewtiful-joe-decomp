#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xD8 - 0x9E];
    GameEntity *actorD8;
} Ctl;

s32 fn_8011825C(s32);
void fn_800D8464(GameEntity *, s32);
void fn_800050EC(s32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8018B2E8(s32, s32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_801598F8(void);
void fn_801599D0(void);
void fn_800FE8C0(Ctl *, s32, s32);

/* Steps the actor at 0xD8 and the player through a sequence indexed by state92; the last step
 * advances state91. Step 0 continues into step 1. */
void fn_8015A6E8(Ctl *e)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actorD8;

    switch (e->state92) {
    case 0:
        e->state92++;
        /* fall through */
    case 1:
        fn_800D8464(&lbl_802C6280, fn_8011825C(10));
        fn_800050EC(0, 0, 0);
        fn_800F93A4(player, 0x89, 0, 0, 5);
        fn_8018B2E8(0x40E, 224);
        fn_801598F8();
        e->timer9C = 0;
        e->state92++;
        break;
    case 2:
        e->timer9C++;
        if (player->flags174 & 0x10000) {
            e->state92++;
        }
        break;
    case 3:
        fn_800E348C(actor, 0x1D, 0, 0, 5);
        fn_800050EC(0, 0, 0);
        fn_801599D0();
        e->timer9C = 0;
        e->state92++;
        break;
    case 4:
        if (++e->timer9C == 213) {
            e->state92++;
        }
        break;
    case 5:
        fn_800D8464(player, fn_8011825C(12));
        fn_8018B2E8(0x40F, 127);
        fn_800F93A4(player, 0x8A, 0, 0, 0);
        fn_801598F8();
        e->timer9C = 0;
        e->state92++;
        break;
    case 6:
        e->timer9C++;
        if (player->flags174 & 0x10000) {
            fn_800FE8C0(e, e->state90, ++e->state91);
        }
        break;
    }
}
