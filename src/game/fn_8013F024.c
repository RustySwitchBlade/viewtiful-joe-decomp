#include "game.h"

typedef struct Blink { u8 pad0[0xA0]; s16 on; u8 padA2[6]; f32 timer; } Blink;
void *fn_8011C894(s32);
#define FLAGS(o) (*(s32 *)((u8 *)(o) + 0x8C))

void fn_8013F024(Blink *b) {
    void *o;
    if (b->on != 0) {
        o = fn_8011C894(0x4E);
        FLAGS(o) &= ~4;
        o = fn_8011C894(0x142);
        FLAGS(o) &= ~4;
        o = fn_8011C894(0x244);
        FLAGS(o) &= ~4;
    } else {
        o = fn_8011C894(0x4E);
        FLAGS(o) |= 4;
        o = fn_8011C894(0x142);
        FLAGS(o) |= 4;
        o = fn_8011C894(0x244);
        FLAGS(o) |= 4;
    }
    b->timer += 1.0f;
    if ((s32)b->timer > 1) {
        b->timer = 0.0f;
        b->on = 1 - b->on;
    }
}
