#include "game.h"
void GXBegin(s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
extern void *lbl_80338248;
extern Game *lbl_803381B0;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { s8 s8v; s16 s16v; u32 u32v; f32 f32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo[0].s16v = x;
    GXWGFifo[0].s16v = y;
    GXWGFifo[0].s16v = z;
}
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo[0].f32v = x;
    GXWGFifo[0].f32v = y;
    GXWGFifo[0].f32v = z;
}
static inline void GXColor1u32(u32 c) {
    GXWGFifo[0].u32v = c;
}
static inline void GXTexCoord2s16(s16 s, s16 t) {
    GXWGFifo[0].s16v = s;
    GXWGFifo[0].s16v = t;
}
#define VERTEX(px, py, c, s, t) \
    GXPosition3s16(px, py, 0);  \
    GXColor1u32(c);             \
    GXTexCoord2s16(s, t);

/* One of the 60 bands the screen is drawn in: its centre, and which side its texture is trimmed on. */
typedef struct Item { s16 x, y, flag; u8 pad[0x4c - 6]; } Item;
#define ST ((u8 *)lbl_80338248)
typedef struct State { u8 pad[0x1cda4]; Item items[60]; } State;

typedef struct Vec { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
void fn_8019D768(Vec, Vec *);
void fn_8019D8A4(Vec *);
void PSMTXMultVec(Mtx, Vec *, Vec *);
static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo[0].f32v = s;
    GXWGFifo[0].f32v = t;
}
#define LERP(a, b) (((b) - (a)) * 0.25f + (a))
/* One of the streaks or shards that fly out from the view point: where it is, how strong
   it is, the step it takes each frame and how it is turned. Both kinds have this layout. */
typedef struct Piece { s16 x, y, alpha; u8 pad[0xc - 6]; Vec dir; Mtx turn; u8 pad2[0x4c - 0x48]; } Piece;
typedef Piece Streak;
typedef Piece Shard;
s32 fn_8019D630(void);
/* The screen-effect flag words, one bit per effect, the top bit for effect 0: as the game sets them, as fn_801A8EF0
   latched them for this frame, and as they were latched before that. `effect` is the effect's number, passed by the
   loops over the second word (fn_801A910C and the three like it). */
typedef struct EffectFlags { u8 pad[0xa98]; u32 requested[1]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)
#define NEWLY_SET(effect)                                                                                     \
    ((EFFECTS->current[(effect) >> 5] ^ EFFECTS->previous[(effect) >> 5]) & EFFECTS->current[(effect) >> 5] & \
     (0x80000000U >> ((effect) & 31)))
void PSMTXRotRad(Mtx, u8, f32);
/* Turns a piece to a random even angle and sets its step to 20 units that way. */
#define TURN(o) PSMTXRotRad(o->turn, 'z', (f32)((fn_8019D630() * 2) % 360) * 3.1415927f / 180.0f); \
    PSMTXMultVec(o->turn, &step, &o->dir);

/* Moves the streaks and scatters the shards. A streak moves one step out from the view
   point (the stored one, or one worked out from the player's position) and grows
   stronger; one that has left the screen, or any streak when the level changes or
   `effect` was just switched on, starts again near the view point at a new angle. Every
   shard is put a little way out at a new angle each frame. One function-scope pointer
   serves both loops. */
void fn_801AA6A4(s32 effect)
{
    Vec view;
    Vec step;
    Vec at;
    s16 i;
    s32 count;
    s32 r;
    Piece *piece;
    if (*(u32 *)ST & 1) {
        view = *(Vec *)(ST + 4);
    } else {
        GameEntity *player = &lbl_802C6280;
        at = *(Vec *)&player->transform.position;
        at.y += *(f32 *)((u8 *)player->value84 + 0x64);
        fn_8019D768(at, &view);
    }
    fn_8019D8A4(&view);
    step.x = 20.0f;
    step.y = 0.0f;
    step.z = 0.0f;
    for (i = 0; i < (*(s8 *)(ST + 0xd0) + 1) * 0x1e && i < 0x100; i++) {
        piece = (Piece *)(ST + (i * 0x4c + 0x181a4));
        if ((u16)piece->x > 0x200 || piece->y < 0 || piece->y > 0x1c0 ||
            *(u8 *)(ST + 0xd1) != *(u8 *)(ST + 0xd0) ||
            NEWLY_SET(effect)) {
            piece->alpha = 0;
            TURN(piece)
            r = (u8)((u32)fn_8019D630() % 10);
            piece->x = piece->dir.x * (f32)r + view.x;
            piece->y = piece->dir.y * (f32)r + view.y;
        }
        piece->x = (f32)piece->x + piece->dir.x;
        piece->y = (f32)piece->y + piece->dir.y;
        piece->alpha += 0x20;
        if (piece->alpha > 0xb0) piece->alpha = 0xb0;
    }
    step.x = 20.0f;
    step.y = 0.0f;
    step.z = 0.0f;
    if (*(s16 *)(ST + 0xd4) != 0) count = (s16)(*(s8 *)(ST + 0xd0) * 0x1e + 0x11e);
    else count = (*(s8 *)(ST + 0xd0) + 1) * 0x1e;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xa9c) & 0x800000) count /= 2;
    for (i = 0; i < count && i < 0x100; i++) {
        piece = (Piece *)(ST + (i * 0x4c + 0x395a4));
        TURN(piece)
        r = (u8)((u32)fn_8019D630() % 30 + 5);
        piece->x = piece->dir.x * (f32)r + view.x;
        piece->y = piece->dir.y * (f32)r + view.y;
    }
}

