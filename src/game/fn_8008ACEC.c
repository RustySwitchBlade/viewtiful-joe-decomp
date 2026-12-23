#include "game.h"
#include "game_entity.h"
extern void (*lbl_8021BCB4[])(GameEntity *);
void fn_800E9730(s32, f32 *, s32, s32);
void fn_8008ACEC(GameEntity *e) {
    f32 p[3];
    lbl_8021BCB4[*((u8 *)e + 0x91)](e);
    p[0] = *(f32 *)((u8 *)e + 0x60) - *(f32 *)((u8 *)e + 0x25C);
    p[1] = *(f32 *)((u8 *)e + 0x64) - *(f32 *)((u8 *)e + 0x260);
    p[2] = *(f32 *)((u8 *)e + 0x68) - *(f32 *)((u8 *)e + 0x264);
    fn_800E9730(*(s32 *)((u8 *)e + 0x304), p, 1, 1);
}
