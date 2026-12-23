#include "game.h"
void fn_80176768(GameEntity* entity) {
    if (*(u8*)((u8*)entity + 0x90) == 0) {
        (*(u8*)((u8*)entity + 0x90))++;
    }
}
