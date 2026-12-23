#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU
#define SPAWN_COUNT(p) (*((u8 *)(p) + 0x28A6)) /* player only */
#define KIND_WORD(e) (*(u32 *)&(e)->kind90)

f32 sinf(f32);
f32 cosf(f32);
f32 acosf(f32);
u32 fn_8019D630(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800EA618(void *, GameEntity *, int);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
f32 PSVECDotProduct(const GameVec3 *a, const GameVec3 *b);
void PSMTXMultVec(GameMatrix m, const GameVec3 *in, GameVec3 *out);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800DD9A0(void *, void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
extern u8 lbl_80217FA0[];
extern const GameVec3 lbl_801FB000; /* {0.0f, 0.0f, 1.0f} */

/* Moves to one of several places around the player, then hovers there until its timer or the
   player's state ends it; rotation.x returns to 0 in every state */
void fn_8005EC40(GameEntity *e) {
    GameMatrix m;
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 5, 3);
        e->transform.position.x -= player->transform.position.x;
        e->transform.position.y -= player->transform.position.y;
        e->transform.position.z -= player->transform.position.z;
        fn_800F89C4(m, player->transform.rotation);
        PSMTXMultVec(m, &e->transform.position, &e->transform.position);
        switch (SPAWN_COUNT(player)) {
        case 0:
            e->value7AC = -20.0f;
            e->angle7B0 = 65.0f;
            e->value7B4 = 65.0f;
            e->angle2EC = PI;
            break;
        case 1:
            e->value7AC = -20.0f;
            e->angle7B0 = 45.0f;
            e->value7B4 = -45.0f;
            e->angle2EC = 0.0f;
            break;
        case 2:
            e->value7AC = -20.0f;
            e->angle7B0 = 10.0f;
            e->value7B4 = -40.0f;
            e->angle2EC = 0.0f;
            break;
        case 3:
            e->value7AC = -20.0f;
            e->angle7B0 = 30.0f;
            e->value7B4 = 20.0f;
            e->angle2EC = PI;
            break;
        case 4:
            e->value7AC = -20.0f;
            e->angle7B0 = 50.0f;
            e->value7B4 = -20.0f;
            e->angle2EC = 0.0f;
            break;
        default:
            e->value7AC = -20.0f;
            e->angle7B0 = (f32)(s32)(SPAWN_COUNT(player) & 7) * 10.0f + 10.0f;
            e->value7B4 = (f32)(s32)(fn_8019D630() & 3) * 10.0f + -40.0f;
            e->angle2EC = PI;
            break;
        }
        fn_800EA618(&e->unk250, player, -1);
        e->flags8C &= ~0x00040000;
        e->flags8C |= 0x00800000;
        e->flags7A8 |= 0x2000;
        e->timerB0 = 240.0f;
        SPAWN_COUNT(player)++;
        object = fn_800C503C(0x122, 4, e->value84, 0);
        e->links8B4[0] = (GameEntity *)object;
        if (object != NULL) {
            object->position90.z = e->scale80 * 3.4f;
        }
        object = fn_800C503C(0x103, 0, e->value84, 0);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = e->scale80 * 2.0f;
            object->valueD4 = -1;
        }
        e->valueA4 = 0.0f;
        e->flags7A8 &= ~1;
        e->target7B8.x = 0.0f;
        e->target7B8.z = PI / 2;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.13962634f);
        WRAP(e->transform.rotation.y);
        e->transform.position.x += (e->value7AC - e->transform.position.x) / 10.0f;
        e->transform.position.y += (e->angle7B0 - e->transform.position.y) / 10.0f;
        e->transform.position.z += (e->value7B4 - e->transform.position.z) / 10.0f;
        e->valueA4 += step;
        if (e->valueA4 > 10.0f) {
            e->transform.position.x = e->value7AC;
            e->transform.position.y = e->angle7B0;
            e->transform.position.z = e->value7B4;
            e->state92++;
        }
        break;
    case 2:
        if (fn_800E36CC(e)) {
            fn_80129E1C(e, 0, 0);
        }
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.13962634f);
        WRAP(e->transform.rotation.y);
        WRAP(e->target7B8.z);
        e->target7B8.z -= step * 0.3f;
        e->transform.position.z += sinf(e->target7B8.z) * 2.0f * step;
        WRAP(e->target7B8.y);
        e->transform.position.y += cosf(e->target7B8.y) * step;
        e->target7B8.y += step * 0.1f;
        e->timerB0 -= step;
        if (e->timerB0 <= 0.0f) {
            if (fn_8019D630() & 1) {
                e->target820.z = -30000.0f;
            } else {
                e->target820.z = 30000.0f;
            }
            fn_800DD9A0(e, lbl_80217FA0);
            fn_800FE8C0(e, 3, 0);
        } else if (player->value10E0 <= 0 || (KIND_WORD(player) & 0xFFFF0000) == 0x02020000 ||
                   (KIND_WORD(player) & 0xFFFF0000) == 0x02000000) {
            fn_800FE8D8(e, 3, 1, 0, 1);
        } else if ((KIND_WORD(player) & 0xFFFF0000) == 0x01150000) {
            fn_800FE8D8(e, 3, 1, 0, 1);
        }
        break;
    }
    if (e->transform.rotation.x > 0.0f) {
        e->transform.rotation.x -= 0.08f;
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x < 0.0f) {
            e->transform.rotation.x = 0.0f;
        }
    } else if (e->transform.rotation.x < 0.0f) {
        e->transform.rotation.x += 0.08f;
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x > 0.0f) {
            e->transform.rotation.x = 0.0f;
        }
    }
}

