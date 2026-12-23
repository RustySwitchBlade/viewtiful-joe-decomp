#include "game.h"

/* The fields of the game's work area this file uses that include/game.h does not name. */
typedef struct WorkArea {
    u8 pad0[0x124];
    u32 flags124;
    u8 pad128[0xAF4 - 0x128];
    s8 valueAF4;
} WorkArea;

s32 fn_80005378(s32, s32, f32);
u8 fn_800A3F44(GameEntity *e, s32 a);
void fn_800FE8C0(GameEntity *e, int a, int b);

/* Sets kind90 to 1 and state91 to 0 when valueAF4 is not -1 or flagsC5C has no 0x40000000 yet, which it then sets.
   Otherwise state92 0 starts the motion, and state92 1 moves the entity along z, turns it about x, lets it fall with
   the speed value7EC and fades it out; at an alpha of 10 or less it sets 0x80000000 in flags7A8. */
void fn_8007B5E8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    s16 fade;

    e->state830 = 0;
    if (((WorkArea *)lbl_803381B0)->valueAF4 != -1) {
        fn_800FE8C0(e, 1, 0);
        return;
    }
    if (!(lbl_803381B0->flagsC5C & 0x40000000)) {
        lbl_803381B0->flagsC5C |= 0x40000000;
        fn_800FE8C0(e, 1, 0);
        return;
    }
    switch (e->state92) {
    case 0:
        fn_800A3F44(e, 1);
        fn_80005378(2, 3, 20.0f);
        e->flags8C |= 0x10;
        e->value7EC = 10.0f;
        e->alpha277 = 255;
        e->state92++;
        break;
    case 1:
        e->transform.rotation.x += dt * 0.34906587f;
        e->transform.position.z += dt * 10.0f;
        e->value7EC -= dt * 0.9f;
        if (e->value7EC < -22.0f) {
            e->value7EC = -22.0f;
        }
        e->transform.position.y += e->value7EC * dt;
        fade = dt * 10.0f;
        if (fade <= 0) {
            fade = 1;
        }
        e->alpha277 -= fade;
        if (e->alpha277 <= 10) {
            e->flags7A8 |= 0x80000000;
            ((WorkArea *)lbl_803381B0)->flags124 |= 0x20;
        }
        break;
    }
}
