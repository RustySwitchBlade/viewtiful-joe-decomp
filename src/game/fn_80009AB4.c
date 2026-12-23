#include "game.h"

GameEntity *fn_80009AB4(GameEntity *object, const GameVec3 *first,
                        const GameVec3 *second, u32 value48,
                        u32 value4C, u32 value58, u32 value60,
                        u32 value5C) {
    u8 *base = (u8 *)object;

    *(u32 *)(base + 0x10) |= 7;
    *(u32 *)(base + 0x14) = 0;
    *(u16 *)(base + 0x60) = (u16)value60;
    *(u32 *)(base + 0x5C) = value5C;
    *(GameVec3 *)(base + 0x18) = *first;
    *(GameVec3 *)(base + 0x24) = *second;
    *(u32 *)(base + 0x48) = value48;
    *(u32 *)(base + 0x4C) = value4C;
    *(u32 *)(base + 0x58) = value58;
    return object;
}
