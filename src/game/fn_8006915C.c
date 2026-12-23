#include "game.h"
#include "game_entity.h"
extern f32 lbl_80338110;
extern void (*lbl_80218924[])(GameEntity *);
void fn_800E9730(s32, f32 *, s32, s32);
void fn_8019D93C(GameEntity *);
void fn_8006915C(GameEntity *e) {
    f32 p[3], t;
    lbl_80218924[e->state91](e);
    t = *(f32 *)((u8 *)e + 0xA04) - lbl_80338110;
    *(f32 *)((u8 *)e + 0xA04) = t;
    if (t <= 1.1920929e-07f) *(f32 *)((u8 *)e + 0xA04) = 0.0f;
    p[0] = *(f32 *)((u8 *)e + 0x60) - *(f32 *)((u8 *)e + 0x25C);
    p[1] = *(f32 *)((u8 *)e + 0x64) - *(f32 *)((u8 *)e + 0x260);
    p[2] = *(f32 *)((u8 *)e + 0x68) - *(f32 *)((u8 *)e + 0x264);
    fn_800E9730(*(s32 *)((u8 *)e + 0x304), p, 1, 0);
    fn_8019D93C(e);
}
