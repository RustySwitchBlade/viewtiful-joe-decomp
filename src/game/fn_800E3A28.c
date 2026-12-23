#include "game.h"
#include "game_math.h"

/* fn_800E3A28 and fn_800E3F34 are one file: their constant pools run back to back from
   0x80201E28. */

typedef struct Quat { f32 x, y, z, w; } Quat;

typedef struct Joint {
    u8 pad0[0x60];
    GameVec3 position;          /* 0x60 */
    u8 pad6C[0xC];
    GameVec3 scale;             /* 0x78 */
    struct Joint *next;         /* 0x84 */
    u8 pad88[8];
    Quat rotation;              /* 0x90 */
} Joint;

typedef struct JointAnim {
    s32 *track;                 /* 0x00 */
    s32 *track4;                /* 0x04 */
    s16 frame;                  /* 0x08 */
    u8 padA[2];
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
    u8 pad2C[8];
    f32 value34;                /* 0x34 */
    f32 value38;                /* 0x38 */
    u8 pad3C[2];
    s16 count3E;                /* 0x3E */
} JointAnim;

s32 fn_800E490C(GameVec3 *out, void *track, void *track4, s8 part, s32 channel, s16 frame, u8 weight);
s32 fn_800E4A44(Quat *out, void *track, void *track4, s8 part, s32 channel, s16 frame, u8 weight);
void fn_800E4B58(GameVec3 *from, GameVec3 *to, f32 amount, GameVec3 *out);
void C_QUATSlerp(Quat *p, Quat *q, Quat *r, f32 t);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);

/* Sets the rotation, position and scale of every joint in the list to the track's keys at the
   current frame, or moves them part of the way there. */
void fn_800E3A28(JointAnim *anim, Joint *root)
{
    GameVec3 v;
    Quat q;
    s32 *track = anim->track;
    Joint *joint = root;
    f32 speed = 1.0f;
    s32 part = 1;
    s32 saved = 1;
    f32 fraction;
    f32 amount;
    s32 flip;

    if (anim->flags & 4) {
        speed = 2.0f;
    }
    if (anim->flags & 2) {
        speed = 0.5f;
    }
    fraction = anim->time28 - (s32)anim->time28;
    if (anim->flags & 0x40) {
        f32 step = anim->value34 * anim->value38 * speed;

        fraction -= anim->value24 * step;
        if (anim->value10 >= 1.1920929e-07f) {
            amount = step / (anim->value10 + 1.0f);
        } else {
            amount = step / fraction;
        }
    } else if (anim->value10 >= 1.1920929e-07f) {
        amount = anim->value34 * anim->value38 * speed / (anim->value10 + 1.0f);
    } else {
        amount = anim->value34 * anim->value38 * speed / (1.0f - fraction);
    }
    if (amount > 1.0f) {
        amount = 1.0f;
    }
    if (amount < 0.0f) {
        amount = 0.0f;
    }

    do {
        flip = 0;
        if ((anim->flags & 0x100) && anim->mirrorParts != 0) {
            flip = 1;
        }
        if (flip) {
            s32 other = anim->mirrorParts[part - 1];

            if (other < 0) {
                flip = 0;
            } else {
                saved = part;
                part = other + 1;
            }
        }
        if (track[0] != 0) {
            if ((anim->value10 >= 1.1920929e-07f || anim->value34 != 1.0f || anim->value38 != 1.0f || speed != 1.0f)
                && (!(anim->flags & 0x400) || anim->count3E != 0)) {
                if (fn_800E4A44(&q, anim->track, anim->track4, part, 0, anim->frame, anim->weightE)) {
                    if (flip) {
                        q.y = -q.y;
                        q.z = -q.z;
                    }
                    C_QUATSlerp(&joint->rotation, &q, &joint->rotation, amount);
                }
            } else {
                if (fn_800E4A44(&joint->rotation, anim->track, anim->track4, part, 0, anim->frame, anim->weightE)) {
                    if (flip) {
                        joint->rotation.y = -joint->rotation.y;
                        joint->rotation.z = -joint->rotation.z;
                    }
                }
            }
            if (joint->rotation.w == 0.0f) {
                joint->rotation.w = 0.00014f;
            }
        }
        if (track[1] != 0) {
            if ((anim->value10 >= 1.1920929e-07f || anim->value34 != 1.0f || anim->value38 != 1.0f || speed != 1.0f)
                && (!(anim->flags & 0x800) || joint != root || anim->count3E != 0)
                && (!(anim->flags & 0x400) || anim->count3E != 0)) {
                if (fn_800E490C(&v, anim->track, anim->track4, part, 1, anim->frame, anim->weightE)) {
                    if (flip) {
                        v.x = -v.x;
                    }
                    fn_800E4B58(&joint->position, &v, amount, &joint->position);
                }
            } else {
                if (fn_800E490C(&joint->position, anim->track, anim->track4, part, 1, anim->frame, anim->weightE)) {
                    if (flip) {
                        joint->position.x = -joint->position.x;
                    }
                }
            }
        }
        if (track[2] != 0) {
            if ((anim->value10 >= 1.1920929e-07f || anim->value34 != 1.0f || anim->value38 != 1.0f || speed != 1.0f)
                && (!(anim->flags & 0x400) || anim->count3E != 0)) {
                if (fn_800E490C(&v, anim->track, anim->track4, part, 2, anim->frame, anim->weightE)) {
                    fn_800E4B58(&joint->scale, &v, amount, &joint->scale);
                }
            } else {
                fn_800E490C(&joint->scale, anim->track, anim->track4, part, 2, anim->frame, anim->weightE);
            }
        }
        if (flip) {
            part = saved;
        }
        part++;
        joint = joint->next;
    } while (joint != 0);
}

/* Adds part 0's position key at the current frame to position, scaled by value10 / (value10 + 1)
   if value10 isn't zero. */
void fn_800E3F34(JointAnim *anim, GameVec3 *position)
{
    GameVec3 step;
    s32 flip = 0;

    if ((anim->flags & 0x100) && anim->mirrorParts != 0) {
        flip = 1;
    }
    if (anim->value10 >= 1.1920929e-07f) {
        if (fn_800E490C(&step, anim->track, anim->track4, 0, 1, anim->frame, anim->weightE)) {
            if (flip) {
                step.x = -step.x;
            }
            PSVECScale(&step, &step, 1.0f - 1.0f / (anim->value10 + 1.0f));
            PSVECAdd(position, &step, position);
        }
    } else {
        fn_800E490C(&step, anim->track, anim->track4, 0, 1, anim->frame, anim->weightE);
        if (flip) {
            step.x = -step.x;
        }
        PSVECAdd(position, &step, position);
    }
}
