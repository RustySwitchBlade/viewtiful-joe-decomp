#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0xD8];
    GameEntity *entityD8;
    GameEntity *entityDC;
} Ctl;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x118];
    u32 flags118;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

extern GameEntity lbl_802C6280;

void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* Sets and clears flags of the main work area, the player and the controller's two objects, then
   passes the controller to fn_8019CF9C. */
void fn_80142D44(Ctl *e) {
    GameEntity *player = &lbl_802C6280;

    GAME_WORDS->flags118 |= 0x1800;
    lbl_803381B0->flagsA80 &= ~0x02000000;
    lbl_803381B0->flagsA80 &= ~0x00080000;
    player->flags8C |= 0x1000;
    e->entityD8->flags7A8 |= 0x80000000;
    e->entityDC->flags7A8 |= 0x80000000;
    fn_8018A744(e, 0);
    lbl_803381B0->flagsC5C |= 0x01000000;
    fn_8019CF9C(e);
}
