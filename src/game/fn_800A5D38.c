#include "game_entity.h"
#include "game.h"

void fn_800E348C(GameEntity *e, s32 a, s32 b, s32 c, s32 d);
s32 fn_800E36CC(GameEntity *e);

void fn_800A5D38(GameEntity *e) {
    Game *game = lbl_803381B0;
    u32 mode;
    u32 alpha;
    register u8 state asm("r9");
    e->valueA4 += game->value52484;
    mode = *(u32 *)((u8 *)game + 0xaa4);
    if (mode & 0x40000000) e->flags8C &= ~4;
    else e->flags8C |= 4;
    state = e->state92;
    switch (state) {
    case 0:
        fn_800E348C(e, 0, 0, 1, 3);
        e->alpha277 += 0x80;
        if (e->alpha277 > 0x80) {
            e->alpha277 = 0x80;
            e->state92++;
        }
    case 1:
        if ((*(u16 *)((u8 *)e->link106C + 0x9b4) & 2) == 0) e->state92 = 2;
        break;
    case 2:
        alpha = e->alpha277;
        if (alpha <= 0x1d) {
            e->alpha277 = 0;
            e->state92++;
        } else {
            e->alpha277 = alpha - 0x1e;
        }
        break;
    case 3:
        e->flags7A8 |= 0x80000000;
        break;
    }
    fn_800E36CC(e);
}
