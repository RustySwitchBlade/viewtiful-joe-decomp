#include "game.h"

typedef struct Joint {
    u8 pad0[0xA0];
    GameVec3 position;  /* 0xA0 */
} Joint;

typedef struct EffectLink {
    GameVec3 offset;    /* 0x00 */
    s32 joint;          /* 0x0C */
    u32 kind;           /* 0x10: compared with the owner's bytes 0x90 and 0x91 */
    f32 limit;          /* 0x14 */
} EffectLink;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;  /* 0x40 */
    u8 pad4C[0x98 - 0x4C];
    f32 scale;          /* 0x98 */
    f32 scaleSpeed;     /* 0x9C */
    u8 padA0[0xA4 - 0xA0];
    u8 state;           /* 0xA4 */
    u8 padA5[0xD0 - 0xA5];
    u32 flags;          /* 0xD0 */
    u8 padD4[0x114 - 0xD4];
    EffectLink link;    /* 0x114 */
    u8 pad12C[0x222 - 0x12C];
    u16 type222;        /* 0x222 */
    u8 pad224[0x258 - 0x224];
    GameEntity *owner;  /* 0x258 */
} Effect;

#define KIND(entity) (*(u32 *)&(entity)->kind90)

s32 fn_800C3358(Effect *, u32);
s32 fn_800C4C4C(Effect *);
Joint *fn_8019D610(u32, s32);

/* Keeps an effect on a joint of its owner and grows it up to a limit. The state moves on when
   there is no owner, when the owner's flags8C bit 0 is clear, when the owner's kind and state
   have changed (type 6 excepted), and when fn_800C4C4C returns 1. */
void fn_800C9CAC(Effect *effect)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *owner = effect->owner;
    EffectLink *link = &effect->link;
    Joint *joint;

    if (owner == NULL) {
        effect->state++;
        return;
    }
    if (owner->state97 == 3 && fn_800C3358(effect, 6) && owner->timer7DC <= 0.0f) {
        effect->flags |= 1;
    }
    if (!(owner->flags8C & 1)) {
        effect->state++;
        return;
    }

    joint = fn_8019D610(owner->value84, link->joint);
    effect->position.x = joint->position.x + link->offset.x;
    effect->position.y = joint->position.y + link->offset.y;
    effect->position.z = joint->position.z + link->offset.z;
    if (fn_800C3358(effect, 6)) {
        if (player->pad10E2[2] != 0) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                effect->flags |= 0x1000;
            } else {
                effect->flags &= ~0x1000;
            }
        } else {
            effect->flags |= 0x1000;
        }
    } else {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            effect->flags |= 0x1000;
        } else {
            effect->flags &= ~0x1000;
        }
    }
    if (effect->type222 != 6 && (link->kind & 0xFFFF0000) != (KIND(owner) & 0xFFFF0000)) {
        effect->state++;
    }
    if (lbl_803381B0->value52478 != 1.0f && !(effect->flags & 8)) {
        effect->scale += effect->scaleSpeed * lbl_803381B0->value52478;
    } else {
        effect->scale += effect->scaleSpeed;
    }
    if (effect->scale > link->limit) {
        effect->scale = link->limit;
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->state++;
    }
}
