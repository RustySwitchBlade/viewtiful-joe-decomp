#include "game.h"

void fn_800D907C(void) {
    GameEntity *entities[256];
    int count = fn_800EA708(entities, 3, 0);
    s16 i = 0;
    while (i < count) {
        u8 *entity = (u8 *)entities[i];
        if (*(u8 *)(entity + 0x15B) == 0)
            *(u32 *)(entity + 0x8C) &= ~(1 << 11);
        i = (s16)(i + 1);
    }
}
