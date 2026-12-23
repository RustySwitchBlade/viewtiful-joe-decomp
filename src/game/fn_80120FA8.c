#include "game.h"

typedef struct Voice { u16 active; u8 pad2[2]; s32 owner; u8 pad8[2]; u8 kind; u8 padB[0x15]; } Voice;
void fn_80126248(Voice *);
extern Voice lbl_802DB7B4[];

void fn_80120FA8(u8 *arg0) {
    s32 i;

    for (i = 0; i < 64; i++) {
        Voice *v = &lbl_802DB7B4[i];
        if (v->active != 0 && v->owner == *(s32 *)(arg0 + 0xC) && v->kind == 1) {
            fn_80126248(v);
        }
    }
}
