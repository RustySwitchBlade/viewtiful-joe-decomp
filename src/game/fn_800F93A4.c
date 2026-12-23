#include "game.h"

typedef struct ActionTable {
    u8 pad0[0xC];
    u32 valueC;
    u8 pad10[0x24 - 0x10];
    u32 value24;
} ActionTable;

typedef struct GameView {
    u8 pad0[0x5AC];
    ActionTable *table5AC;
} GameView;

typedef struct Player {
    u8 pad0[0x168];
    u32 value168;
} Player;

#define G ((GameView *)lbl_803381B0)

s32 fn_800E348C(Player *player, u32 action, s32, s32, s32);

/* Sets value168 from the table at Game+0x5AC and passes the action on to fn_800E348C. Actions from 0x70 up count from
   0 again and use the table's second value, unless that is 0. */
void fn_800F93A4(Player *player, u32 action, s32 a, s32 b, s32 c)
{
    if (action > 0x6F) {
        action -= 0x70;
        if (G->table5AC->value24 != 0) {
            player->value168 = G->table5AC->value24;
        }
    } else {
        player->value168 = G->table5AC->valueC;
    }
    fn_800E348C(player, action, a, b, c);
}
