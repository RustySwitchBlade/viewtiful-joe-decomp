/* A state machine built like fn_800528A8. It plays an animation and waits for it to end (0, 1; 2, 3), adds the
   step to valueA4 until that passes 25 (4), creates object 0x128 and calls fn_80052C64 with two points (5, 6),
   adds to valueA4 until it passes 30 (7), plays two more animations (8, 9; 10, 11) and leaves through
   fn_800FE8C0 or fn_800FE8D8. States 2 and 10 swap a pair of flags17C bits chosen by state95. */
#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f
#define GAME lbl_803381B0
#define PLAYER (&lbl_802C6280)

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
int fn_80129E1C(GameEntity *, int, int);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800F89C4(GameMatrix, GameVec3);
void fn_80052C64(GameEntity *, GameMatrix, GameVec3 *, GameVec3 *);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);

void fn_80052DE0(GameEntity *e) {
    f32 step = GAME->value52484;
    GameEntity *p = PLAYER;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x87, 0, 0, 4);
        if (p->transform.position.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->valueA4 = 0.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x88, 0, 0, 6);
        if (e->state95 == 1) {
            e->flags17C &= ~0x8000;
            e->flags17C |= 0x4000;
        } else {
            e->flags17C &= ~0x2000;
            e->flags17C |= 0x1000;
        }
        e->valueA4 = 0.0f;
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 > 25.0f) {
            e->state92++;
        }
        break;
    case 5: {
        GameMatrix m;
        GameVec3 muzzle;
        GameVec3 aim;
        GameWorldObject *object;

        fn_800E348C(e, 0x8E, 0, 0, 2);
        fn_80129E1C(e, 0x17, 0);
        object = fn_800C503C(0x128, 1, e->value84, 8);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position.x = -120.0f;
            object->position.z = 40.0f;
            object->vector58.y = 0.5f;
            object->value9C = 0.08f;
            object->valueD4 = 10;
        }
        fn_800F89C4(m, e->transform.rotation);
        /* Both arms are the same in the original: it compares state95 and does not branch on it. */
        if (e->state95 == 1) {
            muzzle.x = -9.0f;
            muzzle.y = 83.0f;
            muzzle.z = 91.0f;
            aim.x = muzzle.x;
            aim.y = muzzle.y;
            aim.z = muzzle.z + 100.0f;
        } else {
            muzzle.x = -9.0f;
            muzzle.y = 83.0f;
            muzzle.z = 91.0f;
            aim.x = muzzle.x;
            aim.y = muzzle.y;
            aim.z = muzzle.z + 100.0f;
        }
        fn_80052C64(e, m, &muzzle, &aim);
        e->state92++;
    }
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 7:
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->state92++;
        }
        break;
    case 8:
        fn_800E348C(e, 0x8B, 0, 0, 2);
        e->valueA4 = 0.0f;
        e->state92++;
    case 9:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        break;
    case 10:
        fn_800E348C(e, 0x8C, 0, 0, 2);
        if (e->state95 == 1) {
            e->flags17C |= 0x8000;
            e->flags17C &= ~0x4000;
        } else {
            e->flags17C |= 0x2000;
            e->flags17C &= ~0x1000;
        }
        e->state92++;
    case 11:
        if (fn_800E36CC(e) != 0) {
            if (e->state94 == 0xAE) {
                fn_800FE8C0(e, 1, 1);
            } else {
                fn_800FE8D8(e, 1, 1, 1, 0);
            }
        }
        break;
    }
}
