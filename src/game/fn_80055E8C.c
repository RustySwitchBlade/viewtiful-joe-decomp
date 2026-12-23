#include "game.h"
extern const f32 lbl_801FA90C[];
extern const f32 lbl_801FA910[];
s32 fn_800A0780(GameEntity *e, int a);
void fn_800F947C(int a, void *b, u8 c);
void fn_80129E1C(GameEntity *e, int a, int b);
void fn_801208B0(void *handle);
s32 fn_80129D10(int a, int b);
void *fn_800C513C(int a, int b, void *c);
void fn_800A3B84(GameEntity *e);
void fn_800A1198(GameEntity *e);

void fn_80055E8C(GameEntity *e) {
    GameEntity *o;
    u32 raw;
    register u32 check asm("r0");
    register u32 arg asm("r4");
    void *handle;
    raw = e->state95 - 3;
    check = (u8)raw;
    if (check <= 4) {
        arg = check;
        e->state95 = raw;
        if (fn_800A0780(e, arg) != 0) {
            fn_800F947C(0, &e->transform.position, *((u8 *)e + 0x831));
        }
    }
    fn_80129E1C(e, 2, 0);
    e->value78 = lbl_801FA90C[0];
    e->value7C = lbl_801FA90C[0];
    e->scale80 = lbl_801FA90C[0];
    handle = e->handle800;
    if (handle == 0) {
        fn_801208B0(0);
        e->handle800 = handle;
    }
    fn_80129D10(0, 0x6F);
    fn_800C513C(0x120, 1, &e->vector19C);
    fn_80129D10(0, 0x70);
    o = fn_800C513C(0x126, 1, &e->vector19C);
    if (o != 0) {
        *(f32 *)((u8 *)o + 0x9C) = lbl_801FA910[0];
        (*(u32 *)((u8 *)o + 0xD0)) |= 0x2000;
    }
    e->flags8C &= 0xFFFF6FFF;
    e->flags7A8 |= 0x80000000;
    fn_800A3B84(e);
    fn_800A1198(e);
}
