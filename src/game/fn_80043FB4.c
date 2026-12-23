#include "game.h"
extern void (*lbl_80216B6C[])(GameEntity *);
void fn_80043FB4(GameEntity *e)
{
    e->flags8C &= 0xFDEFFFEF;
    e->flags8C |= 0x700;
    e->flags7A8 &= 0xFFFFFEFF;
    e->flags7A8 |= 1;
    e->alpha277 = 0xFF;
    lbl_80216B6C[e->state91](e);
}
