#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

f32 fn_800E90EC(const GameVec3 *, const GameVec3 *);
f32 sqrtf(f32);
f64 fabs(f64);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_80068FE4(void *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
f32 fn_800E9510(const GameTransform *, const GameTransform *);
s32 fn_80192B94(void);
s16 fn_8018D420(s32);
void fn_80067D0C(GameEntity *);
void fn_80067DD0(GameEntity *);
void fn_80068610(GameEntity *, f32, f32);

/* Chooses the entity's next state91 from its horizontal distance and angle to lbl_802C6280; does nothing while the
   entity is less than 100 above referenceY. When the target is within 90 degrees and timerA04 has run out, index9B8
   steps through state 3 twice, 9 or 10 twice, then 7 or 12, and starts again. */
void fn_800663AC(GameEntity *e) {
    GameEntity *target = &lbl_802C6280;
    f32 distance;
    f32 angle;

    if (e->transform.position.y < e->referenceY + 100.0f) {
        return;
    }
    distance = sqrtf(fn_800E90EC(&e->transform.position, &target->transform.position));
    if (*(s32 *)((u8 *)e + 0x304) == target->id30C &&
        fabs(target->transform.position.y - target->referenceY) < 10.0) {
        fn_800FE8C0(e, 1, 5);
        return;
    }
    if (GAME->modeC8C == 0 && GAME->padC8D[0] == 0 && fn_80068FE4(target) != 0 && fn_80068FE4(e) != 0) {
        fn_800FE8C0(e, 1, 6);
        return;
    }
    if (fn_800E95A8(&e->transform, &target->transform) == 1 && e->timerA04 <= 1.1920929e-07f) {
        switch (e->index9B8) {
        case 0:
        case 1:
            fn_800FE8C0(e, 1, 3);
            e->index9B8++;
            return;
        case 2:
        case 3:
            if (GAME->modeC8C == 0 && GAME->padC8D[0] == 0 && fn_80068FE4(target) != 0 && fn_80068FE4(e) == 0) {
                fn_800FE8C0(e, 1, 10);
                e->index9B8++;
                return;
            }
            if (distance <= 1300.0f) {
                fn_800FE8C0(e, 1, 9);
                e->index9B8++;
                return;
            }
            break;
        case 4:
            if (distance <= 1300.0f) {
                s32 kind;

                if (e->state94 != 0x97) {
                    kind = fn_80192B94();
                } else {
                    kind = 15;
                }
                if (fn_8018D420((s16)kind) <= 0) {
                    fn_800FE8C0(e, 1, 12);
                } else {
                    fn_800FE8C0(e, 1, 7);
                }
                e->index9B8 = 0;
                return;
            }
            break;
        }
    }
    angle = fn_800E9510(&e->transform, &target->transform);
    if (!(angle > -0.017453292f && angle < 0.017453292f)) {
        fn_800FE8C0(e, 1, 4);
        return;
    }
    if (distance < 300.0f || distance > 1100.0f) {
        fn_800FE8C0(e, 1, 2);
        return;
    }
    fn_80067D0C(e);
    fn_80067DD0(e);
    fn_80068610(e, 0.0f, 0.5f);
}
