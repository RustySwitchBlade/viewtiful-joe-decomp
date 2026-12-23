#include "game.h"
void GXBegin(s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2288(void);
s32 fn_8019D630(void);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9BEC(s32, void *, u32, s32);
extern void *lbl_80338248;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { s8 s8v; s16 s16v; u32 u32v; f32 f32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo[0].f32v = x;
    GXWGFifo[0].f32v = y;
    GXWGFifo[0].f32v = z;
}
static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo[0].f32v = s;
    GXWGFifo[0].f32v = t;
}
/* The screen-effect work area: only the fields used here. */
typedef struct State { u8 pad[0x4c]; u8 texture[0xfa - 0x4c]; s16 timer; } State;
#define ST ((State *)lbl_80338248)
#define TIMER (ST->timer)
/* The screen-effect flag words, one bit per effect: as the game sets them, as fn_801A8EF0 latched them for this
   frame, and as they were latched before that. */
typedef struct EffectFlags { u8 pad[0xa98]; u32 requested[1]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)

/* A screen effect, called with its flag bit number. Restarts its timer when the bit is newly
   set, then redraws the screen picture line by line, each line shifted by a random amount that
   shrinks as the timer runs out. Clears the bit once the timer is at 0. */
void fn_801AD494(s32 effect)
{
    s16 i;
    f32 x;
    f32 left, right;
    f32 y, v;
    if (EFFECTS->current[effect >> 5] & ~EFFECTS->previous[effect >> 5] & (0x80000000U >> (effect & 31))) {
        TIMER = 60;
        fn_800E28FC(0x14000000, -0xc0, 0, 0x1e, 0);
    }
    if (TIMER <= 0) {
        EFFECTS->requested[effect >> 5] &= ~(0x80000000U >> (effect & 31));
        return;
    }
    TIMER--;
    fn_801A9BEC(4, ST->texture, 0x805c8000, 0);
    fn_801A94E0();
    fn_801A9614(3, -1, 4, 5, 1, 0);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    for (i = 0; i < 0x1c0; i++) {
        if ((u8)((u32)fn_8019D630() % 60) > TIMER) x = 0.0f;
        else x = (s8)fn_8019D630() % (TIMER * 4);
        y = i;
        v = y / 448.0f;
        left = x + 0.0f;
        right = x + 512.0f;
        GXBegin(0xa8, 0, 2);
        GXPosition3f32(left, y, 0.0f);
        GXTexCoord2f32(0.0f, v);
        GXPosition3f32(right, y, 0.0f);
        GXTexCoord2f32(1.0f, v);
    }
    fn_800E2288();
}
