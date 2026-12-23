#include "game.h"
#include "game_entity.h"

extern u8 lbl_8021D8D0[];
void fn_800DD9A0(GameEntity *e, void *a);
void fn_800A5A8C(GameEntity *, s32);
void fn_800A457C(GameEntity *e, void (*callback)(GameEntity *, s32), s32, s32, f32 scale);
s32 fn_800FE8C0(GameEntity *, s32, s32);

void fn_800A445C(GameEntity *e) {
    if ((u32)(e->state95 - 4) <= 3) {
        e->flags8C = (e->flags8C & ~0x9700) | 0x100014;
        e->value2E8 = 100.0f;
        fn_800DD9A0(e, lbl_8021D8D0);
        e->valueFAC = 5000;
        e->alpha277 = 0;
        fn_800A457C(e, fn_800A5A8C, 0, 0, 3.0f);
        e->state830 = e->value1050 = 0;
    } else {
        *(f32 *)((u8 *)e + 0x78) = 1.0f;
        *(f32 *)((u8 *)e + 0x7C) = 1.0f;
        e->flags8C = (e->flags8C & ~0x48704) | 0x101010;
        e->alpha277 = 1;
        *(f32 *)((u8 *)e + 0x80) = 1.0f;
        e->value2E8 = 10000.0f;
        e->valueFAC = 1000;
        e->valueA4 = 0.0f;
        e->flags7A8 |= 0x10;
    }
    fn_800FE8C0(e, 1, e->state95);
}
