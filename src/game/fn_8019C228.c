#include "game.h"

void fn_801A8DA8(GameEntity *);
void fn_8019C1E8(void *);
void fn_8019C1A8(void *);
void fn_8019CE70(void *);
void fn_800E3064(void *);
void fn_8019C2C4(GameEntity *);

void fn_8019C228(GameEntity *e) {
    u32 zero;
    void *secondary;
    void *callback;
    u32 flags;
    if (e == 0) return;
    zero = 0;
    fn_801A8DA8(e);
    fn_8019C1E8(*(void **)((u8 *)e + 0x84));
    secondary = *(void **)((u8 *)e + 0xC8);
    *(void **)((u8 *)e + 0x84) = 0;
    fn_8019C1A8(secondary);
    *(void **)((u8 *)e + 0xC8) = 0;
    if (*(void **)((u8 *)e + 0x304) != 0)
        fn_8019CE70(*(void **)((u8 *)e + 0x304));
    flags = *(volatile u32 *)((u8 *)e + 0x8C);
    flags &= ~1u;
    callback = *(volatile void **)((u8 *)e + 0x77C);
    __asm__ volatile ("" : : "r" (callback) : "memory");
    *(volatile u32 *)((u8 *)e + 0x790) = zero;
    __asm__ volatile("" ::: "memory");
    *(volatile u32 *)((u8 *)e + 0x8C) = flags;
    *(volatile u32 *)((u8 *)e + 0x160) = zero;
    *(volatile u32 *)((u8 *)e + 0x164) = zero;
    *(volatile u32 *)((u8 *)e + 0x168) = zero;
    *(volatile u32 *)((u8 *)e + 0x16C) = zero;
    *(volatile u32 *)((u8 *)e + 0x78C) = zero;
    if (callback != 0)
        fn_800E3064(callback);
    fn_8019C2C4(e);
}
