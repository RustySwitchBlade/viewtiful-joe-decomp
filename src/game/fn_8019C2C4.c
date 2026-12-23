#include "game.h"

int fn_800EA708(GameEntity **, u32, int);
void fn_8019C5C0(GameEntity *);
void fn_8019C7CC(GameEntity *);
void fn_8019C444(GameEntity *);
void fn_8019C964(GameEntity *);

void fn_8019C2C4(GameEntity *owner) {
    GameEntity *items[256];
    s32 count = fn_800EA708(items, 1, 0);
    s32 i;

    for (i = 0; i < count; i++) {
        GameEntity *e = items[i];
        if (*(void **)((u8 *)e + 0x250) != owner) continue;
        switch (*(u8 *)((u8 *)e + 0x97)) {
        case 3:
            fn_8019C5C0(e);
            break;
        case 4:
            fn_8019C7CC(e);
            break;
        case 2:
            fn_8019C444(e);
            break;
        case 5:
            fn_8019C964(e);
            break;
        }
    }
}
