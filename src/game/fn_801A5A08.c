#include "game.h"

void PSMTXConcat(s32, void *, void *);

void fn_801A5A08(void *arg0) {
    void *var_r31;

    var_r31 = (*(s32 *)((u8 *)arg0 + 0x84));
    if (var_r31 != NULL) {
        do {
            if (!((*(s32 *)((u8 *)var_r31 + 0xC4)) & 2)) {
                PSMTXConcat((*(s32 *)((u8 *)var_r31 + 0xC8)), var_r31 + 0x30, var_r31);
                (*(f32 *)((u8 *)var_r31 + 0xA0)) = (f32) (*(f32 *)((u8 *)var_r31 + 0xC));
                (*(f32 *)((u8 *)var_r31 + 0xA4)) = (f32) (*(f32 *)((u8 *)var_r31 + 0x1C));
                (*(f32 *)((u8 *)var_r31 + 0xA8)) = (f32) (*(f32 *)((u8 *)var_r31 + 0x2C));
                __asm__ volatile("" ::: "memory");
            }
            var_r31 = (*(s32 *)((u8 *)var_r31 + 0x84));
        } while (var_r31 != NULL);
    }
}
