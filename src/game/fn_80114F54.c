/* Sets up one stage: spawns fn_800F47C8 and fn_8009F3C4 entities at fixed positions, some of them depending on
   Game flags, has fn_8012A0E4 open stream 1 in slot 0 if it is free, and changes a few Game flags. */
#include "game.h"

/* The words of Game this file touches, by offset. */
typedef struct {
    u8 pad0[0xF4];
    s32 flagsF4;
    u8 padF8[0x100 - 0xF8];
    s32 flags100;
    u8 pad104[0x114 - 0x104];
    s32 flags114;
    u8 pad118[0x144 - 0x118];
    s32 flags144;
    u8 pad148[0x160 - 0x148];
    s8 value160;
    u8 pad161[0xA90 - 0x161];
    s32 flagsA90;
    u8 padA94[0xA98 - 0xA94];
    s32 flagsA98;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

s32 fn_8018B66C(s32);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8012A0E4(s32, s32);

void fn_80114F54(void)
{
    GW->flags114 &= ~0x8000;
    if ((GW->flags100 & 0x40000000) || fn_8018B66C(GW->value160) != 0) {
        fn_8009F3C4(-1, 0x1036B707, 0x1D, 0, 0xFF, 0.0f, 0.0f, -39.5f, 7620.0f, 0x202, 0xFF, 0);
    }
    if (!(GW->flags144 & 0x20000000)) {
        fn_800F47C8(-1, 0x47, 0x3D, 0, 0xFF, 0.0f, 4149.4f, -1133.94f, 7076.358f, 0x242, 0);
    } else {
        fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, 3.1415927f, 0.0f, 0.0f, 14440.0f, 0, 0);
    }
    if (GW->flags144 & 0x10000000) {
        fn_800F47C8(-1, 0x40003, 0x74, 0, 1, -1.5707964f, 0.0f, -2000.0f, 20700.0f, 0x202, 0);
        fn_8009F3C4(-1, 0x1036B707, 0x3F, 1, 0xFF, 0.0f, 0.0f, -2014.5f, 20540.0f, 0x202, 0xFF, 0);
    }
    if (fn_8018B66C(GW->value160) == 0) {
        if (GW->flags100 & 0x40000000) {
            GW->flagsF4 &= ~4;
        } else {
            GW->flagsF4 &= ~5;
        }
    }
    fn_800F47C8(-1, 1, 0x48, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    GW->flagsA98 |= 0x1000;
    fn_8012A0E4(0, 1);
    GW->flagsA90 &= ~0x2000000;
}
