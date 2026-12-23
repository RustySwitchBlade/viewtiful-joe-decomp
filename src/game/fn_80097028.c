#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 pad0[0xA2];
    s16 indexA2;
    u8 padA4[0x2B4 - 0xA4];
    u8 flags2B4[1];
} Obj97028;

typedef struct {
    u8 pad0[0x1060];
    Obj97028 *parts[3];
} Owner97028;

s32 fn_8009752C(Owner97028 *e);
void fn_800970B0(Owner97028 *e);

void fn_80097028(Owner97028 *e) {
    s16 i;
    switch ((s16)fn_8009752C(e)) {
    case -1:
    case 0:
    case 10:
    case 11:
    case 12:
        return;
    }
    for (i = 0; i <= 2; i++) {
        e->parts[i]->flags2B4[e->parts[i]->indexA2] = 0;
    }
    fn_800970B0(e);
}
