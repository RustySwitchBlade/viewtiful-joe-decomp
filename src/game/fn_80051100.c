#include "game.h"
extern const f32 lbl_801FA510[];
extern const f32 lbl_801FA514[];
extern const f32 lbl_801FA518[];
extern const f32 lbl_801FA51C[];
extern const f32 lbl_801FA520[];
extern const f32 lbl_801FA524[];
extern u8 lbl_80217384[];
void fn_800DD9A0(GameEntity *e, void *a);
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
f32 fn_800E93E8(f32 a, f32 b, f32 c);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
int fn_800E36CC(GameEntity *e);
int fn_8004D6F4(GameEntity *e, int a, int b);
void fn_80051100(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        {
            void* table = lbl_80217384;
            __asm__ volatile("");
            fn_800DD9A0(e, table);
        }
        fn_800E348C(e, 0xE, 0, 0, 0);
        *(f32 *)((u8 *)e + 0x2EC) = lbl_801FA514[0];
        __asm__ volatile("" ::: "memory");
        e->state830 = 0xFF;
        e->state92++;
    case 1:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, *(f32 *)((u8 *)e + 0x2EC), dt * lbl_801FA518[0]);
        while (e->transform.rotation.y >= lbl_801FA510[0]) {
            e->transform.rotation.y -= lbl_801FA51C[0];
        }
        while (e->transform.rotation.y <= lbl_801FA520[0]) {
            e->transform.rotation.y += lbl_801FA51C[0];
        }
        fn_800FE808(e, dt * lbl_801FA524[0], *(f32 *)((u8 *)e + 0x2EC));
        if (fn_800E36CC(e) != 0) {
            fn_8004D6F4(e, 1, 0xA);
            e->state830 = 0;
        }
        break;
    }
}