/* Draws the screen picture enlarged about the view point: `amount` pixels are trimmed
   from the picture in all, split between the two sides by where the view point is.
   T scales the trim. x, y, w and h are the function's own variables, set here. */
#define ZOOMED(amount, T) \
    { \
        x = 0; y = 0; w = 0x200; h = 0x1c0; \
        fn_801A9AE4(x, y, w, h, \
            (s16)(((f32)x + T(sx)) * 256.0f / 512.0f), \
            (s16)(((f32)y + T(sy)) * 256.0f / 448.0f), \
            (s16)(((f32)w - T((amount - sx))) * 256.0f / 512.0f), \
            (s16)(((f32)h - T((amount - sy))) * 256.0f / 448.0f)); \
    }
#define WHOLE(v) v
#define BY_PROGRESS(v) (f32)*(s16 *)(ST + 0xd2) * v

/* Draws the speed streaks over a slightly enlarged copy of the screen. The copy is
   zoomed by 10 pixels about the view point (the stored one, or one worked out from the
   player's position) and is stronger at higher levels. Each streak is a textured strip
   200 units long, turned by its own matrix and fainter at the inner end; the level sets
   how many are drawn. While the value at 0xd4 is set, a second copy zoomed by up to 80
   pixels goes on top. A change of level starts a screen fade first. */
void fn_801AABAC(void)
{
    Vec in[4];
    Vec tin[4];
    Vec out[4];
    Vec tout[4];
    Vec at;
    Vec view;
    Vec *p;
    s16 i, j;
    u32 alpha;
    s32 base;
    f32 sx, sy;
    s32 x, y, w, h;
    if (*(u8 *)(ST + 0xd1) != *(u8 *)(ST + 0xd0) && (*(u32 *)((u8 *)lbl_803381B0 + 0xa70) & 0x08000000) == 0)
        fn_800E28FC(0x14000000, -0xc0, 0, 0x14, 0);
    if (*(u32 *)ST & 1) {
        view = *(Vec *)(ST + 4);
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
    alpha = *(s8 *)(ST + 0xd0) * 16 + 0xb0;
    if (alpha > 0xff) alpha = 0xff;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xa9c) & 0xc00000) alpha = 0x10;
    fn_801A9614(0, alpha | base, 4, 5, 0, 0);
    ZOOMED(10.0f, WHOLE)
    fn_801A9614(0, 0, 4, 5, 0, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    in[0].x = 0.0f; in[0].y = -20.0f; in[0].z = 0.0f;
    in[1].x = 0.0f; in[1].y = 20.0f; in[1].z = 0.0f;
    in[2].x = 200.0f; in[2].y = -20.0f; in[2].z = 0.0f;
    in[3].x = 200.0f; in[3].y = 20.0f; in[3].z = 0.0f;
    tin[0].x = 0.0f; tin[0].y = 0.0f; tin[0].z = 0.0f;
    tin[1].x = 0.0f; tin[1].y = 0.0f; tin[1].z = 0.0f;
    tin[2].x = -in[2].x / 6.0f; tin[2].y = 0.0f; tin[2].z = 0.0f;
    tin[3].x = -in[3].x / 6.0f; tin[3].y = 0.0f; tin[3].z = 0.0f;
    for (i = 0; i < (*(s8 *)(ST + 0xd0) + 1) * 0x1e && i < 0x100; i++) {
        Streak *streak = (Streak *)(ST + (i * 0x4c + 0x181a4));
        for (j = 0; j <= 3; j++) {
            PSMTXMultVec(streak->turn, &in[j], &out[j]);
            PSMTXMultVec(streak->turn, &tin[j], &tout[j]);
            out[j].x += streak->x;
            out[j].y += streak->y;
            tout[j].x = (tout[j].x + out[j].x) / 512.0f;
            tout[j].y = (tout[j].y + out[j].y) / 448.0f;
        }
        alpha = streak->alpha;
        GXBegin(0x98, 0, 6);
        base = -0x100;
        GXPosition3f32(out[0].x, out[0].y, 0.0f); GXColor1u32((alpha >> 2) | base); GXTexCoord2f32(tout[0].x, tout[0].y);
        GXPosition3f32(out[1].x, out[1].y, 0.0f); GXColor1u32((alpha >> 2) | base); GXTexCoord2f32(tout[1].x, tout[1].y);
        GXPosition3f32(LERP(out[0].x, out[2].x), LERP(out[0].y, out[2].y), 0.0f); GXColor1u32(alpha | base); GXTexCoord2f32(LERP(tout[0].x, tout[2].x), LERP(tout[0].y, tout[2].y));
        GXPosition3f32(LERP(out[1].x, out[3].x), LERP(out[1].y, out[3].y), 0.0f); GXColor1u32(alpha | base); GXTexCoord2f32(LERP(tout[1].x, tout[3].x), LERP(tout[1].y, tout[3].y));
        GXPosition3f32(out[2].x, out[2].y, 0.0f); GXColor1u32((alpha >> 1) | base); GXTexCoord2f32(tout[2].x, tout[2].y);
        GXPosition3f32(out[3].x, out[3].y, 0.0f); GXColor1u32((alpha >> 1) | base); GXTexCoord2f32(tout[3].x, tout[3].y);
    }
    if (*(s16 *)(ST + 0xd4) != 0) {
        base = -0x100;
        sx = view.x / 512.0f * 80.0f;
        sy = view.y / 448.0f * 80.0f;
        fn_801A94E0();
        alpha = (*(s16 *)(ST + 0xd4) * 0xff) / 16;
        fn_801A9614(0, alpha | base, 4, 5, 0, 0);
        ZOOMED(80.0f, BY_PROGRESS)
    }
}


