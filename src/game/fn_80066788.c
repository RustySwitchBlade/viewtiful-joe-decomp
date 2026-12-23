#include "game.h"
#include "game_entity.h"
extern f32 lbl_80338110;
s32 fn_80067DD0(GameEntity *);
s32 fn_80067EB8(GameEntity *);
s32 fn_8012A688(void *, s32, GameEntity *, s32, s32);
f32 fn_800E90EC(const GameVec3 *, const GameVec3 *);
f32 sqrtf(f32);
s32 fn_800FE8C0(GameEntity *, s32, s32);

void fn_80066788(GameEntity *e) {
    register f32 timer __asm__("fr12");
    f32 distance;
    GameEntity *global = (GameEntity *)&lbl_802C6280;
    fn_80067DD0(e);
    switch (e->state92) {
    case 0:
        if (e->state94 == 0x97) fn_8012A688((u8 *)e + 0xB44, 5, e, 0, 0);
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 1:
        fn_80067EB8(e);
        distance = sqrtf(fn_800E90EC(&e->transform.position, &global->transform.position));
        timer = e->valueA4;
        timer += lbl_80338110;
        e->valueA4 = timer;
        { register f32 lo __asm__("fr0") = 300.0f;
        if (distance >= lo) {
            if (distance <= 1300.0f) goto trigger;
        } }
        if ((timer >= 120.0f)) goto trigger;
        break;
trigger:
        fn_800FE8C0(e, 1, 0);
        break;
    }
}
