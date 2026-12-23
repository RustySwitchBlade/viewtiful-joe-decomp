#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800E9668(GameTransform *, const GameVec3 *);
int fn_80129E1C(GameEntity *, int, int);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800A26D0(GameEntity *);

/* Runs state93 through 0-7: sets the facing angle from the player's z (0, 1), makes four 0x128
   objects (2), moves at valueA8, which falls each frame (3), moves at speed 8 until valueA4 reaches
   30 (4, 5), then moves at speed 4 and, once fn_800E36CC returns nonzero, calls fn_800FE8C0 (6, 7). */
void fn_8005B2CC(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    u32 i;

    switch (e->state93) {
    case 0:
        fn_800E348C(e, 0x12, 3, 0x14, 4);
        if (player->transform.position.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->flags7A8 |= 0x10;
        e->state93++;
    case 1:
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e) != 0) {
            e->state93++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x13, 0, 0x11, 2);
        e->value796 = 0;
        e->flags8C &= ~0x8000;
        e->valueA4 = 0.0f;
        e->valueA8 = 21.0f;
        fn_80129E1C(e, 0xC, 0);
        for (i = 0; i < 4; i++) {
            object = fn_800C503C(0x128, 1, e->value84, 2);
            if (object != NULL) {
                object->value9C = 0.02f;
                object->valueD4 = i * 30;
                object->flagsD0 |= 0x2000;
            }
        }
        e->state93++;
    case 3:
        fn_800E36CC(e);
        fn_800FE808(e, e->valueA8 * step, e->transform.rotation.y);
        e->valueA4 += step;
        e->valueA8 -= step;
        if (e->valueA4 >= 6.0f || e->valueA8 <= 0.0f) {
            e->state93++;
        }
        break;
    case 4:
        fn_800E348C(e, 0xA, 0, 5, 2);
        e->valueA4 = 0.0f;
        e->state93++;
    case 5:
        fn_800E36CC(e);
        fn_800FE808(e, step * 8.0f, e->transform.rotation.y);
        e->valueA4 += step;
        if (e->valueA4 >= 30.0f) {
            e->state93++;
        }
        break;
    case 6:
        fn_800E348C(e, 0xB, 0, 0, 6);
        e->value796 = 0;
        e->flags8C |= 0x8000;
        e->state93++;
    case 7:
        e->flags7A8 &= ~0x10;
        if (fn_800E36CC(e) != 0) {
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            fn_800FE8C0(e, 1, 0);
        }
        fn_800FE808(e, step * 4.0f, e->transform.rotation.y);
        break;
    }
}
