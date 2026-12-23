#include "game.h"

/* One joint of the model chain that starts at the entity's offset 0x84; only the fields used here. */
typedef struct Joint {
    GameMatrix matrix;
    u8 pad30[0x60 - 0x30];
    GameVec3 offset;
    GameVec3 rotation;
    u8 pad78[0x84 - 0x78];
    struct Joint *next;
    u8 pad88[0xA0 - 0x88];
    GameVec3 position;
    u8 padAC[0xC4 - 0xAC];
    u32 flagsC4;
    struct Joint *parent;
    u8 padCC[0xFC - 0xCC];
    f32 valueFC;
    f32 length;
    GameMatrix matrix104;
    GameVec3 vector134;
} Joint;

typedef struct JointEntity {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    Joint *joints;
    u8 pad88[0x778 - 0x88];
    f32 value778;
} JointEntity;

f32 sqrtf(f32);
f32 acosf(f32);
void PSMTXConcat(GameMatrix a, GameMatrix b, GameMatrix out);
void PSMTXMultVecSR(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
f32 fn_800E90A4(GameVec3 *a, GameVec3 *b);
void fn_800E0550(GameVec3 *a, GameVec3 *b, GameMatrix out);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);

/*
 * For each joint with flag 4: takes the joint and the two after it as a two-bone chain, bends the first two so that the
 * chain reaches the third joint's position, rebuilds their matrices, and pulls the third joint back when it is further
 * from the second than its length. Skipped when the third joint's y is more than value778 away from its valueFC.
 */
void fn_800E01F8(JointEntity *entity)
{
    GameVec3 direction;
    GameVec3 axis;
    GameMatrix matrix;
    GameVec3 delta;
    Joint *root;
    Joint *middle;
    Joint *end;
    f32 distance;
    f32 cosRoot;
    f32 cosMiddle;
    f32 angleRoot;
    f32 angleMiddle;

    for (root = entity->joints; root != NULL; root = root->next) {
        if (!(root->flagsC4 & 4)) continue;
        middle = root->next;
        end = middle->next;
        if (end->position.y > end->valueFC + entity->value778) continue;
        if (end->position.y < end->valueFC - entity->value778) continue;
        end->position.y = end->valueFC + (end->position.y - entity->transform.position.y);
        end->matrix[0][3] = end->position.x;
        end->matrix[1][3] = end->position.y;
        end->matrix[2][3] = end->position.z;
        middle->rotation.x = middle->rotation.y = middle->rotation.z = 0.0f;
        root->rotation.x = root->rotation.y = root->rotation.z = 0.0f;
        distance = sqrtf(fn_800E90A4(&root->position, &end->position));
        if (distance < middle->length + end->length) {
            cosRoot = (middle->length * middle->length + distance * distance - end->length * end->length)
                / (2.0f * middle->length * distance);
            cosMiddle = (end->length * end->length + middle->length * middle->length - distance * distance)
                / (2.0f * end->length * middle->length);
            if (cosRoot < -1.0f) cosRoot = -1.0f;
            if (cosRoot > 1.0f) cosRoot = 1.0f;
            if (cosMiddle < -1.0f) cosMiddle = -1.0f;
            if (cosMiddle > 1.0f) cosMiddle = 1.0f;
            angleRoot = acosf(cosRoot);
            angleMiddle = acosf(cosMiddle) - GAME_PI;
            if (!(root->flagsC4 & 8)) {
                angleRoot = -angleRoot;
                angleMiddle = -angleMiddle;
            }
            if (root->flagsC4 & 0x20) {
                root->rotation.x = angleRoot;
                middle->rotation.x = angleMiddle;
            } else if (root->flagsC4 & 0x40) {
                root->rotation.y = angleRoot;
                middle->rotation.y = angleMiddle;
            } else {
                root->rotation.z = angleRoot;
                middle->rotation.z = angleMiddle;
            }
        }
        PSMTXMultVecSR(root->matrix, &root->vector134, &axis);
        PSVECSubtract(&end->position, &root->position, &direction);
        fn_800E0550(&direction, &axis, matrix);
        PSMTXConcat(matrix, root->matrix104, matrix);
        fn_800F89C4(root->matrix, root->rotation);
        PSMTXConcat(matrix, root->matrix, root->matrix);
        root->matrix[0][3] = root->position.x;
        root->matrix[1][3] = root->position.y;
        root->matrix[2][3] = root->position.z;
        fn_800F89C4(middle->matrix, middle->rotation);
        middle->matrix[0][3] = middle->offset.x;
        middle->matrix[1][3] = middle->offset.y;
        middle->matrix[2][3] = middle->offset.z;
        PSMTXConcat(middle->parent->matrix, middle->matrix, middle->matrix);
        middle->position.x = middle->matrix[0][3];
        middle->position.y = middle->matrix[1][3];
        middle->position.z = middle->matrix[2][3];
        if (sqrtf(fn_800E90A4(&end->position, &middle->position)) > end->length) {
            PSVECSubtract(&end->position, &middle->position, &delta);
            fn_800EA3D0(&delta, &delta);
            PSVECScale(&delta, &delta, end->length);
            PSVECAdd(&delta, &middle->position, &end->position);
            end->matrix[0][3] = end->position.x;
            end->matrix[1][3] = end->position.y;
            end->matrix[2][3] = end->position.z;
        }
    }
}
