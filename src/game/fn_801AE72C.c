#include "game.h"
void GXBegin(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_8019D630(void);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
extern void *lbl_80338248;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { u16 u16v; u32 u32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3u16(u16 x, u16 y, u16 z) {
    GXWGFifo[0].u16v = x;
    GXWGFifo[0].u16v = y;
    GXWGFifo[0].u16v = z;
}
static inline void GXColor1u32(u32 c) {
    GXWGFifo[0].u32v = c;
}
#define VERTEX(v, colour) GXPosition3u16((v).x, (v).y, 0); GXColor1u32(colour)

typedef struct Vec { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
void fn_8019D768(Vec, Vec *);
void fn_8019D8A4(Vec *);
void PSVECScale(Vec *, Vec *, f32);
void PSMTXMultVec(Mtx, Vec *, Vec *);
void PSMTXRotRad(Mtx, u8, f32);

/* One of the pieces drawn here: its length and half its width, a count that grows by `step`
   each time it is drawn, how it is turned, and its colour (the low byte stays 0). */
typedef struct Piece {
    u8 pad0[4];
    s16 length;
    s16 width;
    s16 age;
    s16 step;
    u8 padC[0x18 - 0xC];
    Mtx turn;
    u32 colour;
} Piece;
/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u32 flags;
    Vec centre;
    u8 pad10[0xFE - 0x10];
    s16 timer;
    u8 pad100[0x2FDA4 - 0x100];
    Piece pieces[60];
} State;
#define ST ((State *)lbl_80338248)
/* The screen-effect flag words, one bit per effect: as the game sets them, as latched for
   this frame, and as they were latched before that (see fn_801AD494). */
typedef struct EffectFlags { u8 pad[0xa98]; u32 requested[1]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)
#define EFFECT_BIT(effect) (0x80000000U >> ((effect) & 31))
#define NEWLY_SET(word, effect) ((EFFECTS->current[word] ^ EFFECTS->previous[word]) & EFFECTS->current[word] & EFFECT_BIT(effect))

/* A screen effect, called with its flag bit number. Restarts its timer when the bit is newly
   set; once the timer reaches 60 it clears the bit and that of effect 15. Until then it draws
   the screen picture enlarged by 10 pixels about the view point (the stored one, or one
   worked out from the player's position), and over it up to 60 four-cornered pieces that
   point away from the view point, each at its own angle. 16 more pieces are drawn on each
   call and they grow to full size over the first 40. A piece gets a new random size, angle
   and colour when its count runs out, when its number is the timer's last value, or when the
   bit is newly set. */
void fn_801AE72C(s32 effect)
{
    Vec in[4];
    Vec out[4];
    Vec mid[2];     /* only the first is used; the original's stack frame has room for two */
    Vec at;
    Vec view;
    Vec *p;
    s16 i, j;
    s32 alpha;
    s32 base;
    s32 x, y, w, h;
    /* Matching aid: one variable for the clear and for the test in the loop. Used in both
       places, it keeps the compiler from moving the shift out of the loop. */
    s32 word;
    u16 count;
    u32 part;
    f32 scale;
    f32 sx, sy;

    if (NEWLY_SET(effect >> 5, effect)) {
        ST->timer = 0;
    }
    if (ST->timer == 30) {
        fn_800E28FC(0x14000000, 0, -1, 30, 0);
    }
    if (ST->timer >= 60) {
        word = effect >> 5;
        EFFECTS->requested[word] &= ~EFFECT_BIT(effect);
        EFFECTS->requested[0] &= ~0x10000;
        fn_800E28FC(0x14000000, -1, 0, 30, 0);
        return;
    }
    ST->timer++;
    if (ST->flags & 1) {
        view = ST->centre;
        p = &view;
    } else {
        GameEntity *player = &lbl_802C6280;
        at = *(Vec *)&player->transform.position;
        at.y += *(f32 *)((u8 *)player->value84 + 0x64);
        fn_8019D768(at, &view);
        p = &view;
    }
    fn_8019D8A4(p);
    base = -0x100;
    sx = view.x / 512.0f * 10.0f;
    sy = view.y / 448.0f * 10.0f;
    fn_801A94E0();
    alpha = ST->timer * 16;
    if (alpha > 0xff) alpha = 0xff;
    fn_801A9614(0, alpha | base, 4, 5, 0, 0);
    x = 0; y = 0; w = 0x200; h = 0x1c0;
    fn_801A9AE4(x, y, w, h,
        (s16)(((f32)x + sx) * 256.0f / 512.0f),
        (s16)(((f32)y + sy) * 256.0f / 448.0f),
        (s16)(((f32)w - (10.0f - sx)) * 256.0f / 512.0f),
        (s16)(((f32)h - (10.0f - sy)) * 256.0f / 448.0f));
    fn_801A9614(4, 0, 4, 5, 0, 3);
    count = ST->timer * 16;
    if (count > 60) count = 60;
    scale = (f32)ST->timer / 60.0f * 1.5f;
    if (scale > 1.0f) scale = 1.0f;
    for (i = 0; i < count && i < 0x100; i++) {
        Piece *piece = &ST->pieces[i];
        if (piece->age > 0x1ff || i == ST->timer - 1 ||
            (word = effect >> 5, NEWLY_SET(word, effect))) {
            piece->colour = 0;
            if (!(fn_8019D630() & 1)) {
                part = (fn_8019D630() << 24) | 0x80000000;
                piece->colour |= part;
            }
            if (!(fn_8019D630() & 1)) {
                part = ((u8)fn_8019D630() << 16) | 0x800000;
                piece->colour |= part;
            }
            if (!(fn_8019D630() & 1)) {
                part = ((u8)fn_8019D630() << 8) | 0x8000;
                piece->colour |= part;
            }
            if (piece->colour == 0) piece->colour = 0xffffff00;
            piece->length = fn_8019D630() * 2 % 500 + 250;
            piece->width = fn_8019D630() * 2 % 60 + 30;
            piece->age = 0;
            piece->step = (fn_8019D630() & 0xf) | 0x10;
            PSMTXRotRad(piece->turn, 'z', (f32)((u16)(s8)fn_8019D630() * 2 % 360) * 3.1415927f / 180.0f);
        }
        in[0].x = 20.0f; in[0].y = 0.0f; in[0].z = 0.0f;
        in[1].x = (s16)(piece->length / 10) + 20; in[1].y = -piece->width; in[1].z = 0.0f;
        in[2].x = (s16)(piece->length / 10) + 20; in[2].y = piece->width; in[2].z = 0.0f;
        in[3].x = piece->length + 20; in[3].y = 0.0f; in[3].z = 0.0f;
        for (j = 0; j <= 3; j++) {
            PSVECScale(&in[j], &in[j], scale);
            PSMTXMultVec(piece->turn, &in[j], &out[j]);
            out[j].x += view.x;
            out[j].y += view.y;
        }
        alpha = piece->age > 0xff ? 0x200 - piece->age : piece->age;
        if (alpha < 0) alpha = 0;
        if (alpha > 0xc0) alpha = 0xc0;
        piece->age += piece->step;
        mid[0].x = (out[0].x + out[1].x + out[2].x + out[3].x) * 0.25f;
        mid[0].y = (out[0].y + out[1].y + out[2].y + out[3].y) * 0.25f;
        mid[0].z = 0.0f;
        GXBegin(0x98, 0, 4);
        VERTEX(out[0], piece->colour);
        VERTEX(out[1], piece->colour);
        VERTEX(mid[0], piece->colour | alpha);
        VERTEX(out[3], piece->colour);
        GXBegin(0x98, 0, 4);
        VERTEX(out[3], piece->colour);
        VERTEX(out[2], piece->colour);
        VERTEX(mid[0], piece->colour | alpha);
        VERTEX(out[0], piece->colour);
    }
}
