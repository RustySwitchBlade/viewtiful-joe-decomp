#include "game.h"
#include "game_entity.h"

void fn_8005D564(GameEntity* e, s32 xMode, s32 yMode) {
    register u32 flags __asm__("r0");

    if (yMode == 2) {
        flags = *(volatile u32*)((u8*)e + 0x17C);
        flags &= 0xFCFFFFFF;
    } else if (yMode == 0) {
        flags = *(volatile u32*)((u8*)e + 0x17C);
        flags = (flags | 0x02000000) & 0xFEFFFFFF;
    } else {
        flags = *(volatile u32*)((u8*)e + 0x17C);
        flags = (flags & 0xFDFFFFFF) | 0x01000000;
    }
    *(volatile u32*)((u8*)e + 0x17C) = flags;

    if (xMode == 2) {
        flags = *(volatile u32*)((u8*)e + 0x17C);
        flags &= 0xFF3FFFFF;
    } else if (xMode == 0) {
        flags = *(volatile u32*)((u8*)e + 0x17C);
        flags = (flags | 0x00800000) & 0xFFBFFFFF;
    } else {
        flags = *(volatile u32*)((u8*)e + 0x17C);
        flags = (flags & 0xFF7FFFFF) | 0x00400000;
    }
    *(volatile u32*)((u8*)e + 0x17C) = flags;
    flags = *(volatile u32*)((u8*)e + 0x17C);
    flags &= 0xFFFF3FFF;
    flags &= 0xFFFFF7FF;
    flags |= 0x1000;
    *(volatile u32*)((u8*)e + 0x17C) = flags;
}
