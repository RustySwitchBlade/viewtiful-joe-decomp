#include "game.h"

typedef struct Vec { f32 x, y, z; } Vec;
/* The fields of a node that this file touches. */
typedef struct Node Node;
struct Node {
    u8 pad0[0x30];
    f32 matrix[3][4];
    Vec position;
    u8 pad6C[0x78 - 0x6C];
    Vec vector78;
    Node *next84;
    u8 pad88[0x90 - 0x88];
    f32 rotation[4];
    u8 padA0[0xC4 - 0xA0];
    u32 flagsC4;
};
void PSMTXQuat(f32 (*)[4], f32 *);
void fn_800F8AB4(f32 (*)[4], Vec *);

void fn_801A596C(Node *owner)
{
    Vec vector;
    Node *node;
    for (node = owner->next84; node != 0; node = node->next84) {
        if (node->flagsC4 & 2) continue;
        PSMTXQuat(node->matrix, node->rotation);
        node->matrix[0][3] = node->position.x;
        node->matrix[1][3] = node->position.y;
        node->matrix[2][3] = node->position.z;
        vector = node->vector78;
        fn_800F8AB4(node->matrix, &vector);
    }
}
