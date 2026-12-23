/* A state machine built like fn_8000EFD8: sets rotation.y to 0 or PI by which side of lbl_802C6280 the
   entity is on along z and sets its speeds (0), then moves it with fn_800FE808 while adding to value7EC,
   until valueF4 passes 10 (1) and until value7EC is at most 6 * step (2, 3). Advances when fn_800E36CC
   returns nonzero (4; 5, 6), then moves it again (7, 8). In every state it leaves through fn_800FE8D8
   once it is at or below referenceY with state7E7 clear. */
#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f
#define GAME lbl_803381B0
#define PLAYER (&lbl_802C6280)

extern u8 lbl_80214510[];

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
int fn_80129E1C(GameEntity *, int, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800A26D0(GameEntity *);
void fn_800FE8D8(GameEntity *, int, int, int, int);

void fn_800528A8(GameEntity *e) {
    f32 step = GAME->value52484;
    GameEntity *p = PLAYER;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 3, 0, 0x10, 6);
        if (p->transform.position.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state7E7 = 1;
        e->value7EC = 12.8f;
        e->speed7F0 = -5.6f;
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 = 0x82000101;
        } else {
            e->flags7E8 = 0x81000101;
        }
        e->state92++;
    case 1:
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->valueF4 > 10.0f) {
            e->state92++;
        }
        fn_800E36CC(e);
        break;
    case 2:
        fn_800E348C(e, 0x16, 0, 0x11, 6);
        e->state92++;
    case 3:
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->value7EC <= step * 6.0f) {
            e->state92++;
        }
        fn_800E36CC(e);
        break;
    case 4:
        e->value7EC = step * 1.8f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 5:
        fn_800E348C(e, 0x17, 0, 0x10, 6);
        e->state92++;
    case 6:
        e->value7EC += step * 1.4f;
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 7:
        fn_800E348C(e, 0x18, 0, 0x10, 6);
        fn_80129E1C(e, 2, 0);
        fn_80129E1C(e, 0xD, 0);
        e->flags8C &= ~0x8000;
        e->value796 = 0;
        e->speed7F0 = 12.0f;
        e->state92++;
    case 8:
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80214510);
        } else {
            e->flags8C |= 0x8000;
        }
        e->value7EC += step * 1.4f;
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        fn_800E36CC(e);
        break;
    }
    if (e->transform.position.y <= e->referenceY && e->state7E7 == 0) {
        e->flags8C |= 0x8000;
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        fn_800FE8D8(e, 1, 1, 1, 0);
    }
}
