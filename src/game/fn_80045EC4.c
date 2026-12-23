#include "game.h"

extern const f32 lbl_801F9ADC[], lbl_801F9AE0[], lbl_801F9AE4[];
extern const f32 lbl_801F9AE8[], lbl_801F9AEC[], lbl_801F9AF0[];
extern const f32 lbl_801F9AF4[], lbl_801F9AF8[];
extern u8 lbl_80216CA0[], lbl_80216EC4[], lbl_80216EFC[];
void fn_800A0740(GameEntity *, int);
void fn_800DFFE0(GameEntity *, void *, int, f32);
void fn_800DD9A0(GameEntity *, void *);
void fn_80018CE0(GameEntity *);
void fn_801A8D30(GameEntity *, f32);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800FE8C0(GameEntity *, int, int);

typedef struct {
    u32 high:7;
    u32 bit24:1;
    u32 bit23:1;
    u32 bit22:1;
    u32 low:22;
} EntityFlags17C;

void fn_80045EC4(GameEntity *e) {
    e->valueA48 = 2;
    e->valueA8C = 2;
    e->valueB14 = 2;
    e->flags8C |= 0x01000000;
    e->valueAD0 = 3;
    *(f32 *)&e->valueA18 = lbl_801F9ADC[0];
    e->valueA1C = lbl_801F9AE0[0];
    e->valueA20 = lbl_801F9AE4[0];
    *(f32 *)((u8 *)e + 0xA5C) = lbl_801F9ADC[0];
    *(f32 *)((u8 *)e + 0xA60) = lbl_801F9AE0[0];
    *(f32 *)((u8 *)e + 0xA64) = lbl_801F9ADC[0];
    e->vectorAA0.x = lbl_801F9ADC[0];
    e->vectorAA0.y = lbl_801F9AE8[0];
    e->vectorAA0.z = lbl_801F9AE4[0];
    *(f32 *)((u8 *)e + 0xAE4) = lbl_801F9ADC[0];
    *(f32 *)((u8 *)e + 0xAE8) = lbl_801F9ADC[0];
    *(f32 *)((u8 *)e + 0xAEC) = lbl_801F9AEC[0];
    e->value2E8 = lbl_801F9AF0[0];
    e->flags178 |= 0x200;
    fn_800A0740(e, 3000);
    e->value2CA = 2;
    e->value832 = 200;
    if (!(lbl_803381B0->flagsA70 & 0x8000)) {
        fn_800DFFE0(e, lbl_80216CA0, 2, lbl_801F9AF4[0]);
    }
    fn_800DD9A0(e, lbl_80216EC4);
    fn_800DD9A0(e, lbl_80216EFC);
    fn_80018CE0(e);
    ((EntityFlags17C *)&e->flags17C)->bit24 = 0;
    ((EntityFlags17C *)&e->flags17C)->bit22 = 0;
    fn_801A8D30(e, lbl_801F9AF8[0]);
    fn_800E348C(e, 0, 0, 1, 0);
    if (e->state95 == 0) {
        fn_800FE8C0(e, 1, 0);
    } else {
        fn_800FE8C0(e, 1, 13);
    }
}
