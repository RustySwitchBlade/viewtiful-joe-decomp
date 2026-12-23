#include "game.h"

/* Counts, taken down by fn_800DAF24, that hold off the next check of the x and z distance (horizontal) and of the
   y distance (vertical). */
typedef struct CameraLocks {
    u8 pad0[0x2E8];
    s16 horizontal;
    s16 vertical;
} CameraLocks;

f32 fn_800E90A4(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32);
void fn_800034A4(void);
void fn_800050EC(s32, s32, s32);
void fn_80004214(void);
void fn_80005108(s32, s32);
void fn_800041B8(void);

s32 fn_800DADDC(s32 axis, f32 limit)
{
    CameraLocks *locks = (CameraLocks *)((u8 *)lbl_803381B0 + 0x1988);
    GameVec3 eye;
    GameVec3 goalEye;

    if (lbl_803381B0->flagsA78 & 0x800000) {
        return 0;
    }
    eye = lbl_803381B0->position19E8;
    goalEye = *(GameVec3 *)((u8 *)lbl_803381B0 + 0x1ADC);
    if (axis == 1) {
        if (locks->horizontal != 0) {
            return 0;
        }
        eye.y = 0.0f;
        goalEye.y = 0.0f;
    }
    if (axis == 2) {
        if (locks->vertical != 0) {
            return 0;
        }
        eye.x = 0.0f;
        eye.z = 0.0f;
        goalEye.x = 0.0f;
        goalEye.z = 0.0f;
    }
    if (sqrtf(fn_800E90A4(&eye, &goalEye)) > limit) {
        fn_800034A4();
        fn_800050EC(0, 2, 0);
        fn_80004214();
        fn_80005108(0, 1);
        fn_800041B8();
        if (axis == 1) {
            locks->horizontal = 20;
        }
        if (axis == 2) {
            locks->vertical = 20;
        }
        return 1;
    }
    return 0;
}
