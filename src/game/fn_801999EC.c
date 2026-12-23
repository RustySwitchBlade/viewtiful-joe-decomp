#include "game.h"

/* The controller's field this function uses. */
typedef struct {
    u8 pad0[0x9E];
    s16 timer9E;
} Ctl;

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x228 - 0x9C];
    f32 value228;
    u32 flags22C;
} Sprite;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);

/* Counts the controller's timer9E down. Below 0 it creates sprite 0x14E at (128, 128) and sets the
   timer to 60; at 30 it creates sprite 0x14F at the same place. */
void fn_801999EC(Ctl *e) {
    GameVec3 base;
    GameVec3 pos;
    Sprite *s;

    memset(&base, 0, sizeof(GameVec3));
    memset(&pos, 0, sizeof(GameVec3));
    e->timer9E--;
    if (e->timer9E < 0) {
        pos = base;
        pos.x += 128.0f;
        pos.y += 128.0f;
        s = fn_800C5228(0x14E, 0, &pos, 3);
        if (s != NULL) {
            s->value228 = 20.0f;
            s->value98 = 2.0f;
            s->flags22C |= 0x40000;
            e->timer9E = 60;
        }
    }
    if (e->timer9E == 30) {
        pos = base;
        pos.x += 128.0f;
        pos.y += 128.0f;
        s = fn_800C5228(0x14F, 0, &pos, 3);
        if (s != NULL) {
            s->value98 = 2.0f;
            s->value228 = 20.0f;
            s->flags22C |= 0x40000;
        }
    }
}
