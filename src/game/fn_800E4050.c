#include "game.h"

typedef struct JointAnim {
    s32 *track;                 /* 0x00 */
    s32 *track4;                /* 0x04 */
    s16 frame;                  /* 0x08 */
    s16 limitA;                 /* 0x0A */
    u16 flags;                  /* 0x0C */
    u8 weightE;                 /* 0x0E */
    u8 padF;
    f32 value10;                /* 0x10 */
    u8 pad14[4];
    s32 *mirrorParts;           /* 0x18: per part, the part whose keys it takes mirrored, or negative */
    u8 pad1C[8];
    s16 value24;                /* 0x24 */
    u8 pad26[2];
    f32 time28;                 /* 0x28 */
    f32 time2C;                 /* 0x2C */
} JointAnim;

s32 fn_800E490C(GameVec3 *out, void *track, void *track4, s32 part, s32 channel, s32 frame, s32 weight);
void fn_800E4B58(GameVec3 *from, GameVec3 *to, f32 amount, GameVec3 *out);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);

/* Interpolates part 0's position keys by the fraction of time28 and by the fraction of time2C, and
   sets the entity's offset268 to the first result less the second. The key each starts from counts
   as zero before frame 0 and, with flag 0x40, at or past limitA. */
void fn_800E4050(GameEntity *e)
{
    GameVec3 before;
    GameVec3 now;
    GameVec3 from;
    GameVec3 to;
    JointAnim *anim = (JointAnim *)((u8 *)e + 0xCC);
    f32 fraction;
    f32 fractionBefore;
    s32 frame;
    s32 previous;
    s32 beforePrevious;
    s32 beforeFrame;
    s32 weight;
    s32 flip;

    fraction = anim->time28 - (s32)anim->time28;
    if (fraction > 1.0f) {
        fraction = 1.0f;
    }
    if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    fractionBefore = anim->time2C - (s32)anim->time2C;
    if (fractionBefore > 1.0f) {
        fractionBefore = 1.0f;
    }
    if (fractionBefore < 0.0f) {
        fractionBefore = 0.0f;
    }
    frame = anim->frame;
    previous = frame - anim->value24;
    if (fractionBefore < fraction) {
        beforePrevious = previous;
        beforeFrame = frame;
    } else {
        beforePrevious = frame - anim->value24 * 2;
        beforeFrame = previous;
    }
    weight = anim->weightE;
    if (anim->flags & 0x40) {
        if (beforePrevious >= anim->limitA) {
            beforePrevious = -1;
        }
        if (previous >= anim->limitA) {
            previous = -1;
        }
    }
    flip = 0;
    if ((anim->flags & 0x100) && anim->mirrorParts != 0) {
        flip = 1;
    }

    if (fn_800E490C(&to, anim->track, anim->track4, 0, 1, beforeFrame, weight)) {
        if (flip) {
            to.x = -to.x;
        }
    } else {
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 0.0f;
    }
    if (beforePrevious >= 0 && fn_800E490C(&from, anim->track, anim->track4, 0, 1, beforePrevious, weight)) {
        if (flip) {
            from.x = -from.x;
        }
    } else {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
    }
    fn_800E4B58(&from, &to, fractionBefore, &before);
    if (fn_800E490C(&to, anim->track, anim->track4, 0, 1, frame, weight)) {
        if (flip) {
            to.x = -to.x;
        }
    } else {
        to.x = 0.0f;
        to.y = 0.0f;
        to.z = 0.0f;
    }
    if (previous >= 0 && fn_800E490C(&from, anim->track, anim->track4, 0, 1, previous, weight)) {
        if (flip) {
            from.x = -from.x;
        }
    } else {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
    }
    fn_800E4B58(&from, &to, fraction, &now);
    PSVECSubtract(&now, &before, &e->offset268);
}
