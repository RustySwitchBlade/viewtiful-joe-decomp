#include "game.h"
int fn_800EA898(GameEntity **entities, u32 flags, int limit);
void fn_800D84C0(void *);

void fn_800D8618(void) {
    GameEntity *entities[256];
    int count = fn_800EA898(entities, 1, 0);
    s16 i = 0;
    while (i < count) {
        u8 *entity = (u8 *)entities[i];
        u8 state = entity[0x97];
        if (state == 1 || state == 3) {
            *(u32 *)(entity + 0xF90) = 0;
            *(u32 *)(entity + 0xF9C) = 0;
        }
        i = (s16)(i + 1);
    }
}
