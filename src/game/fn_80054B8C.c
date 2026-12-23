#include "game.h"

/* fn_80054B8C, fn_800552DC and fn_80055528 share one file: their constant pools run back to back
   (0x801FA7F8..0x801FA898), with the second one starting 4 mod 8. */

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU
#define SPAWN_COUNT(p) (*((u8 *)(p) + 0x28A6)) /* player only */
#define KIND_WORD(e) (*(u32 *)&(e)->kind90)

f32 sinf(f32);
f32 cosf(f32);
u32 fn_8019D630(void);
s32 fn_800E348C(void *, s32, s32, s32, s32);
void fn_800E36CC(void *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800EA618(void *, GameEntity *, int);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, const GameVec3 *in, GameVec3 *out);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800DD9A0(void *, void *);
void fn_800FE808(void *, f32, f32);
void fn_800FE8C0(void *, s32, s32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_80129E1C(void *, s32, s32);
extern u8 lbl_80217848[];
extern u8 lbl_80217880[];
extern const f32 pool_3[] asm("lbl_801FA87C");
extern const f32 pool_22[] asm("lbl_801FA880");
extern const f32 pool_step[] asm("lbl_801FA884");
extern const f32 pool_pi[] asm("lbl_801FA888");
extern const f32 pool_tau[] asm("lbl_801FA88C");
extern const f32 pool_neg_pi[] asm("lbl_801FA890");
extern const f32 pool_wave[] asm("lbl_801FA894");
#define C_3 pool_3[0]
#define C_22 pool_22[0]
#define C_STEP pool_step[0]
#define C_PI pool_pi[0]
#define C_TAU pool_tau[0]
#define C_NEG_PI pool_neg_pi[0]
#define C_WAVE pool_wave[0]

/* Moves to one of several places around the player, then hovers there until its timer or the player's state ends it */
void fn_80054B8C(GameEntity *e) {
    GameMatrix m;
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, 0, 5, 2);
        e->transform.position.x -= player->transform.position.x;
        e->transform.position.y -= player->transform.position.y;
        e->transform.position.z -= player->transform.position.z;
        fn_800F89C4(m, player->transform.rotation);
        PSMTXMultVec(m, &e->transform.position, &e->transform.position);
        switch (SPAWN_COUNT(player)) {
        case 0:
            e->value7AC = -20.0f;
            e->angle7B0 = 65.0f;
            e->value7B4 = 70.0f;
            e->angle2EC = PI;
            break;
        case 1:
            e->value7AC = -20.0f;
            e->angle7B0 = 45.0f;
            e->value7B4 = -65.0f;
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
        e->flags7A8 |= 0x2000;
        e->value78 = 1.35f;
        e->value7C = 1.35f;
        e->scale80 = 1.35f;
        e->timerB0 = 240.0f;
        SPAWN_COUNT(player)++;
        object = fn_800C503C(0x122, 4, e->value84, 0);
        e->links8B4[0] = (GameEntity *)object;
        if (object != NULL) {
            object->position90.z = e->scale80 * 2.4f;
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
        fn_800E36CC(e);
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
            fn_800DD9A0(e, lbl_80217848);
            fn_800FE8C0(e, 3, 0);
        } else if (player->value10E0 <= 0 || (KIND_WORD(player) & 0xFFFF0000) == 0x02020000 ||
                   (KIND_WORD(player) & 0xFFFF0000) == 0x02000000) {
            fn_800FE8D8(e, 3, 2, 0, 1);
        } else if ((KIND_WORD(player) & 0xFFFF0000) == 0x01150000) {
            fn_800FE8D8(e, 3, 2, 0, 1);
        }
        break;
    }
}

void fn_800552DC(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f13;
    s32 temp_r0;
    u8 var_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch (temp_r0) {
    case 0:
        fn_800E348C(arg0, 1, 0, 5, 2);
        fn_80129E1C(arg0, 0, 0);
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x60));
        if (temp_f13 < 0.0f) {
            var_r0 = 1;
            var_f0 = 1.5707964f;
            goto block_10;
        }
        if (temp_f13 > 0.0f) {
            var_r0 = 2;
            var_f0 = -1.5707964f;
block_10:
            (*(u8 *)((u8 *)arg0 + 0x92)) = var_r0;
            (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
        } else {
            (*(u8 *)((u8 *)arg0 + 0x92)) = 3U;
        }
        if ((*(u16 *)((u8 *)arg0 + 0x98)) & 1) {
            var_f0_2 = 3.1415927f;
        } else {
            var_f0_2 = 0.0f;
        }
        (*(f32 *)((u8 *)arg0 + 0x2EC)) = var_f0_2;

    case 1:
    case 2:
        fn_800E36CC(arg0);
        fn_800FE808(arg0, temp_f31 * 4.5f, (*(f32 *)((u8 *)arg0 + 0x70)));
        if (((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 1) && ((*(f32 *)((u8 *)arg0 + 0x60)) >= 0.0f)) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = 3U;
        }
        if (((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 2) && ((*(f32 *)((u8 *)arg0 + 0x60)) <= 0.0f)) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = 3U;
        }
        goto done;

    case 3:
        temp_f1 = fn_800E93E8((*(f32 *)((u8 *)arg0 + 0x70)), (*(f32 *)((u8 *)arg0 + 0x2EC)), temp_f31 * 0.41887903f);
        var_f0_3 = (*(f32 *)((u8 *)arg0 + 0x70)) + temp_f1;
        (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0_3;
        if ((var_f0_3 >= 3.1415927f)) {
            do {
                var_f0_3 -= 6.2831855f;
            } while ((var_f0_3 >= 3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0_3;
        }
        var_f13 = (*(f32 *)((u8 *)arg0 + 0x70));
        if ((var_f13 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13 + 6.2831855f;
                var_f13 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
        }
        if ((temp_f1 <= 0.0f)) {
            (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xEFFFFFFF);
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x7A8)) | 1) & 0xFFFFFFEF);
            fn_800FE8C0(arg0, 1, 1);
        }
        break;
    }

