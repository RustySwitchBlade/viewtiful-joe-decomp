#include "game.h"
f64 fn_801B5398(f64);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void fn_801A9BEC(s32, void *, u32, s32);
extern void *lbl_80338248;

/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u8 pad0[0x4c];
    u8 texture[0xc4 - 0x4c];
    s8 *texels;
    u8 padC8[0xcc - 0xc8];
    u8 size;
    u8 padCD[0x41a0 - 0xcd];
    s8 texelData[0x3e1b2 - 0x41a0];
    s16 angles[16][16];
} State;
#define ST ((State *)lbl_80338248)
/* The screen-effect flag words, one bit per effect: as the game sets them, as latched for
   this frame, and as they were latched before that (see fn_801AD494). */
typedef struct EffectFlags { u8 pad[0xa98]; u32 requested[1]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)
#define EFFECT_BIT(effect) (0x80000000U >> ((effect) & 31))
#define NEWLY_SET(word, effect) ((EFFECTS->current[word] ^ EFFECTS->previous[word]) & EFFECTS->current[word] & EFFECT_BIT(effect))

/* A screen effect, called with its flag bit number. Keeps one angle in degrees per texel of a
   16 by 16 texture. When the bit is newly set, the angles grow from row to row, one full turn
   over the 16 rows. Each call sets the first byte of every texel to 128 plus 40 times the sine
   of its angle, adds 4 degrees to all the angles and draws the screen picture. */
void fn_801AD170(s32 effect)
{
    s32 x, y;

    ST->texels = ST->texelData;
    ST->size = 16;
    if (NEWLY_SET(effect >> 5, effect)) {
        for (y = 0; y < ST->size; y++) {
            for (x = 0; x < ST->size; x++) {
                ST->angles[y][x] = y * 360 / ST->size;
            }
        }
    }
    for (y = 0; y < ST->size; y++) {
        for (x = 0; x < ST->size; x++) {
            /* The texture is stored in blocks of 4 by 4 texels, two bytes each. */
            s32 column = x % 4 + x / 4 * 16;
            s32 row = y / 4 * 4;
            s32 offset = (column + y % 4 * 4 + row * ST->size) * 2;
            s8 *texels = ST->texels;
            f32 angle = (f32)ST->angles[y][x] * 3.1415927f / 180.0f;
            /* Matching aid: added as integers, to keep the offset as the store's first operand. */
            *(s8 *)(offset + (s32)texels) = fn_801B5398(angle) * 40.0 + 128.0;
        }
    }
    for (y = 0; y < ST->size; y++) {
        for (x = 0; x < ST->size; x++) {
            ST->angles[y][x] += 4;
            if (ST->angles[y][x] > 360) ST->angles[y][x] -= 360;
        }
    }
    fn_801A9BEC(4, ST->texture, 0x805c8000, 0);
    fn_801A94E0();
    fn_801A9614(0, -1, 4, 5, 1, 0x10);
    fn_801A9AE4(0, 0, 0x200, 0x1c0, 0, 0, 0x100, 0x100);
}
