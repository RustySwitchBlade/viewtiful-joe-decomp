#include "game.h"
typedef f32 Mtx[3][4];
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXRotRad(Mtx, u8, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
extern void *lbl_80338248;

/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u8 pad0[0x8c];
    void *texture8C;
    u8 pad90[0x94 - 0x90];
    Mtx matrix;
    u8 padC4[0x108 - 0xc4];
    s16 timer;
    u8 pad10A[0x148 - 0x10a];
    f32 scroll148;
    f32 scroll14C;
    f32 scroll150;
    f32 scroll154;
    f32 drift158;
    f32 drift15C;
} State;
#define ST ((State *)lbl_80338248)
/* The screen-effect flag words, one bit per effect, as latched for this frame and as they
   were latched before that (see fn_801AD494). */
typedef struct EffectFlags { u8 pad[0xa9c]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)
#define EFFECT_BIT(effect) (0x80000000U >> ((effect) & 31))
#define NEWLY_SET(word, effect) (EFFECTS->current[word] & ~EFFECTS->previous[word] & EFFECT_BIT(effect))

/* One 0xA88-byte entry of the array at Game+8: only the fields used here. */
typedef struct Object {
    u8 pad0[0x8c];
    u32 flags8C;
    u8 pad90[4];
    u8 type;
    u8 pad95[0x10c - 0x95];
    void *texture10C;
    u8 pad110[0xa88 - 0x110];
} Object;
typedef struct ObjectList { u8 pad0[8]; Object *objects; u8 padC[0x3c - 0xc]; s32 count; } ObjectList;
#define LIST ((ObjectList *)lbl_803381B0)

/* A screen effect, called with its flag bit number. Restarts its timer when the bit is newly
   set. If the list holds an object of type 0x48 with flag 1 set, it draws the whole screen
   twice with that object's texture10C and an alpha that grows with the timer. The texture matrix
   is first a shift by scroll values, then a shift by others after half a turn about the y axis. */
void fn_801AE510(s32 effect)
{
    Mtx shift;
    Mtx turn;
    Object *object;
    s32 alpha;
    s32 base;

    if (NEWLY_SET(effect >> 5, effect)) {
        ST->timer = 0;
    }
    for (object = LIST->objects; object < LIST->objects + LIST->count; object++) {
        if ((object->flags8C & 1) && object->type == 0x48) break;
    }
    if (object < LIST->objects + LIST->count) {
        fn_801A94E0();
        alpha = ST->timer * 64 / 180;
        base = -0x100;
        PSMTXTrans(ST->matrix, ST->scroll148, -ST->scroll14C + ST->drift158, 1.0f);
        ST->texture8C = object->texture10C;
        fn_801A9614(0, alpha | base, 4, 5, 0, 0xa0);
        fn_801A9AE4(0, 0, 0x200, 0x1c0, 0, 0, 0x100, 0x100);
        alpha = ST->timer * 32 / 180;
        PSMTXTrans(shift, -ST->scroll150, -ST->scroll154 + ST->drift15C, 1.0f);
        PSMTXRotRad(turn, 'y', 3.1415927f);
        PSMTXConcat(shift, turn, ST->matrix);
        fn_801A9614(0, alpha | base, 4, 5, 0, 0xa0);
        fn_801A9AE4(0, 0, 0x200, 0x1c0, 0, 0, 0x100, 0x100);
    }
}
