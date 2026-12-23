#include "game.h"

void PSVECAdd(s32, s32, s32);
f32 cosf(f32);
void fn_800C49D4(s32);
s32 fn_800C4C4C(s32);
f32 sinf(f32);

/* fn_800CB854's constant, read there by name: it fills the 8-aligned start of this pool. */
const f32 lbl_80200C60 __attribute__((section(".rodata"))) = 1.0f;

void fn_800CB904(void *arg0) {
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    s32 temp_r11;
    s32 var_r0;
    s8 var_r0_2;
    void *temp_r29;
    void *temp_r30;

    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x258));
    fn_800C49D4(arg0);
    temp_r29 = arg0 + 0x114;
    temp_r11 = (*(s32 *)((u8 *)arg0 + 0xD0));
    (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) (temp_r11 | 0x2000);
    if (!((*(s32 *)((u8 *)temp_r30 + 0x8C)) & 1)) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) (temp_r11 | 0x2001);
        return;
    }
    (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((*(f32 *)((u8 *)temp_r30 + 0x60)) + (*(f32 *)((u8 *)arg0 + 0x114)));
    (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)temp_r30 + 0x64)) + (*(f32 *)((u8 *)temp_r29 + 0x4)));
    (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((*(f32 *)((u8 *)temp_r30 + 0x68)) + (*(f32 *)((u8 *)temp_r29 + 0x8)));
    var_f0 = (*(f32 *)((u8 *)temp_r29 + 0xC)) + 0.05f;
    (*(f32 *)((u8 *)temp_r29 + 0xC)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)temp_r29 + 0xC)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)temp_r29 + 0xC));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)temp_r29 + 0xC)) = temp_f0;
    }
    if ((*(f32 *)((u8 *)temp_r29 + 0xC)) < 0.0f) {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) | 4;
    } else {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFFFFB;
    }
    (*(s32 *)((u8 *)arg0 + 0xD0)) = var_r0;
    __asm__ volatile("" ::: "memory");
    (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((cosf((*(f32 *)((u8 *)temp_r29 + 0xC))) * (f32) (f64) (*(s16 *)((u8 *)temp_r29 + 0x14))) + (*(f32 *)((u8 *)arg0 + 0x40)));
    (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((sinf((*(f32 *)((u8 *)temp_r29 + 0xC))) * (f32) (f64) (*(s16 *)((u8 *)temp_r29 + 0x16))) + (*(f32 *)((u8 *)arg0 + 0x48)));
    if (((*(f32 *)((u8 *)arg0 + 0x98)) >= 1.0f)) {
        (*(u8 *)((u8 *)arg0 + 0xA4)) = 2;
    } else {
        (*(u8 *)((u8 *)arg0 + 0xA4)) = 1;
    }
}

void fn_800CBAD4(void *arg0) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f13;
    f32 var_f0;
    f32 var_f13;
    f32 var_f13_2;
    s32 var_r0;
    void *temp_r10;
    void *temp_r27;
    void *temp_r29;

    temp_r10 = (*(s32 *)((u8 *)arg0 + 0x258));
    temp_r29 = arg0 + 0x114;
    if ((*(s32 *)((u8 *)temp_r10 + 0x8C)) & 1) {
        temp_r27 = arg0 + 0x74;
        (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((*(f32 *)((u8 *)temp_r10 + 0x60)) + (*(f32 *)((u8 *)arg0 + 0x114)));
        (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)temp_r10 + 0x64)) + (*(f32 *)((u8 *)temp_r29 + 0x4)));
        (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((*(f32 *)((u8 *)temp_r10 + 0x68)) + (*(f32 *)((u8 *)temp_r29 + 0x8)));
        var_f0 = (*(f32 *)((u8 *)temp_r29 + 0xC)) + 0.05f;
        (*(f32 *)((u8 *)temp_r29 + 0xC)) = var_f0;
        if ((var_f0 >= 3.1415927f)) {
            do {
                var_f0 -= 6.2831855f;
            } while ((var_f0 >= 3.1415927f));
            (*(f32 *)((u8 *)temp_r29 + 0xC)) = var_f0;
        }
        var_f13 = (*(f32 *)((u8 *)temp_r29 + 0xC));
        if ((var_f13 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13 + 6.2831855f;
                var_f13 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)temp_r29 + 0xC)) = temp_f0;
        }
        temp_f13 = (*(f32 *)((u8 *)temp_r29 + 0xC));
        if ((temp_f13 > -1.5707964f) && (temp_f13 <= 1.5707964f)) {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) | 4;
        } else {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFFFFB;
        }
        (*(s32 *)((u8 *)arg0 + 0xD0)) = var_r0;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((cosf((*(f32 *)((u8 *)temp_r29 + 0xC))) * (f32) (f64) (*(s16 *)((u8 *)temp_r29 + 0x14))) + (*(f32 *)((u8 *)arg0 + 0x40)));
        (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((sinf((*(f32 *)((u8 *)temp_r29 + 0xC))) * (f32) (f64) (*(s16 *)((u8 *)temp_r29 + 0x16))) + (*(f32 *)((u8 *)arg0 + 0x48)));
        temp_f11 = (*(f32 *)((u8 *)temp_r29 + 0xC));
        if (temp_f11 < 0.0f) {
            var_f13_2 = (-temp_f11 * 0.25f) + 0.3f;
        } else {
            var_f13_2 = (temp_f11 * 0.25f) + 0.3f;
        }
        (*(f32 *)((u8 *)arg0 + 0x98)) = var_f13_2;
        PSVECAdd(temp_r27, arg0 + 0x80, temp_r27);
        if (fn_800C4C4C(arg0) == 1) {
            goto block_17;
        }
    } else {
block_17:
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}

