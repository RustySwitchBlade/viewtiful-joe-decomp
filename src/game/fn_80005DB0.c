#include "game.h"
#include "game_entity.h"

/* The part of the game state read here. */
typedef struct {
    u8 pad0[0x4C2E0];
    u32 active4C2E0[1]; /* one bit per world object; at most 10 words, as another table starts at 0x4C308 */
} GameView;

int fn_800EA708(GameEntity **entities, u32 flags, int limit);
void fn_80005E84(GameEntity *entity, int step);
void fn_80006260(GameWorldObject *object, int step);

/* Passes step to fn_80005E84 for every entity fn_800EA708 lists with flags 3, then to fn_80006260 for every active
   world object. */
void fn_80005DB0(s32 step)
{
    GameEntity *entities[256];
    u32 *active = ((GameView *)lbl_803381B0)->active4C2E0;
    s16 i;
    int count;

    for (i = 0, count = fn_800EA708(entities, 3, 0); i < count; i++) {
        fn_80005E84(entities[i], step);
    }
    for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            fn_80006260(&lbl_803381B0->worldObjects[i], step);
        }
    }
}
