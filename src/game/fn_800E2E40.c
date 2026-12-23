#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Node {
    s32 x0;
    s32 x4;
    s16 x8;
    s16 xA;
    s32 xC;
    struct Node *next;
    struct Node *prev;
} Node;

void fn_800E2E40(void)
{
    Game *game = lbl_803381B0;
    s16 i;
    for (i = 0; i < AT(u32, game, 0x60) - 1; i++) {
        AT(Node *, game, 0x2C)[i].x8 = 0;
        AT(Node *, game, 0x2C)[i].xC = 0;
        AT(Node *, game, 0x2C)[i].x4 = 0;
        AT(Node *, game, 0x2C)[i].next = &AT(Node *, game, 0x2C)[i + 1];
        AT(Node *, game, 0x2C)[i + 1].prev = &AT(Node *, game, 0x2C)[i];
    }
    {
        /* A new variable: reusing `game` gives other registers. */
        Game *g = lbl_803381B0;
        AT(Node *, g, 0x2C)[i].prev = 0;
        AT(Node *, g, 0x2C)[AT(u32, g, 0x60) - 1].next = 0;
        AT(s32, g, 0x4E180) = 0;
        AT(Node *, g, 0x4E184) = AT(Node *, g, 0x2C);
    }
}
