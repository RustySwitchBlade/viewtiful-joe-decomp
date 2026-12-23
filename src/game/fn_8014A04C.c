#include "game.h"
void fn_8014A04C(GameEntity* entity) {
    if (*(u8*)((u8*)entity + 0xCD) == 0) {
        (*(u8*)((u8*)entity + 0xCD))++;
    }
}
