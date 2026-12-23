#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void *fn_8009F844(s32);
void *fn_800C503C(s32, s32, s32, s32);

void fn_8015B7CC(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    u8 *e = arg0;
    void *obj;

    switch (e[0x90]) {
    case 0:
        obj = fn_8009F3C4(-1, 0x6B007, 0xB1, 0, 0xFF, 0.0f, 0.0f, -540.0f, 9043.0f, 0x202, 0xFF, 0);
        if (obj != NULL) {
            *(s32 *)((u8 *)obj + 0x7A8) |= 0x20;
            *(s32 *)((u8 *)obj + 0xA14) |= 0x90000000;
        }
        fn_8009F3C4(-1, 0x6B707, 0xA8, 0, 0xFF, 3.1415927f, 0.0f, 700.0f, 9905.0f, 0x100201, 0xFF, 0);
        e[0x90]++;
        return;
    case 1:
        obj = fn_8009F844(0xB7);
        if (obj == NULL) {
            void *hook;
            obj = fn_8009F3C4(-1, 0x6B707, 0xB7, 0, 0xFF, 0.0f, 250.0f, 540.0f, 6250.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                *(s32 *)((u8 *)obj + 0xA14) |= 0x0A000000;
                *(f32 *)((u8 *)obj + 0x9FC) = -100.0f;
                *(s32 *)((u8 *)obj + 0x8C) |= 0x20000;
                hook = *(void **)((u8 *)player + 0xFB4);
                if (hook != NULL && lbl_803381B0->flagsA8C & 0x2000 && (*(u8 *)((u8 *)hook + 0x94)) == 0xB1) {                    obj = fn_800C503C(0x2C7, 4, (*(s32 *)((u8 *)obj + 0x84)), 0);
                    if (obj != NULL) {
                        *(u16 *)((u8 *)obj + 0xD4) = -1;
                        *(f32 *)((u8 *)obj + 0x40) = 38.0f;
                        *(f32 *)((u8 *)obj + 0x44) = 110.0f;
                        *(f32 *)((u8 *)obj + 0x48) = 32.0f;
                        *(f32 *)((u8 *)obj + 0x98) = 1.25f;
                    }
                }
            }
        } else {
            s32 flags = *(s32 *)((u8 *)obj + 0xA14);
            if (flags & 0x08000000) {
                if (*(f32 *)((u8 *)obj + 0x18C) >= 10149.0f) {
                    *(f32 *)((u8 *)obj + 0x18C) = 10149.0f;
                    *(s32 *)((u8 *)obj + 0xA14) = flags & 0xF7FFFFFF;
                    *(f32 *)((u8 *)obj + 0x9EC) = 10149.0f;
                }
            } else {
                f32 d = *(f32 *)((u8 *)obj + 0x184) - 10.0f;
                *(f32 *)((u8 *)obj + 0x184) = d;
                if (d <= 0.0f) {
                    *(f32 *)((u8 *)obj + 0x184) = 0.0f;
                }
            }
        }
        obj = fn_8009F844(0xB1);
        if (obj != NULL && lbl_803381B0->flagsA90 & 0x04000000) {
            *(s32 *)((u8 *)obj + 0xA14) &= 0x7FFFFFFF;
        }
        if (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0) & 0x02000000) {
            s32 t = *(s32 *)((u8 *)lbl_803381B0 + 0xC5C);
            if (t >= 0) {
                *(s32 *)((u8 *)lbl_803381B0 + 0xC5C) = t | 0x80000000;
            }
        }
        return;
    }
}
