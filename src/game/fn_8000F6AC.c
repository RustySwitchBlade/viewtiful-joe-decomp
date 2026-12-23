#include "game.h"

#define GAME lbl_803381B0

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
int fn_80129E1C(GameEntity *, int, int);
void fn_800A26D0(GameEntity *);
void fn_800A1924(GameEntity *, const GameVec3 *, const GameVec3 *, int, int);
void fn_800A0C40(GameEntity *, const GameVec3 *, int, f32);
void fn_80018CF0(GameEntity *, int, int);
void fn_800A1B68(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);

/* An entity state machine run by state92: sets timer7DC to 240 if it is not positive and sets the
   entity up (0), then takes value52484 off the timer each call and leaves through fn_800FE8C0 once
   it is not positive (1). */
void fn_8000F6AC(GameEntity *e) {
    GameVec3 a;
    GameVec3 b;
    f32 step = GAME->value52484;
    u32 variant = (e->flags98 & 3) * 15;
    u32 n = (e->flags98 & 3) + 4;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x2B, variant, 1, n);
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x3B, 0);
        } else {
            fn_80129E1C(e, 7, 0);
        }
        if (e->timer7DC <= 0.0f) {
            e->timer7DC = 240.0f;
        }
        e->flags7A8 |= 0x100;
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        e->flags7A8 &= ~0x10;
        e->state830 = 0;
        e->alpha277 = 0xFF;
        e->flags8C &= ~0x10;
        e->flags8C |= 0x9700;
        a.x = 0.0f;
        a.y = 30.0f;
        a.z = 0.0f;
        b.x = 30.0f;
        b.y = 0.0f;
        b.z = 60.0f;
        fn_800A1924(e, &a, &b, 4, 1);
        a.x = 0.0f;
        a.y = e->value7C * 110.0f;
        a.z = 0.0f;
        fn_800A0C40(e, &a, 1, 2.0f);
        fn_80018CF0(e, 1, 1);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->timer7DC -= step;
        if (e->timer7DC <= 0.0f) {
            fn_800A26D0(e);
            fn_800A1B68(e);
            e->timer7DC = 0.0f;
            e->flags7A8 &= ~0x100;
            fn_80018CF0(e, 0, 0);
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}
