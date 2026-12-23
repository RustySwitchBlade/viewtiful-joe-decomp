#include "game.h"
#include "game_entity.h"

int abs(int);

#define PI 3.1415927f
#define TAU 6.2831855f

int fn_800E348C(GameEntity *, int, int, int, int);
void fn_80018CF0(GameEntity *, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E93E8(f32, f32, f32);
void fn_8004C82C(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800A26D0(GameEntity *);

/*
 * Per-frame handler on state92. State 0 sets up timer1052 (300 unless already positive) and picks angle2EC, 0 or PI,
 * from which side of the player entity in z this one is. State 1 turns toward angle2EC and counts timer1052 down;
 * when it runs out, or the two are at least 270 apart in z, flag 0x100 of flags7A8, state830 and timer7DC are cleared.
 */
void fn_80047F78(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    f32 elapsed = step * 10.0f;
    s32 distance;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 32, 0, 0, 3);
        e->value7C4 = 0.0f;
        e->valueA4 = 0.0f;
        if (e->timer1052 <= 0) {
            e->timer1052 = 300;
        }
        e->state830 = 255;
        e->timer7DC = 0.0f;
        e->flags7A8 &= ~0x10;
        e->flags7A8 &= ~0x100;
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        e->flags8C |= 0x8000;
        fn_80018CF0(e, 0, 0);
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        while (e->transform.rotation.y >= PI) {
            e->transform.rotation.y -= TAU;
        }
        while (e->transform.rotation.y <= -PI) {
            e->transform.rotation.y += TAU;
        }
        distance = e->transform.position.z - player->transform.position.z;
        distance = abs(distance);
        e->timer1052 -= (s32)elapsed;
        if (e->timer1052 <= 0) {
            fn_8004C82C(e);
        } else if ((f32)distance >= 270.0f) {
            fn_800FE8C0(e, 1, 1);
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
        } else {
            break;
        }
        e->flags7A8 &= ~0x100;
        e->state830 = 0;
        e->timer7DC = 0.0f;
        break;
    }
}

/* The first constant of fn_80048200, which loads it by name. */
const f32 lbl_801F9CD4 __attribute__((section(".rodata"))) = 0.0f;