/* Draws the shards as thin quads 400 units out from the centre, each turned by its own
   matrix, fainter at the inner end. How many are drawn follows the state's level; half
   as many while the bit of effect 8 is set. Before that it hands the view point (the stored
   one, or one worked out from the player's position) to fn_8019D8A4. */
void fn_801AB364(void)
{
    Vec in[4];
    Vec out[4];
    Vec at;
    Vec view;
    Vec *p;
    s32 count;
    s16 i, j;
    u32 alpha;
    s32 base;
    if (*(u32 *)ST & 1) {
        view = *(Vec *)(ST + 4);
        p = &view;
    } else {
        GameEntity *player = &lbl_802C6280;
        at = *(Vec *)&player->transform.position;
        at.y += *(f32 *)((u8 *)player->value84 + 0x64);
        fn_8019D768(at, &view);
        p = &view;
    }
    fn_8019D8A4(p);
    fn_801A94E0();
    fn_801A9614(4, 0, 4, 5, 0, 3);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    in[0].x = 0.0f;
    in[0].y = -1.0f;
    in[0].z = 0.0f;
    in[1].x = 0.0f;
    in[1].y = 1.0f;
    in[1].z = 0.0f;
    in[2].x = 400.0f;
    in[2].y = -(*(s8 *)(ST + 0xd0) * 2 + 8);
    in[2].z = 0.0f;
    in[3].x = 400.0f;
    in[3].y = *(s8 *)(ST + 0xd0) * 2 + 8;
    in[3].z = 0.0f;
    if (*(s16 *)(ST + 0xd4) != 0) count = (s16)(*(s8 *)(ST + 0xd0) * 0x1e + 0x11e);
    else count = (*(s8 *)(ST + 0xd0) + 1) * 0x1e;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xa9c) & 0x800000) count /= 2;
    for (i = 0; i < count && i < 0x100; i++) {
        Shard *shard = (Shard *)(ST + (i * 0x4c + 0x395a4));
        for (j = 0; j <= 3; j++) {
            PSMTXMultVec(shard->turn, &in[j], &out[j]);
            out[j].x += shard->x;
            out[j].y += shard->y;
        }
        base = -0x100;
        alpha = 0x80;
        if (*(s16 *)(ST + 0xd4) != 0) alpha = 0xff;
        GXBegin(0x98, 0, 4);
        GXPosition3f32(out[0].x, out[0].y, 0.0f);
        GXColor1u32((alpha >> 2) | base);
        GXPosition3f32(out[1].x, out[1].y, 0.0f);
        GXColor1u32((alpha >> 2) | base);
        GXPosition3f32(out[2].x, out[2].y, 0.0f);
        GXColor1u32(alpha | base);
        GXPosition3f32(out[3].x, out[3].y, 0.0f);
        GXColor1u32(alpha | base);
    }
}