done:
    return;
}

asm(
    ".section \".rodata\"\n"
    ".align 2\n"
    ".globl lbl_801FA87C\n"
    "lbl_801FA87C:\n.long 0x40400000\n"
    ".globl lbl_801FA880\n"
    "lbl_801FA880:\n.long 0x41B00000\n"
    ".globl lbl_801FA884\n"
    "lbl_801FA884:\n.long 0x3D75C28F\n"
    ".globl lbl_801FA888\n"
    "lbl_801FA888:\n.long 0x40490FDB\n"
    ".globl lbl_801FA88C\n"
    "lbl_801FA88C:\n.long 0x40C90FDB\n"
    ".globl lbl_801FA890\n"
    "lbl_801FA890:\n.long 0xC0490FDB\n"
    ".globl lbl_801FA894\n"
    "lbl_801FA894:\n.long 0x40A33333\n"
    ".section \".text\"\n"
    ".align 2\n"
);

void fn_80055528(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f13;
    f32 var_f13_2;
    u32 var_r30;
    u32 var_r9;
    u8 temp_r0;
    register const f32 *step_pool asm("r9");
    register const f32 *pi_pool asm("r11");
    register const f32 *wave_pool asm("r10");

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        var_r30 = 0U;
        fn_800E348C(arg0, 1, 0, 0x11, 3);
        (*(f32 *)((u8 *)arg0 + 0xA8)) = C_3;
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) != 3) {
            temp_f27 = C_22;
            temp_f28 = C_NEG_PI;
            wave_pool = pool_wave;
            step_pool = pool_step;
            pi_pool = pool_pi;
            temp_f29 = step_pool[0];
            temp_f30 = pi_pool[0];
            temp_f31_2 = wave_pool[0];
            do {
                fn_800E36CC(arg0);
                fn_800FE808(arg0, -(*(f32 *)((u8 *)arg0 + 0xA8)) * temp_f27, (*(f32 *)((u8 *)arg0 + 0x70)));
                var_r9 = 0U;
loop_6:
                var_f0 = (*(f32 *)((u8 *)arg0 + 0x7B0)) - temp_f29;
                (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0;
                if ((var_f0 >= temp_f30)) {
                    do {
                        var_f0 -= C_TAU;
                    } while ((var_f0 >= C_PI));
                    (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0;
                }
                var_f13 = (*(f32 *)((u8 *)arg0 + 0x7B0));
                if ((var_f13 <= temp_f28)) {
                    do {
                        temp_f0 = var_f13 + C_TAU;
                        var_f13 = temp_f0;
                    } while ((temp_f0 <= C_NEG_PI));
                    (*(f32 *)((u8 *)arg0 + 0x7B0)) = temp_f0;
                }
                (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x64)) - (sinf((*(f32 *)((u8 *)arg0 + 0x7B0))) * temp_f31_2));
                var_r9 += 1;
                if (var_r9 <= 0x15U) {
                    goto loop_6;
                }
                var_r30 += 1;
            } while (var_r30 < (u32) ((*(u8 *)((u8 *)arg0 + 0x95)) - 3));
        }
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        fn_800E36CC(arg0);
        fn_800FE808(arg0, (*(f32 *)((u8 *)arg0 + 0xA8)) * temp_f31, (*(f32 *)((u8 *)arg0 + 0x70)));
        fn_800DD9A0(arg0, lbl_80217880);
        var_f0_2 = (temp_f31 * C_STEP) + (*(f32 *)((u8 *)arg0 + 0x7B0));
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0_2;
        if ((var_f0_2 >= C_PI)) {
            do {
                var_f0_2 -= C_TAU;
            } while ((var_f0_2 >= C_PI));
            (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0_2;
        }
        var_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7B0));
        if ((var_f13_2 <= C_NEG_PI)) {
            do {
                temp_f0_2 = var_f13_2 + C_TAU;
                var_f13_2 = temp_f0_2;
            } while ((temp_f0_2 <= C_NEG_PI));
            (*(f32 *)((u8 *)arg0 + 0x7B0)) = temp_f0_2;
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((sinf((*(f32 *)((u8 *)arg0 + 0x7B0))) * C_WAVE * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
        return;
    }
}
