#include "game.h"
#include "game_entity.h"
extern const f32 lbl_801F9CD4[];
extern const f32 lbl_801F9CD8[];
extern const f32 lbl_801F9CDC[];
extern const f32 lbl_801F9CE0[];
extern const f32 lbl_801F9CE4[];
extern const f32 lbl_801F9CE8[];
extern const f32 lbl_801F9CEC[];
extern const f32 lbl_801F9CF0[];
extern const f32 lbl_801F9CF4[];
extern const f32 lbl_801F9CF8[];
s32 fn_800E348C(GameEntity *e, int a, int b, int c, int d);
s32 fn_80129E1C(GameEntity *e, int a, int b);
int fn_800E36CC(GameEntity *e);
int fn_800E95A8(GameEntity *e, GameEntity *other);
void fn_800FE8C0(GameEntity *e, int a, int b);
GameEntity *fn_800C503C(int a, int b, int c, int d);
void fn_80048200(GameEntity *e) {
    u8 state = e->state92;
    GameEntity *player = &lbl_802C6280;
    u8 *transform = (u8 *)e + 0xCC;
    GameEntity *obj;
    switch (state) {
    case 0: {
        fn_800E348C(e, 19, 0, 1, 4);
        fn_80129E1C(e, 30, 0);
        *(u8 *)((u8 *)e + 0x7D5) = 1;
        e->state92++;
    }
    case 1: {
        if (fn_800E36CC(e) == 0 && fn_800E95A8(e, player) == 0) {
        } else {
            *(u8 *)((u8 *)e + 0x7D5) = 0;
            e->value7C4 = lbl_801F9CD4[0];
            fn_800FE8C0(e, 1, 1);
        }

        if (*(f32 *)(transform + 0x28) == lbl_801F9CD8[0] || *(f32 *)(transform + 0x28) == lbl_801F9CDC[0] || *(f32 *)(transform + 0x28) == lbl_801F9CE0[0] || *(f32 *)(transform + 0x28) == lbl_801F9CE4[0] || *(f32 *)(transform + 0x28) == lbl_801F9CE8[0]) {
            fn_80129E1C(e, 29, 0);
            obj = fn_800C503C(0x2DD, 1, *(u32 *)((u8 *)e + 0x84), 3);
            if (obj != 0) {
                register f32 a __asm__("fr11") = lbl_801F9CEC[0];
                register f32 b __asm__("fr0") = lbl_801F9CF0[0];
                register f32 c __asm__("fr13") = lbl_801F9CF4[0];
                register f32 d __asm__("fr12") = lbl_801F9CF8[0];
                *(f32 *)((u8 *)obj + 0x5C) = a;
                *(f32 *)((u8 *)obj + 0x40) = b;
                *(f32 *)((u8 *)obj + 0x98) = c;
                *(f32 *)((u8 *)obj + 0x238) = d;
                *(s16 *)((u8 *)obj + 0xD4) = -1;
            }
        }
        if (*(f32 *)(transform + 0x28) == lbl_801F9CE4[0] || *(f32 *)(transform + 0x28) == lbl_801F9CE8[0])
            fn_80129E1C(e, 30, 0);
        break;
    }
    default:
        break;
    }
}