/* Gives a band a new height and the side the game is currently on. */
#define RESPAWN(item) \
    item->y = (s8)fn_8019D630() * 2 + 0xe0; \
    item->flag = *(u8 *)((u8 *)lbl_803381B0 + 0x1bf4);
#define MOVE(item, speed) item->x = (f32)item->x - (f32)(dir * (speed)) * 1.4f;

/* Moves the bands. Each of the three sets (60, 60 and 20 of them) slides left or right by
   its side; a band that has left the screen, or any band when `effect` was just switched
   on, starts again from the far edge. The third set only moves in two of the states. */
void fn_801AB704(s32 effect)
{
    s16 i;
    s32 dir;
    Item *item;
    s32 gone;
    s16 x;
    for (i = 0; i < 0x100;) {
        u8 *base = ST;
        s32 at = i * 0x4c + 0x1cda4;
        item = (Item *)(ST + at);
        gone = 0;
        if (item->flag == 0) {
            x = fn_8019D630() * 2 + 0x2c8;
            dir = 1;
            gone = *(s16 *)(base + at) < -0xc8;
        } else {
            x = -(fn_8019D630() * 2 + 0xc8);
            dir = -1;
            if (*(s16 *)(base + at) > 0x2c8) gone = 1;
        }
        if (gone || NEWLY_SET(effect)) {
            item->x = x;
            RESPAWN(item)
        }
        MOVE(item, 0x32)
        i++;
        if (i >= 60) break;
    }
    for (i = 0; i < 0x100;) {
        u8 *base = ST;
        s32 at = i * 0x4c + 0x219a4;
        item = (Item *)(ST + at);
        gone = 0;
        if (item->flag == 0) {
            x = fn_8019D630() * 2 + 0x390;
            dir = 1;
            gone = *(s16 *)(base + at) < -0xc8;
        } else {
            x = -(fn_8019D630() * 2 + 0x190);
            dir = -1;
            if (*(s16 *)(base + at) > 0x2c8) gone = 1;
        }
        if (gone || *(u8 *)(ST + 0xd7) != *(u8 *)(ST + 0xd6) || NEWLY_SET(effect)) {
            item->x = x;
            RESPAWN(item)
        }
        MOVE(item, 0x1e)
        i++;
        if (i >= 60) break;
    }
    if (((*(s8 *)(ST + 0xd6) == 0 && *(s16 *)(ST + 0xd8) == -1) || (*(s8 *)(ST + 0xd6) == 2 && *(s16 *)(ST + 0xd8) == 1)) && *(s16 *)(ST + 0xda) != 0) {
        for (i = 0; i < 0x100;) {
            s32 at = i * 0x4c + 0x265a4;
            item = (Item *)(ST + at);
            gone = 0;
            if (item->flag == 0) {
                dir = 1;
                gone = *(s16 *)(ST + at) < -0xc8;
            } else {
                dir = -1;
                if (*(s16 *)(ST + at) > 0x2c8) gone = 1;
            }
            if (gone || *(u8 *)(ST + 0xd7) != *(u8 *)(ST + 0xd6) || NEWLY_SET(effect)) {
                item->x = (s8)fn_8019D630() * 4 + 0x100;
                RESPAWN(item)
            }
            MOVE(item, 0x1e)
            i++;
            if (i >= 20) break;
        }
    }
}

/* Draws the backdrop, then each band as a strip of three quads (dark, bright, mid-grey from
   left to right, the first a quarter of the width), then the backdrop again in two of the
   states. When `effect` was just switched on, it starts a screen fade first, unless bit
   0x08000000 of Game's word at 0xA70 is set. */
