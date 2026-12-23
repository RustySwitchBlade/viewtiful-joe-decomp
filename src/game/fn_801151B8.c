/* Sets up one stage: spawns five fn_800F47C8 entities and two or three fn_8009F3C4 entities at fixed
   positions, has fn_8012A0E4 open stream 3 or 4 in slot 0 if it is free, and changes a few Game flags. */
#include "game.h"

/* The words of Game this file touches, by offset. */
typedef struct {
    u8 pad0[0xF4];
    s32 flagsF4;
    u8 padF8[0x118 - 0xF8];
    s32 flags118;
    u8 pad11C[0x160 - 0x11C];
    s8 value160;
    u8 pad161[0xA70 - 0x161];
    s32 flagsA70;
    u8 padA74[0xC5C - 0xA74];
    s32 flagsC5C;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

s32 fn_8018B66C(s32);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_801894D8(s32);

void fn_801151B8(void)
{
    fn_800F47C8(-1, 7, 0x66, 1, 0xFF, 0.0f, 4600.0f, -2550.0f, 9200.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x66, 0, 0xFF, 0.0f, 4600.0f, -2570.0f, 9200.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x67, 0, 0xFF, 0.0f, 4000.0f, -2520.0f, 11000.0f, 0x202, 0);
    fn_800F47C8(-1, 7, 0x67, 1, 0xFF, 0.0f, 4000.0f, -2540.0f, 11000.0f, 0x202, 0);
    if (!(GW->flags118 & 0x4000000)) {
        fn_800F47C8(-1, 0x40007, 0xBA, 0, 0xFF, -1.6f, 0.0f, -1970.0f, 338.0f, 0x202, 0);
    } else {
        fn_800F47C8(-1, 0x40007, 0xBA, 0, 0xFF, -1.6f, 0.0f, -2200.0f, 338.0f, 0x202, 0);
    }
    GW->flagsA70 |= 0x1000;

    if (GW->flags118 & 0x8000000) {
        fn_8012A0E4(0, 3);
        fn_8009F3C4(1, 0x1016B707, 0x48, 0, 0xFF, -1.5707964f, 55.0f, -1180.0f, 4673.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(2, 0x1016B707, 0x49, 0, 0xFF, -1.5707964f, 0.0f, -1180.0f, 4700.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B707, 2, 0, 0xFF, 3.1415927f, 55.0f, -1180.0f, 3000.0f, 0x300201, 0xFF, 0);
        GW->flagsC5C |= 0x80000000;
        fn_801894D8(1);
    } else {
        fn_8012A0E4(0, 4);
        fn_8009F3C4(1, 0x1016B707, 0x48, 0, 0xFF, -1.5707964f, 55.0f, -1180.0f, 4673.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(2, 0x1016B707, 0x49, 0, 0xFF, -1.5707964f, 0.0f, -1180.0f, 4700.0f, 0x202, 0xFF, 0);
    }

    if (fn_8018B66C(GW->value160) == 0) {
        GW->flagsF4 &= ~4;
    }
}
