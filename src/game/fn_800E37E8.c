#include "game.h"

typedef struct JointAnim {
    s32 *track;                 /* 0x00 */
    s32 *track4;                /* 0x04 */
    u16 frame;                  /* 0x08 */
    u16 limitA;                 /* 0x0A */
    u16 flags;                  /* 0x0C */
    u8 weightE;                 /* 0x0E */
    u8 weightF;                 /* 0x0F */
    f32 value10;                /* 0x10 */
    f32 value14;                /* 0x14: value10 before the last step */
    s32 *mirrorParts;           /* 0x18 */
    u16 *frameEntry;            /* 0x1C: entry of frameTable the frame was read from */
    u16 *frameTable;            /* 0x20 */
    s16 value24;                /* 0x24: 1, or -1 with flag 0x40 */
    u8 pad26[2];
    f32 time28;                 /* 0x28 */
    f32 time2C;                 /* 0x2C: time28 before the last step */
    f32 length30;               /* 0x30 */
    f32 value34;                /* 0x34 */
    f32 value38;                /* 0x38 */
} JointAnim;

f32 fn_800E9F74(f32 value, int mode);

/* Steps the animation's time and looks up its frame. Returns 0 while it runs, 2 when it wraps
   around (flag 1) and 1 when it stops at its end. */
s32 fn_800E37E8(JointAnim *anim)
{
    s32 result = 0;
    f32 speed = 1.0f;

    if (anim->flags & 4) {
        speed = 2.0f;
    }
    if (anim->flags & 2) {
        speed = 0.5f;
    }
    anim->value14 = anim->value10;
    if (anim->value10 >= 1.1920929e-07f) {
        anim->value10 -= anim->value34 * anim->value38 * speed;
    }
    if (anim->value10 <= 1.1920929e-07f) {
        anim->value10 = 0.0f;
    }
    anim->time2C = anim->time28;
    anim->time28 += anim->value24 * (anim->value34 * anim->value38 * speed);
    if (anim->value34 == 1.0f && anim->value38 == 1.0f && speed == 1.0f) {
        anim->time28 = (s32)anim->time28;
    }
    anim->time28 = fn_800E9F74(anim->time28, 3);
    if (anim->flags & 0x40) {
        if (anim->time28 < 0.0f) {
            if (anim->flags & 1) {
                anim->time28 = anim->length30 - 1.0f;
                result = 2;
            } else {
                anim->time28 = 0.0f;
                anim->flags &= ~0x10;
                result = 1;
            }
        }
    } else {
        if (anim->time28 > anim->length30 - 1.0f) {
            if (anim->flags & 1) {
                anim->time28 = 0.0f;
                result = 2;
            } else {
                anim->time28 = anim->length30 - 1.0f;
                anim->flags &= ~0x10;
                result = 1;
            }
        }
    }
    anim->frameEntry = &anim->frameTable[(u32)anim->time28];
    anim->frame = *anim->frameEntry;
    anim->weightF = anim->weightE;
    return result;
}
