#include "game.h"

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0x102];
    s16 count102;
} HitInfo;

f32 cosf(f32);
GameEntity *fn_8019D610(u32, s32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800FE8C0(GameEntity *, int, int);

/* A hit sets valueFAC to 1000. Without one, it sets timerB0 to 120 once the player is close enough, counts it
   down, and from 60 on drives the scale fields from timerAC. */
void fn_800771D0(GameEntity *e) {
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 v;

    if (e->kind90 == 3) {
        return;
    }
    if (hit->count102 == 0) {
        if (lbl_803381B0->flagsA80 & 0x00800000) {
            return;
        }
        if (e->countA2 != 0) {
            e->timerB0 -= dt;
            if (e->timerB0 < 0.0f) {
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    fn_800FE8C0(e, 3, 1);
                } else {
                    fn_800FE8C0(e, 3, 0);
                }
            } else if (e->timerB0 <= 60.0f) {
                if (e->value275 > 60) {
                    e->value275 -= 6;
                    if (e->value275 < 60) {
                        e->value275 = 60;
                    }
                }
                if (e->value276 > 60) {
                    e->value276 -= 6;
                    if (e->value276 < 60) {
                        e->value276 = 60;
                    }
                }
                e->timerAC += dt * 0.6f;
                while (e->timerAC >= 3.1415927f) {
                    e->timerAC -= 6.2831855f;
                }
                while (e->timerAC <= -3.1415927f) {
                    e->timerAC += 6.2831855f;
                }
                e->value78 = cosf(e->timerAC) * 0.15f * dt + 1.0f;
                e->value7C = cosf(e->timerAC) * 0.15f * dt + 1.0f;
                e->scale80 = cosf(e->timerAC) * 0.15f * dt + 1.0f;
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    fn_800FE8C0(e, 3, 1);
                }
            }
        } else {
            GameEntity *part = fn_8019D610(player->value84, 1);

            v.x = part->transform.position.x + player->transform.position.x;
            v.y = part->transform.position.y + player->transform.position.y;
            v.z = part->transform.position.z + player->transform.position.z;
            if (fn_800E90A4(&e->transform.position, &v) <= 40000.0f) {
                e->countA2 = 1;
                e->timerB0 = 120.0f;
            }
        }
    } else {
        e->valueFAC = 1000;
    }
}
