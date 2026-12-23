#include "game.h"

typedef struct Effect {
    u8 pad0[0x98];
    f32 value98;
    f32 value9C;
    f32 valueA0;
    u8 padA4[0xB4 - 0xA4];
    f32 durationB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10A - 0xD6];
    u8 value10A;
    u8 value10B;
    u32 value10C;
    u8 pad110[0x222 - 0x110];
    u16 value222;
    u8 pad224[4];
    f32 value228;
} Effect;

void fn_800C4AE4(Effect *, u16, u8);
void fn_800DD838(Effect *);
u32 fn_8019D630(void);

void fn_800C52FC(f32 c4, Effect *fx, u32 flags, u16 duration, u8 base, u32 range, f32 a, f32 b, f32 c) {
    if (fx != NULL) {
        fx->flagsD0 |= flags;
        if (duration != 0xFF) {
            fx->value10C = 0x01040500;
            fx->valueC4 = c4;
            fx->durationB4 = duration;
        }
        fx->value10B = base;
        if (range != 0) {
            fx->value10B += fn_8019D630() % range;
        }
        fx->value98 = a;
        fx->value9C = b;
        fx->value228 = c;
        fx->valueA0 = 1.0f;
        fx->valueD4 = -1;
        fn_800C4AE4(fx, fx->value222, fx->value10A);
        fn_800DD838(fx);
    }
}



void fn_800C53F8(s32 arg0) {
    s32 var_ctr;
    void **var_r3;
    void *temp_r9;

    var_r3 = arg0 + 0x934;
    var_ctr = 0x10;
    do {
        temp_r9 = *var_r3;
        if (temp_r9 != NULL) {
            (*(f32 *)((u8 *)temp_r9 + 0xC4)) = (f32) 0.95f;
            *var_r3 = NULL;
        }
        var_r3 += 1;
        var_ctr -= 1;
    } while (var_ctr != 0);
}