void fn_800CBCF4(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f0;
    f32 var_f13;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_r0;
    void *temp_r10;
    void *temp_r31;

    temp_r10 = (*(s32 *)((u8 *)arg0 + 0x258));
    temp_r31 = arg0 + 0x114;
    if ((*(s32 *)((u8 *)temp_r10 + 0x8C)) & 1) {
        (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((*(f32 *)((u8 *)temp_r10 + 0x60)) + (*(f32 *)((u8 *)arg0 + 0x114)));
        (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)temp_r10 + 0x64)) + (*(f32 *)((u8 *)temp_r31 + 0x4)));
        (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((*(f32 *)((u8 *)temp_r10 + 0x68)) + (*(f32 *)((u8 *)temp_r31 + 0x8)));
        var_f0 = (*(f32 *)((u8 *)temp_r31 + 0xC)) + 0.05f;
        (*(f32 *)((u8 *)temp_r31 + 0xC)) = var_f0;
        if ((var_f0 >= 3.1415927f)) {
            do {
                var_f0 -= 6.2831855f;
            } while ((var_f0 >= 3.1415927f));
            (*(f32 *)((u8 *)temp_r31 + 0xC)) = var_f0;
        }
        var_f13 = (*(f32 *)((u8 *)temp_r31 + 0xC));
        if ((var_f13 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13 + 6.2831855f;
                var_f13 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)temp_r31 + 0xC)) = temp_f0;
        }
        if ((*(f32 *)((u8 *)temp_r31 + 0xC)) < 0.0f) {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) | 4;
        } else {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFFFFB;
        }
        (*(s32 *)((u8 *)arg0 + 0xD0)) = var_r0;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x40)) += cosf(*(f32 *)((u8 *)temp_r31 + 0xC)) * (*(s16 *)((u8 *)temp_r31 + 0x14));
        (*(f32 *)((u8 *)arg0 + 0x48)) += sinf(*(f32 *)((u8 *)temp_r31 + 0xC)) * (*(s16 *)((u8 *)temp_r31 + 0x16));
        temp_r9 = (u16) (*(s16 *)((u8 *)temp_r31 + 0x14)) - 2;
        (*(s16 *)((u8 *)temp_r31 + 0x14)) = temp_r9;
        if (temp_r9 & 0x8000) {
            (*(s16 *)((u8 *)temp_r31 + 0x14)) = 0;
        }
        temp_r9_2 = (u16) (*(s16 *)((u8 *)temp_r31 + 0x16)) - 2;
        (*(s16 *)((u8 *)temp_r31 + 0x16)) = temp_r9_2;
        if (temp_r9_2 & 0x8000) {
            (*(s16 *)((u8 *)temp_r31 + 0x16)) = 0;
        }
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0x98)) - 0.1f;
        (*(f32 *)((u8 *)arg0 + 0x98)) = temp_f0_2;
        if ((temp_f0_2 <= 0.05f)) {
            goto block_17;
        }
    } else {
block_17:
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}
