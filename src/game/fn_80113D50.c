/* Two parts of the results board (fn_80113124): one step of its label lbl_802C729C (fn_80113D50) and
   the time sprites (fn_80113FE0). Their pool is 0x80204280..0x802042AC. */
#include "game.h"

/* A sprite (fn_800C5228 / fn_800D6CE4). */
typedef struct {
    u8 pad0[0x40];
    f32 x40;
    f32 y44;
    u8 pad48[0x80 - 0x48];
    f32 x80;
    f32 y84;
    u8 pad88[0xA8 - 0x88];
    f32 redA8;
    f32 greenAC;
    f32 blueB0;
    u8 padB4[0x22C - 0xB4];
    u32 flags22C;
    u8 pad230[0x388 - 0x230];
} Sprite;

/* A text label: the pieces fn_8011B688 creates. */
typedef struct {
    Sprite *parts[15];
} Label;

/* The results sequence at Game+0x780. */
typedef struct {
    u8 pad0[0x16];
    s16 value16;
    s16 value18;
} Results;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xDC];
    u32 framesDC;
    u8 padE0[0x780 - 0xE0];
    Results results780;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

extern Label lbl_802C729C;
extern u8 lbl_802281BC[7][3];

Sprite *fn_800D6CE4(s32 x, s32 y, s32 a, f32 scale, s32 b);
void fn_800D71D0(s32 x, s32 y, s32 a, s16 number, s32 b, f32 scale);

/* Moves four consecutive sprites, from the label's second piece on, away from their base positions
   for 600 calls and then puts them back, and fades the first piece through the colours of
   lbl_802281BC. */
void fn_80113D50(void *unused)
{
    Results *res = &GW->results780;
    Sprite *s;
    Sprite *first;
    s32 i;
    s32 colour;
    f32 t;

    s = lbl_802C729C.parts[1];
    for (i = 0; i < 4 && s != NULL; i++, s++) {
        s->x40 = s->x80 - res->value16 * 512.0f / 600.0f;
        s->y44 = s->y84 + res->value16 * 448.0f / 600.0f;
    }

    res->value16++;
    if (res->value16 > 600) {
        s = lbl_802C729C.parts[1];
        for (i = 0; i < 4 && s != NULL; i++, s++) {
            s->x40 = s->x80;
            s->y44 = s->y84;
        }
        res->value16 = 0;
    }

    /* The high byte is the colour's index, the low byte the position between it and the next. */
    res->value18 += 3;
    colour = (res->value18 >> 8) & 0xF;
    first = lbl_802C729C.parts[0];
    if (colour > 5) {
        colour = 0;
        res->value18 &= 0xFF;
    }
    t = (res->value18 & 0xFF) * (1.0f / 256.0f);
    if (first != NULL) {
        first->redA8 = (u32)lbl_802281BC[colour][0] * (1.0f - t) + (u32)lbl_802281BC[colour + 1][0] * t;
        first->greenAC = (u32)lbl_802281BC[colour][1] * (1.0f - t) + (u32)lbl_802281BC[colour + 1][1] * t;
        first->blueB0 = (u32)lbl_802281BC[colour][2] * (1.0f - t) + (u32)lbl_802281BC[colour + 1][2] * t;
    }
}

/* Draws the time in GW->framesDC as hours, minutes and seconds, at most 99:59:59, with sprite
   0x3F3 between them. */
void fn_80113FE0(void)
{
    u32 hours = GW->framesDC / 216000;
    s32 seconds = GW->framesDC % 3600 / 60;
    s32 minutes = GW->framesDC % 216000 / 3600;
    Sprite *s;

    if (hours > 99) {
        hours = 99;
        minutes = 59;
        seconds = 59;
    }
    fn_800D71D0(0x148, 0x36, 2, hours, 1, 1.5f);
    s = fn_800D6CE4(0x16F, 0x32, 2, 0.9f, 0x3F3);
    s->flags22C &= ~0x00040000;
    fn_800D71D0(0x184, 0x36, 2, minutes, 0, 1.5f);
    s = fn_800D6CE4(0x1AB, 0x32, 2, 0.9f, 0x3F3);
    s->flags22C &= ~0x00040000;
    fn_800D71D0(0x1C0, 0x36, 2, seconds, 0, 1.5f);
}
