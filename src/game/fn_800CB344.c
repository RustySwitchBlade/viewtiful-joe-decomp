#include "game.h"

extern const f32 lbl_80200C38[];
extern const f32 lbl_80200C3C[];
void fn_800C49D4(void *);

void fn_800CB344(u8 *e) {
    u8 *work = e + 0x114;

    fn_800C49D4(e);
    *(u32 *)(e + 0x10C) = 0x01040100;
    *(s16 *)(e + 0xD4) = -1;
    *(f32 *)(e + 0xB4) = lbl_80200C38[0];
    *(f32 *)(work + 8) = lbl_80200C3C[0];
    e[0xA4] = 1;
}
