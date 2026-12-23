#include "game.h"

/* The object fn_800C5228 returns; only the fields used here. */
typedef struct Sprite {
    u8 pad0[0x44];
    f32 value44;
    u8 pad48[0x98 - 0x48];
    f32 value98;
} Sprite;

typedef struct SpriteState {
    s8 step;
    s8 frames;
    s8 count;
    s8 index;
    Sprite *first;
    Sprite *second;
} SpriteState;

extern SpriteState lbl_80263660;
extern u8 lbl_8020E720[];

void fn_800C468C(s32);
void fn_800C4898(void *, s32);
void fn_800C46C4(void);
Sprite *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
u32 fn_8019D630(void);
f32 fn_8019D704(void);
void fn_8019CAC0(void *);

/* Runs one step of the sequence in lbl_80263660: creates one sprite, removes it, then creates and removes
   a second one. While index is not negative it repeats from step 1; otherwise it stops in step 6. */
void fn_8000BA48(void)
{
    SpriteState *state = &lbl_80263660;

    if (lbl_803381B4 & 0x400000) return;

    switch (state->step) {
    case 0:
        lbl_803381B0->value52478 = 1.0f;
        fn_800C468C(0);
        fn_800C4898(lbl_8020E720, 1);
        state->step++;
        /* fall through */
    case 1: {
        GameVec3 position;

        position.x = 256.0f;
        position.y = 224.0f;
        position.z = 0.0f;
        state->first = fn_800C5228(0x3C6, 0, &position, 0x10);
        state->step++;
        state->frames = 0;
        state->count = 0;
        fn_800C46C4();
    }
        /* fall through */
    case 2: {
        u8 roll = fn_8019D630() % 12;

        if (roll == 0) {
            state->first->value44 = fn_8019D704() * 2.0f + 224.0f;
        }
        state->first->value98 = fn_8019D704() * 0.01f + 3.0f;
        if (++state->frames > 2) {
            fn_800C46C4();
            state->frames = 0;
            if (++state->count > 13) {
                state->count = 0;
                if (state->index < 0) {
                    state->step = 6;
                } else {
                    state->step++;
                }
                fn_8019CAC0(state->first);
            }
        }
        break;
    }
    case 3:
        if (++state->frames <= 2) break;
        {
            GameVec3 position = {256.0f, 224.0f, 0.0f};

            state->second = fn_800C5228(state->index + 0x3C7, 0, &position, 0xF);
        }
        fn_800C46C4();
        state->frames = 0;
        state->step++;
        /* fall through */
    case 4: {
        u8 roll = fn_8019D630() % 12;

        if (roll == 0) {
            state->second->value44 = fn_8019D704() * 2.0f + 224.0f;
        }
        state->second->value98 = fn_8019D704() * 0.01f + 1.2f;
        fn_800C46C4();
        if (++state->frames > 12) {
            state->frames = 0;
            fn_8019CAC0(state->second);
            state->index--;
            state->step++;
        }
        break;
    }
    case 5:
        if (++state->frames > 12) {
            state->step = 1;
        }
        break;
    case 6:
        break;
    }
}