void fn_801ABBA4(s32 effect)
{
    u8 *game = (u8 *)lbl_803381B0;
    u32 *current = (u32 *)(game + 0xa9c);
    u32 *previous = (u32 *)(game + 0xaa0);
    s16 i;
    s16 u0, u1;
    s32 l, r;
    if ((*(u32 *)((u8 *)current + ((effect >> 5) << 2)) & ~*(u32 *)((u8 *)previous + ((effect >> 5) << 2)) &
         (0x80000000U >> (effect & 31))) &&
        ((*(u32 *)(game + 0xa70) & 0x08000000) == 0))
        fn_800E28FC(0x14000000, -0xc0, 0, 0x1e, 0);
    fn_801A94E0();
    fn_801A9614(0, -0x80, 4, 5, 0, 0);
    if (*(u8 *)((u8 *)lbl_803381B0 + 0x1bf4) == 0) { u0 = 2; u1 = 0x102; }
    else { u0 = -2; u1 = 0xfd; }
    fn_801A9AE4(0, 0, 0x200, 0x1c0, u0, 0, u1, 0x100);
    fn_801A9614(2, 0, 4, 5, 0, 1);
    for (i = 0; i < 0x100;) {
        Item *item = &((State *)lbl_80338248)->items[i];
        s16 left, right, top, bottom, t0, t1;
        if (item->flag == 0) { l = 10; r = 0; }
        else { l = 0; r = 10; }
        left = item->x - 0xc8;
        right = item->x + 0xc8;
        top = item->y - 0x14;
        bottom = item->y + 0x14;
        u0 = (left + l) / 2;
        u1 = (right - r) / 2;
        t0 = (top << 8) / 448;
        t1 = (bottom << 8) / 448;
        GXBegin(0x98, 0, 6);
        VERTEX(left, top, 0x1010102c, u0, t0)
        VERTEX(left, bottom, 0x1010102c, u0, t1)
        VERTEX(left + (right - left) / 4, top, 0x101010b0, u0 + (u1 - u0) / 4, t0)
        VERTEX(left + (right - left) / 4, bottom, 0x101010b0, u0 + (u1 - u0) / 4, t1)
        VERTEX(left + (right - left), top, 0x10101058, u0 + (u1 - u0), t0)
        VERTEX(left + (right - left), bottom, 0x10101058, u0 + (u1 - u0), t1)
        i++;
        if (i >= 60) break;
    }
    {
        if (((*(s8 *)(ST + 0xd6) == 0 && *(s16 *)(ST + 0xd8) == -1) || (*(s8 *)(ST + 0xd6) == 2 && *(s16 *)(ST + 0xd8) == 1)) && *(s16 *)(ST + 0xda) != 0) {
            if (*(u8 *)((u8 *)lbl_803381B0 + 0x1bf4) == 0) { l = 10; r = 0; }
            else { l = 0; r = 10; }
            fn_801A94E0();
            { s32 v = -0x100; v |= *(s16 *)((u8 *)lbl_80338248 + 0xda) << 3; fn_801A9614(0, v, 4, 5, 0, 0); }
            fn_801A9AE4(0, 0, 0x200, 0x1c0, (u32)l >> 1, 0, (0x200 - r) >> 1, 0x100);
        }
    }
}

#define ITEMS(offset) ((Item *)(ST + (offset)))

/* Draws two more sets of bands as thin four-cornered strips, each corner an offset from the
   band's centre: 60 always, and 20 wider ones in the two states fn_801ABBA4 also tests. */
void fn_801ABF58(void)
{
    Vec out[4];
    Vec offs[4];
    s16 i, j;
    Item *item;

    fn_801A94E0();
    fn_801A9614(4, 0, 4, 5, 0, 3);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    offs[0].x = -200.0f; offs[0].y = 0.0f; offs[0].z = 0.0f;
    offs[1].x = 0.0f; offs[1].y = 2.0f; offs[1].z = 0.0f;
    offs[2].x = 0.0f; offs[2].y = -2.0f; offs[2].z = 0.0f;
    offs[3].x = 200.0f; offs[3].y = 0.0f; offs[3].z = 0.0f;
    for (i = 0; i < 0x100;) {
        item = &ITEMS(0x219a4)[i];
        for (j = 0; j < 4; j++) {
            out[j].x = offs[j].x + (f32)item->x;
            out[j].y = offs[j].y + (f32)item->y;
        }
        GXBegin(0x98, 0, 4);
        GXPosition3f32(out[0].x, out[0].y, 0.0f); GXColor1u32(0xFFFFFF10);
        GXPosition3f32(out[1].x, out[1].y, 0.0f); GXColor1u32(0xFFFFFF40);
        GXPosition3f32(out[2].x, out[2].y, 0.0f); GXColor1u32(0xFFFFFF40);
        GXPosition3f32(out[3].x, out[3].y, 0.0f); GXColor1u32(0xFFFFFF10);
        i++;
        if (i >= 60) break;
    }
    offs[0].x = -400.0f; offs[0].y = 0.0f; offs[0].z = 0.0f;
    offs[1].x = 0.0f; offs[1].y = 4.0f; offs[1].z = 0.0f;
    offs[2].x = 0.0f; offs[2].y = -4.0f; offs[2].z = 0.0f;
    offs[3].x = 400.0f; offs[3].y = 0.0f; offs[3].z = 0.0f;
    if (((*(s8 *)(ST + 0xd6) == 0 && *(s16 *)(ST + 0xd8) == -1) || (*(s8 *)(ST + 0xd6) == 2 && *(s16 *)(ST + 0xd8) == 1)) && *(s16 *)(ST + 0xda) != 0) {
        for (i = 0; i < 0x100;) {
            item = &ITEMS(0x265a4)[i];
            for (j = 0; j < 4; j++) {
                out[j].x = offs[j].x + (f32)item->x;
                out[j].y = offs[j].y + (f32)item->y;
            }
            GXBegin(0x98, 0, 4);
            GXPosition3f32(out[0].x, out[0].y, 0.0f); GXColor1u32(0xFFFFFF34);
            GXPosition3f32(out[1].x, out[1].y, 0.0f); GXColor1u32(0xFFFFFFD0);
            GXPosition3f32(out[2].x, out[2].y, 0.0f); GXColor1u32(0xFFFFFFD0);
            GXPosition3f32(out[3].x, out[3].y, 0.0f); GXColor1u32(0xFFFFFF34);
            i++;
            if (i >= 20) break;
        }
    }
}

