#include "game.h"
#include "game_entity.h"
extern void (*lbl_8021BF30[])(GameEntity *);
extern char lbl_8021BEC0[], lbl_8021BEF8[];
s32 fn_800DD9A0(GameEntity *, const char *);
void fn_8019C5C0(GameEntity *);
void fn_800DD4C4(GameEntity *);
void fn_8008E820(GameEntity *e) {
    u8 *work = (u8 *)e + 0x5E8;
    u16 timer;
    lbl_8021BF30[*((u8 *)e + 0x90)](e);
    if (*(s16 *)(work + 0x100) > 0) *(s16 *)((u8 *)e + 0x9C) = 0x3C;
    timer = *(u16 *)((u8 *)e + 0x9C);
    *(s16 *)((u8 *)e + 0x9C) = timer - 1;
    if ((s16)timer <= 0) {
        *(s16 *)((u8 *)e + 0x9C) = 0;
        fn_800DD9A0(e, lbl_8021BEC0);
        fn_800DD9A0(e, lbl_8021BEF8);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_8019C5C0(e);
        return;
    }
    fn_800DD4C4(e);
}
