#include "game.h"

/* The hit block of an entity, at 0x5E8; count102 is 0 when nothing was hit. */
typedef struct HitInfo {
    u8 pad0[0x102];
    s16 count102;
} HitInfo;

GameEntity *fn_8019D610(u32 id, s32 index);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
void fn_800A0C40(GameEntity *entity, const GameVec3 *v, int mode, f32 speed);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800EA618(void *link, GameEntity *entity, int mode);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);

/* With a hit recorded, calls fn_800FE8C0(e, 3, 1) while flagsAA4 & 0x40000000 is set, else (e, 3, 0). Without one:
 * once countA2 is set, timerB0 runs down and does the same when it falls below 0, or already at 60 or less while that
 * flag is set. Before that, in kind90 1 and state91 0, being near the player's node 1 calls fn_800A0C40, creates
 * object 0x296 and starts the timer. */
void fn_80098BD8(GameEntity *e) {
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 position;
    GameWorldObject *object;
    GameEntity *node;

    if (e->kind90 == 3) {
        return;
    }
    if (hit->count102 == 0) {
        if (lbl_803381B0->flagsA80 & 0x800000) {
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
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    fn_800FE8C0(e, 3, 1);
                }
            }
        } else if (e->kind90 == 1 && e->state91 == 0) {
            node = fn_8019D610(player->value84, 1);
            position.x = node->transform.position.x + player->transform.position.x;
            position.y = node->transform.position.y + player->transform.position.y;
            position.z = node->transform.position.z + player->transform.position.z;
            if (fn_800E90A4(&e->transform.position, &position) <= 40000.0f) {
                position.x = 0.0f;
                position.y = 100.0f;
                position.z = 0.0f;
                e->flags7A8 |= 0x100;
                e->timer7DC = 1000.0f;
                fn_800A0C40(e, &position, 0, 1.8f);
                e->countA2 = 1;
                e->timerB0 = 30.0f;
                object = fn_800C503C(0x296, 0, e->value84, 0);
                if (object != NULL) {
                    object->position.y = 40.0f;
                    object->value238 = 30.0f;
                    object->flags10C = 0x1040100;
                    fn_800EA618(&object->unk258, e, 0);
                    object->position90.z = 1.5f;
                    object->valueD4 = -1;
                }
            }
        }
    } else {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_800FE8C0(e, 3, 1);
        } else {
            fn_800FE8C0(e, 3, 0);
        }
    }
}