s32 fn_8019D630(void);
typedef struct Sway { u8 pad[0xe2]; s16 width; s16 height; s16 timer; s16 odd; } Sway;
#define SWAY ((Sway *)lbl_80338248)

/* Steps the sway fn_801AC43C uses. It restarts when `effect` was just switched on; then its timer
   counts down (faster on odd beats) and restarts from a random value when it runs out, while the
   width grows and the height shrinks. */
void fn_801AC350(s32 effect)
{
    u8 *game = (u8 *)lbl_803381B0;
    u32 *current = (u32 *)(game + 0xa9c);
    u32 *previous = (u32 *)(game + 0xaa0);
    s32 t;

    if (*(u32 *)((u8 *)current + ((effect >> 5) << 2)) & ~*(u32 *)((u8 *)previous + ((effect >> 5) << 2)) &
        (0x80000000U >> (effect & 31))) {
        SWAY->timer = 0;
        SWAY->width = 100;
        SWAY->height = 80;
        SWAY->odd = 0;
    }
    t = (u16)SWAY->timer;
    if (t & 0x8000) {
        SWAY->timer = (fn_8019D630() >> 1) & 0xFF;
        SWAY->odd ^= 1;
    } else {
        s32 u = t - 1;
        SWAY->timer = u - SWAY->odd;
    }
    if (SWAY->odd != 0) {
        SWAY->width += 3;
        SWAY->height -= 2;
    } else {
        SWAY->width += 2;
        SWAY->height -= 1;
    }
}

void fn_801AD060(s32);
void fn_800E2288(void);
extern f32 lbl_8024A5DC[256];   /* one period of a wave, 256 steps */

/* How far a grid point of `row` is pushed, in pixels. */
static inline f32 Wave(s16 phase, s32 row) {
    return lbl_8024A5DC[(u8)(phase + row * 10)] * 10.0f;
}
#define WAVE(v, row) Wave(SWAY->v / 10, row)

/* Draws the screen as a 10 by 10 grid of textured quads whose inner corners are pushed
   around by the wave table, phased by the sway's width and height; the outer edges stay on
   the screen's border. When `effect` was just switched on, it starts a screen fade first,
   unless bit 0x08000000 of Game's word at 0xA70 is set. */
