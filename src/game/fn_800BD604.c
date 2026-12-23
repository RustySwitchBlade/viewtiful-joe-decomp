#include "game.h"

extern const f32 lbl_80200110[];
extern const f32 lbl_80200114[];
extern const f32 lbl_80200118[];
extern const f32 lbl_8020011C[];
extern const f32 lbl_80200120[];
extern void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800BD604(GameEntity *e) {
    u8 state = e->state95;
    register u32 mask __asm__("r9") = 0xFFEFF8FF;
    register f32 c110 __asm__("fr13") = lbl_80200110[0];
    register f32 c114 __asm__("fr0") = lbl_80200114[0];

    e->flags8C = (e->flags8C & mask) | 0x50;
    e->alpha277 = 0x20;
    e->transform.position.z = c114;
    e->transform.rotation.y = c110;
    switch (state) {
    case 0:
        e->transform.rotation.z = c110;
        break;
    case 1:
        e->transform.rotation.z = lbl_80200118[0];
        break;
    case 2:
        e->transform.rotation.z = lbl_8020011C[0];
        break;
    case 3:
        e->transform.rotation.z = lbl_80200120[0];
        break;
    }
    fn_800FE8C0(e, 1, 0);
}
