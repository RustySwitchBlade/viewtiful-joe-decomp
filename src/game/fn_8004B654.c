#include "game.h"
extern const f32 lbl_801F9FE4[];
extern const f32 lbl_801F9FE8[];
extern const f32 lbl_801F9FEC[];
extern void (*lbl_80217020[])(GameEntity *, int, f32);
int fn_800FE8C0(GameEntity *e, int a, int b);
/* Float bindings reproduce ProDG allocation; original spelling is unknown. */
void fn_8004B654(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    if (e->transform.position.y > e->referenceY + lbl_801F9FE4[0] && e->state7E7 == 0) {
        fn_800FE8C0(e, 1, 8);
    } else {
        register int near asm("r4");
        f32 dist;
        const f32 *range;
        f32 ey;
        register f32 upper asm("fr0");
        register f32 py asm("fr12");
        register f32 rv asm("fr11");
        dist = e->transform.position.z - player->transform.position.z;
        range = lbl_801F9FEC;
        if (dist < lbl_801F9FE8[0]) {
            dist = -dist;
        }
        ey = e->transform.position.y;
        py = player->transform.position.y;
        rv = range[0];
        near = 1;
        if (py - rv > ey) {
            near = 0;
        }
        upper = py + rv;
        if (upper < ey) {
            near = 0;
        }
        if (lbl_803381B0->flagsAA8 & 0x40000000) {
            e->value7C8 = lbl_801F9FE8[0];
        }
        lbl_80217020[e->state92](e, near, dist);
        if (e->state92 == 3) {
            e->value7C8 -= dt;
        }
    }
}