void fn_801AC43C(s32 effect)
{
    u8 *game = (u8 *)lbl_803381B0;
    u32 *current = (u32 *)(game + 0xa9c);
    u32 *previous = (u32 *)(game + 0xaa0);
    s16 i, j;

    if ((*(u32 *)((u8 *)current + ((effect >> 5) << 2)) & ~*(u32 *)((u8 *)previous + ((effect >> 5) << 2)) &
         (0x80000000U >> (effect & 31))) &&
        ((*(u32 *)(game + 0xa70) & 0x08000000) == 0))
        fn_800E28FC(0x14000000, 0x8080ff40, 0, 0x1e, 0);
    fn_801A94E0();
    fn_801A9614(0, 0xd0d0ffd0, 4, 5, 0, 0);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            f32 x[4], y[4], s[4], t[4];
            f32 x0 = (f32)j * 512.0f / 10.0f, x1 = (f32)(j + 1) * 512.0f / 10.0f;
            f32 y0 = (f32)i * 448.0f / 10.0f, y1 = (f32)(i + 1) * 448.0f / 10.0f;
            x[0] = WAVE(width, i) + x0;
            y[0] = WAVE(height, i) + y0;
            x[1] = WAVE(width, i) + x1;
            y[1] = WAVE(height, i) + y0;
            x[2] = WAVE(width, i + 1) + x0;
            y[2] = WAVE(height, i + 1) + y1;
            x[3] = WAVE(width, i + 1) + x1;
            y[3] = WAVE(height, i + 1) + y1;
            if (j == 0) { x[0] = 0.0f; x[2] = 0.0f; }
            if (j == 9) { x[1] = 512.0f; x[3] = 512.0f; }
            if (i == 0) { y[0] = 0.0f; y[1] = 0.0f; }
            if (i == 9) { y[2] = 448.0f; y[3] = 448.0f; }
            s[0] = (f32)j / 10.0f;
            s[2] = (f32)j / 10.0f;
            s[1] = (f32)(j + 1) / 10.0f;
            s[3] = (f32)(j + 1) / 10.0f;
            t[0] = (f32)i / 10.0f;
            t[1] = (f32)i / 10.0f;
            t[2] = (f32)(i + 1) / 10.0f;
            t[3] = (f32)(i + 1) / 10.0f;
            GXBegin(0x98, 0, 4);
            GXPosition3f32(x[0], y[0], 0.0f); GXTexCoord2f32(s[0], t[0]);
            GXPosition3f32(x[1], y[1], 0.0f); GXTexCoord2f32(s[1], t[1]);
            GXPosition3f32(x[2], y[2], 0.0f); GXTexCoord2f32(s[2], t[2]);
            GXPosition3f32(x[3], y[3], 0.0f); GXTexCoord2f32(s[3], t[3]);
        }
    }
    fn_801AD060(4);
    fn_800E2288();
}

void PSMTXIdentity(Mtx);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXRotRad(Mtx, u8, f32);
void GXLoadTexMtxImm(Mtx, u32, s32);
void fn_800EA148(Mtx);

/* Draws the backdrop through a texture matrix that turns it 20 degrees about its centre and
   enlarges it by 1%. */
void fn_801AC8E0(void)
{
    Mtx step;
    Mtx matrix;
    fn_801A94E0();
    fn_801A9614(0, -0x30, 4, 5, 0, 0);
    PSMTXIdentity(matrix);
    PSMTXTrans(step, -0.5f, -0.5f, 0.0f);
    PSMTXConcat(step, matrix, matrix);
    PSMTXScale(step, 1.01f, 1.01f, 0.0f);
    PSMTXConcat(step, matrix, matrix);
    PSMTXRotRad(step, 'z', 0.34906587f);
    PSMTXConcat(step, matrix, matrix);
    PSMTXTrans(step, 0.5f, 0.5f, 0.0f);
    PSMTXConcat(step, matrix, matrix);
    fn_800EA148(matrix);
    GXLoadTexMtxImm(matrix, 0x1e, 1);
    fn_801A9AE4(0, 0, 0x200, 0x1c0, 0, 0, 0x100, 0x100);
    fn_801AD060(4);
}

f32 sqrtf(f32);
void fn_801A9BEC(s32, void *, s32, s32);
/* The ring's state: bit 0 of flags says the centre is given; timer is its inner radius. */
typedef struct Ring { u32 flags; f32 x, y; u8 pad[0xec - 0xc]; s16 timer; } Ring;
#define RING ((Ring *)lbl_80338248)

/* Draws a ring that grows from the centre: 36 ten-degree segments, each a strip of six
   vertices from the inner radius (timer) to timer + limit, the inner edge faint. The
   radius grows by 20 a call and starts again when `effect` was just switched on; past
   the screen's half-diagonal (limit) the function clears the effect's bit and draws
   nothing. After the ring the backdrop is drawn four times, shifted two units each way,
   fading out as the ring grows.

   `count` is never read. It is not a claim about the original source: the function
   matches without it except for the order of five pointers the compiler keeps on the
   stack (0x108..0x118(r1)), and that order follows the size of a table the compiler
   sizes by the function's instruction count before optimising. Three to six more
   instructions there, of any kind that leaves no code behind, give the original's
   order. The rest (the plain `for` over i with `(i + 1) * 10` written inline, the
   inner loop on its own variable, `fade` assigned inside the loop) is what reproduces
   the original's registers. */
