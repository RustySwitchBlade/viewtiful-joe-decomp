#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FA104[];
extern const f32 lbl_801FA108[];
extern const f32 lbl_801FA10C[];

int fn_800E348C(GameEntity *, s32, s32, s32, s32);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);

void fn_8004C728(GameEntity *e) {
    u8 state = e->state93;
    s32 index = (*(u16 *)((u8 *)e + 0x98) & 3) << 2;
    f32 dt = lbl_803381B0->value52484;

    switch (state) {
    case 0:
        fn_800E348C(e, 2, index, 5, 6);
        e->value7D6 = 0;
        e->valueA4 = lbl_801FA104[0];
        e->state93++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, -(dt * lbl_801FA108[0]), e->transform.rotation.y);
        e->valueA4 -= dt;
        if (e->valueA4 < lbl_801FA10C[0])
            fn_800FE8D8(e, 1, 1, 1, 0);
        break;
    default:
        break;
    }
}
