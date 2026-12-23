#include "game.h"

void fn_801208B0(s32);

void fn_80044E8C(void *arg0) {
    s32 var_ctr;
    void **var_r30;
    void *temp_r9;

    (*(u16 *)((u8 *)arg0 + 0xFB0)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFDFF);
    fn_801208B0((*(s32 *)((u8 *)arg0 + 0x7FC)));
    (*(s32 *)((u8 *)arg0 + 0x7FC)) = 0;
    var_ctr = 6;
    var_r30 = arg0 + 0x834;
    do {
        temp_r9 = *var_r30;
        if (temp_r9 != NULL) {
            (*(f32 *)((u8 *)temp_r9 + 0xC4)) = (f32) 0.95f;
            *var_r30 = NULL;
        }
        var_r30 += 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
