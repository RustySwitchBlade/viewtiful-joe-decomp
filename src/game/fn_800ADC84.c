#include "game.h"

void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);

/* While index9B8 is 0 to 2, calls fn_800FE8C0(entity, 1, 2) if flags9B6 is 0 and raises it, else calls it with
   (entity, 1, 15), and returns 1. Otherwise returns 0. fn_800ADB88 clears flags9B6 when index9B8 changes to
   1 or 2. */
s32 fn_800ADC84(GameEntity *entity)
{
    entity->countFB4 = 0;
    switch (entity->index9B8) {
    case 0:
    case 1:
    case 2:
        if (entity->flags9B6 == 0) {
            fn_800FE8C0(entity, 1, 2);
            entity->flags9B6++;
            return 1;
        }
        fn_800FE8C0(entity, 1, 15);
        return 1;
    }
    return 0;
}
