#include "game.h"

/* One joint of the model chain that starts at the entity's offset 0x84; only the fields used here. */
typedef struct Joint {
    u8 pad0[0x84];
    struct Joint *next;
    u8 pad88[0xA0 - 0x88];
    GameVec3 position;
    u8 padAC[0xC4 - 0xAC];
    u32 flagsC4;
    struct Joint *parent;
    u8 padCC[0x100 - 0xCC];
    f32 length;
    GameMatrix matrix104;
    GameVec3 vector134;
} Joint;

typedef struct JointEntity {
    u8 pad0[0x84];
    Joint *joints;
    u8 pad88[0x778 - 0x88];
    f32 value778;
} JointEntity;

/* One chain of three joints: its first joint's id, a direction, and flags for that joint. */
typedef struct JointSetup {
    s32 id;
    GameVec3 direction;
    u32 flags;
} JointSetup;

f32 sqrtf(f32);
void PSMTXTranspose(GameMatrix in, GameMatrix out);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *out);
f32 fn_800E90A4(GameVec3 *a, GameVec3 *b);
void fn_800E0624(const GameVec3 *a, const GameVec3 *b, GameMatrix out);
Joint *fn_8019D610(Joint *, s32);

/*
 * Prepares the joints for fn_800E01F8: stores each joint's distance to its parent, then marks the first and third joint
 * of every listed chain and stores in the first joint the inverse of the orientation fn_800E0624 builds from the chain
 * and the listed direction, and that orientation's x axis (vector134).
 */
void fn_800DFFE0(JointEntity *entity, JointSetup *setups, int count, f32 value)
{
    GameVec3 direction;
    GameVec3 up;
    GameMatrix matrix;
    Joint *joints = entity->joints;
    Joint *joint;
    Joint *start;
    Joint *end;
    s16 i;

    entity->value778 = value;
    for (joint = joints; joint != NULL; joint = joint->next) {
        if (joint->parent != NULL && joint->parent != (Joint *)entity) {
            joint->length = sqrtf(fn_800E90A4(&joint->position, &joint->parent->position));
        }
    }
    for (i = 0; i < count; i++, setups++) {
        start = fn_8019D610(joints, setups->id);
        end = start->next->next;
        start->flagsC4 |= 4;
        end->flagsC4 |= 0x10;
        up = setups->direction;
        PSVECSubtract(&end->position, &start->position, &direction);
        fn_800E0624(&direction, &up, matrix);
        PSMTXTranspose(matrix, start->matrix104);
        up.x = 1.0f;
        up.y = 0.0f;
        up.z = 0.0f;
        PSMTXMultVec(matrix, &up, &start->vector134);
        start->flagsC4 |= setups->flags;
        if (start->flagsC4 & 0x20) {
            if (start->vector134.x < 0.0f) start->flagsC4 |= 8;
        } else if (start->flagsC4 & 0x40) {
            if (start->vector134.y < 0.0f) start->flagsC4 |= 8;
        } else {
            if (start->vector134.z < 0.0f) start->flagsC4 |= 8;
        }
    }
}
