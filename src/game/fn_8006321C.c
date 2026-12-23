#include "game.h"

void *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(void *, u32, s32, s32, s32, f32, f32, f32, f32);
void fn_800DDA94(GameEntity *entity, void *table, s32 count);
void fn_800DDAF0(GameEntity *entity, void *table, s32 count);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
f32 fn_800E9510(const GameTransform *a, const GameTransform *b);
void fn_800EA58C(GameEntity *, s32, f32 *, f32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
extern u8 lbl_8021845C[];
extern f32 lbl_8033810C;

/* State handler: state92 steps through the phases, valueA4 times phases 1 and 2. In phase 3 rotation.y turns towards
   the player; fn_800FE8C0 is called once it is less than one degree off. */
void fn_8006321C(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;

    switch (e->state92) {
    case 0:
        fn_800FE8D8(e->owner1068, 1, 0, 0, 0);
        fn_800FE8D8(e->link106C, 1, 0, 0, 0);
        fn_80129E1C(e, 8, 0);
        e->valueA4 = 0.0f;
        e->valueA8 = 0.0f;
        e->state92++;
        break;
    case 1:
        e->flags8C |= 0x10;
        e->value275 = 255.0f - e->valueA4 * 191.0f / 60.0f;
        e->value276 = e->value275;
        e->transform.rotation.y -= lbl_8033810C * 0.034906585f;
        e->valueA4 += lbl_8033810C;
        if (e->valueA4 >= 60.0f) {
            e->transform.rotation.x = 0.0f;
            e->valueA4 = 0.0f;
            e->timerAC = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        fn_800EA58C(e->owner1060, 0, &e->owner1060->timerAC, 0.0f, 6);
        fn_800EA58C(e->child1064, 1, &e->child1064->timerAC, 0.0f, 6);
        fn_800DDA94(e, lbl_8021845C, 1);
        fn_800DDAF0(e, lbl_8021845C, 1);
        e->transform.rotation.y += lbl_8033810C * 0.5235988f;
        e->timerAC -= lbl_8033810C * 0.5235988f;
        if (e->timerAC <= 0.0f) {
            e->timerAC = 6.2831855f;
            fn_80129E1C(e, 9, 0);
        }
        e->valueA8 -= lbl_8033810C;
        if (e->valueA8 <= 0.00000011920929f) {
            GameVec3 position;
            void *effect;

            e->valueA8 = 5.0f;
            position = e->vector19C;
            effect = fn_800C513C(0x128, 0, &position);
            if (effect != NULL) {
                fn_800C52FC(effect, 0x8000, 0xF0, 2, 2, 0.96f, 10.0f, 0.06f, 0.0f);
            }
        }
        e->valueA4 += lbl_8033810C;
        if (e->valueA4 >= 30.0f) {
            e->state92++;
        }
        break;
    case 3: {
        u32 value;
        f32 angle;

        fn_800EA58C(e->owner1060, 0, &e->owner1060->timerAC, 2.0f, 6);
        fn_800EA58C(e->child1064, 1, &e->child1064->timerAC, 2.0f, 6);
        e->flags8C |= 0x10;
        value = e->value275;
        value += 0x30;
        if (value > 0xFF) {
            value = 0xFF;
        }
        e->value275 = value;
        e->value276 = value;
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                               e->transform.rotation.y, lbl_8033810C * 0.06981317f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        angle = fn_800E9510(&e->transform, &player->transform);
        if (angle > -0.017453292f && angle < 0.017453292f) {
            e->flags8C &= ~0x10;
            e->value274 = 0xFF;
            e->value275 = 0xFF;
            e->value276 = 0xFF;
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
    }
}
