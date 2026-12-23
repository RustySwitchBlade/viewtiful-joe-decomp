#include "game.h"

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x84];
    s32 value84;
    u8 pad88[0x94 - 0x88];
    u8 state94;
    u8 pad95[0x8B4 - 0x95];
    struct Effect *links8B4[32];
} Actor;

/* What fn_800C503C returns. */
typedef struct Effect {
    u8 pad0[0x44];
    f32 value44;
    f32 value48;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
} Effect;

void fn_800A3B84(Actor *);
Effect *fn_800C503C(s32, s32, s32, s32);

/* Passes the entity to fn_800A3B84, then calls fn_800C503C for each value in the list, keeps the
   results in links8B4 and sets their value44, value48 and value98. */
void fn_80199E94(Actor *e, s32 type) {
    s8 parts[] = {1, 2, 4, 12, 8, 19, 16, 15, 18, -1};
    s32 i = 0;
    s32 part = parts[0];
    Effect *s;

    fn_800A3B84(e);
    while (parts[i] >= 0) {
        s = fn_800C503C(type, 4, e->value84, part);
        e->links8B4[i] = s;
        if (s != NULL) {
            if (part == 4) {
                s->value44 = 20.0f;
                s->value48 = 10.0f;
                s->value98 = 2.6f;
            } else if (part == 2) {
                s->value44 = 10.0f;
                s->value98 = 2.0f;
            } else if (part == 1) {
                s->value44 = -10.0f;
                s->value98 = 1.8f;
            } else {
                s->value98 = 1.3f;
            }
            if (e->state94 == 8) {
                s->value98 *= 1.4f;
            }
        }
        i++;
        part = parts[i];
    }
}