void fn_801ACA14(s32 effect)
{
    Vec srcPos[4];
    Vec srcTex[4];
    Vec pos[4];
    Vec tex[4];
    Mtx m;
    Vec centre;
    s16 limit;
    s32 fade;
    s32 count = 0;
    s32 i, k;
    u8 *game = (u8 *)lbl_803381B0;
    u32 *current = (u32 *)(game + 0xa9c);
    u32 *previous = (u32 *)(game + 0xaa0);
    if (*(u32 *)((u8 *)current + ((effect >> 5) << 2)) & ~*(u32 *)((u8 *)previous + ((effect >> 5) << 2)) &
        (0x80000000U >> (effect & 31)))
        RING->timer = 0;
    RING->timer += 0x14;
    limit = sqrtf(115712.0f);
    if (RING->timer > limit) {
        u32 *requested = (u32 *)((u8 *)lbl_803381B0 + 0xa98);
        *(u32 *)((u8 *)requested + ((effect >> 5) << 2)) &= ~(0x80000000U >> (effect & 31));
        return;
    }
    fn_801A94E0();
    fn_801A9614(0, 0, 4, 5, 0, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    srcPos[0].x = RING->timer;
    srcPos[0].y = 0.0f;
    srcPos[0].z = 0.0f;
    srcPos[2].x = RING->timer + limit;
    srcPos[2].y = 0.0f;
    srcPos[2].z = 0.0f;
    srcTex[0].x = 0.0f;
    srcTex[0].y = 0.0f;
    srcTex[0].z = 0.0f;
    srcTex[2].x = -(srcPos[2].x - srcPos[0].x) / 6.0f;
    srcTex[2].y = 0.0f;
    srcTex[2].z = 0.0f;
    if (RING->flags & 1) {
        centre.x = RING->x;
        centre.y = RING->y;
    } else {
        centre.x = 256.0f;
        centre.y = 224.0f;
    }
    for (i = 0; i <= 35; i++) {
        PSMTXRotRad(m, 'z', (f32)(i * 10) * 3.1415927f / 180.0f);
        PSMTXMultVec(m, &srcPos[0], &pos[0]);
        PSMTXMultVec(m, &srcPos[2], &pos[2]);
        PSMTXMultVec(m, &srcTex[0], &tex[0]);
        PSMTXMultVec(m, &srcTex[2], &tex[2]);
        count += 4;
        PSMTXRotRad(m, 'z', (f32)((i + 1) * 10) * 3.1415927f / 180.0f);
        PSMTXMultVec(m, &srcPos[0], &pos[1]);
        PSMTXMultVec(m, &srcPos[2], &pos[3]);
        PSMTXMultVec(m, &srcTex[0], &tex[1]);
        PSMTXMultVec(m, &srcTex[2], &tex[3]);
        count += 4;
        for (k = 0; k < 4; k++) {
            pos[k].x += centre.x;
            pos[k].y += centre.y;
            tex[k].x = (tex[k].x + pos[k].x) * 0.001953125f;
            tex[k].y = (tex[k].y + pos[k].y) / 448.0f;
        }
        GXBegin(0x98, 0, 6);
        count += 6;
        fade = -0x100;
        GXPosition3f32(pos[0].x, pos[0].y, 0.0f);
        GXColor1u32(0xffffff3f);
        GXTexCoord2f32(tex[0].x, tex[0].y);
        GXPosition3f32(pos[1].x, pos[1].y, 0.0f);
        GXColor1u32(0xffffff3f);
        GXTexCoord2f32(tex[1].x, tex[1].y);
        GXPosition3f32(LERP(pos[0].x, pos[2].x), LERP(pos[0].y, pos[2].y), 0.0f);
        GXColor1u32(0xffffffff);
        GXTexCoord2f32(LERP(tex[0].x, tex[2].x), LERP(tex[0].y, tex[2].y));
        GXPosition3f32(LERP(pos[1].x, pos[3].x), LERP(pos[1].y, pos[3].y), 0.0f);
        GXColor1u32(0xffffffff);
        GXTexCoord2f32(LERP(tex[1].x, tex[3].x), LERP(tex[1].y, tex[3].y));
        GXPosition3f32(pos[2].x, pos[2].y, 0.0f);
        GXColor1u32(0xffffffff);
        GXTexCoord2f32(tex[2].x, tex[2].y);
        GXPosition3f32(pos[3].x, pos[3].y, 0.0f);
        GXColor1u32(0xffffffff);
        GXTexCoord2f32(tex[3].x, tex[3].y);
    }
    fn_801A9BEC(4, (u8 *)lbl_80338248 + 0x4c, 0x805c8000, 0);
    fn_801A94E0();
    fade |= 0x40 - (RING->timer << 6) / limit;
    fn_801A9614(0, fade, 4, 5, 1, 0);
    fn_801A9AE4(2, 2, 0x202, 0x1c2, 0, 0, 0x100, 0x100);
    fn_801A9AE4(-2, 2, 0x1fe, 0x1c2, 0, 0, 0x100, 0x100);
    fn_801A9AE4(2, -2, 0x202, 0x1be, 0, 0, 0x100, 0x100);
    fn_801A9AE4(-2, -2, 0x1fe, 0x1be, 0, 0, 0x100, 0x100);
    fn_800E2288();
}