/* Turns rotation.x to -1.7, then follows the direction from value25C with it. Comes down to 35 above
   referenceY and turns to angle2EC, or changes state while flag 0x80 of flags174 is set */
void fn_8005F4DC(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 forward = lbl_801FB000;
    GameVec3 delta;
    f32 value; /* the dot product in state 2, the turn in state 4 */
    f32 height;
    s32 random;
    s32 base;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 17, 6);
        e->valueA4 = 0.0f;
        /* Matching aid: two locals keep flags98 + 5 a separate addition. */
        random = fn_8019D630() & 15;
        base = e->flags98 + 5;
        e->valueA8 = (f32)(random + base) * 2.0f;
        e->value7AC = e->transform.rotation.x * -1.0f + PI;
        WRAP(e->value7AC);
        e->angle7B0 = 16.0f;
        e->target7B8.y = 0.0f;
        e->state92++;
    case 1:
        if (e->transform.rotation.x < -1.7f) {
            e->transform.rotation.x += 0.08f;
            if (e->transform.rotation.x > -1.8f) {
                e->transform.rotation.x = -1.7f;
            }
        } else if (e->transform.rotation.x > -1.7f) {
            e->transform.rotation.x -= 0.08f;
            if (e->transform.rotation.x < -1.8f) {
                e->transform.rotation.x = -1.7f;
            }
        }
        WRAP(e->transform.rotation.x);
        if (e->transform.rotation.x == -1.7f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800FE808(e, step * 4.0f, e->transform.rotation.y);
        e->transform.position.y += e->angle7B0 * step;
        e->angle7B0 += step * 1.4f;
        e->angle7B0 -= step * 1.8f;
        PSVECSubtract(&e->transform.position, (GameVec3 *)&e->value25C, &delta);
        fn_800EA3D0(&delta, &delta);
        value = PSVECDotProduct(&forward, &delta);
        if (value < -1.0f) {
            value = -1.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        if (e->value260 - e->transform.position.y > 0.0f) {
            e->transform.rotation.x = acosf(value);
        } else {
            e->transform.rotation.x = -acosf(value);
        }
        if (e->transform.rotation.y > 0.0f) {
            e->transform.rotation.x = -e->transform.rotation.x + PI;
        }
        WRAP(e->transform.rotation.x);
        if (e->flags174 & 0x80) {
            e->value7EC += step * 0.6f;
            e->target7B8.y += step;
            if (e->target7B8.y >= 8.0f) {
                if (e->transform.position.z >= player->transform.position.z) {
                    e->angle2EC = PI;
                } else {
                    e->angle2EC = 0.0f;
                }
                fn_800FE8C0(e, 1, 3);
            }
        } else {
            if ((e->flags2FC & 0xFF000000) == 0x7F000000 &&
                player->transform.position.y < e->transform.position.y) {
                break;
            }
            height = e->referenceY + 35.0f;
            if (e->transform.position.y < height) {
                e->transform.position.y = height;
                if (e->transform.position.z >= player->transform.position.z) {
                    e->angle2EC = PI;
                } else {
                    e->angle2EC = 0.0f;
                }
                e->state92++;
            }
        }
        break;
    case 3:
        if (e->transform.rotation.x > 0.0f) {
            e->transform.rotation.x -= 0.12f;
            if (e->transform.rotation.x <= 0.0f) {
                e->transform.rotation.x = 0.0f;
                e->valueA4 = 30.0f;
                e->state92++;
            }
        } else if (e->transform.rotation.x < 0.0f) {
            e->transform.rotation.x += 0.12f;
            if (e->transform.rotation.x >= 0.0f) {
                e->transform.rotation.x = 0.0f;
                e->valueA4 = 30.0f;
                e->state92++;
            }
        }
        WRAP(e->transform.rotation.x);
        break;
    case 4:
        fn_800E36CC(e);
        value = fn_800E93E8(e->transform.rotation.y, e->angle2EC, 0.13962634f);
        e->transform.rotation.y += value;
        WRAP(e->transform.rotation.y);
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f && value <= 0.0f) {
            fn_800FE8C0(e, 1, 6);
        } else if (e->flags174 & 0x80) {
            fn_800FE8C0(e, 1, 3);
        } else {
            e->valueA8 -= step;
            if (e->valueA8 < 0.0f) {
                fn_800FE8C0(e, 1, 4);
            }
        }
        break;
    }
}
