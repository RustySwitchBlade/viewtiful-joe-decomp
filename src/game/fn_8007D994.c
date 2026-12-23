#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* One action: part 0 sets the speed, the angle and value7EC; part 1 moves e along angle2EC, turns its rotation.y towards
   lbl_802C6280 and changes value7EC with time. It ends once value7EC is 0 or less and either e is at or below
   referenceY with state7E7 0, or flags174 & 0x20 is set. */
void fn_8007D994(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    f32 value;

    switch (e->state93) {
    case 0:
        fn_800E348C(e, 3, 0, 0x14, 4);
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = 3.1415927f;
        }
        e->state7E7 = 1;
        e->value7EC = 10.5f;
        if (player->kind90 == 1 && player->state91 == 0xA) {
            e->speed7F0 = 8.0f;
        } else {
            e->speed7F0 = -7.0f;
        }
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 = 0x82000101;
        } else {
            e->flags7E8 = 0x81000101;
        }
        e->state93++;
    case 1:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, dt * 0.20943952f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(e, e->speed7F0 * dt, e->angle2EC);
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->flags7A8 |= 0x10;
        } else {
            e->flags7A8 &= ~0x10;
        }
        value = e->value7EC;
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && value <= 0.0f) {
            e->flags7A8 &= ~0x10;
            fn_800FE8D8(e, 1, 1, 3, 0);
        } else if (value > 0.0f) {
            e->value7EC = value + dt * 1.4699999f;
        } else {
            e->flags7A8 &= ~0x10;
            e->value7EC = value + dt * 0.7f;
            if (e->flags174 & 0x20) {
                fn_800FE8C0(e, 1, 4);
            }
        }
        break;
    }
}
