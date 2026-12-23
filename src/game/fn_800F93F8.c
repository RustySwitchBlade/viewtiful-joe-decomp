#include "game.h"

typedef struct GameView {
    u8 pad0[0xE4];
    s16 valueE4;
    s16 valueE6;
} GameView;

typedef struct TargetObject {
    u8 pad0[0xD7];
    u8 valueD7;
    u8 padD8[0x10B - 0xD8];
    u8 value10B;
    u8 pad10C[0x24D - 0x10C];
    u8 value24D;
} TargetObject;

typedef struct Player {
    u8 pad0[0xFB8];
    TargetObject *objectsFB8[45];
} Player;

#define G ((GameView *)lbl_803381B0)

/* Takes up to count objects from the player's array at 0xFF8, from index Game+0xE4 up to Game+0xE6: clears three bytes of
   each and moves the index on. Returns how many of count are left, or 0 when the index is negative. */
s32 fn_800F93F8(s32 count)
{
    Player *player = (Player *)&lbl_802C6280;
    TargetObject *object;

    if (count <= 0) {
        return count;
    }
    if (G->valueE4 < 0) {
        return 0;
    }
    /* Matching aid: a goto, because the original leaves the constants inside the loop. */
again:
    if (G->valueE4 >= G->valueE6) {
        return count;
    }
    object = player->objectsFB8[G->valueE4 + 16];
    if (object != NULL) {
        count--;
        object->valueD7 = 0;
        object->value10B = 0;
        object->value24D = 0;
        G->valueE4++;
    }
    if (count > 0) {
        goto again;
    }
    return count;
}
