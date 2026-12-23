#include "game.h"

/* The fields of a node that this file touches. */
typedef struct Node Node;
struct Node {
    u8 pad0[0x88];
    u8 kind88;
    u8 pad89[0xC8 - 0x89];
    Node *parentC8;
};

/* Follows the C8 links past nodes of kind 1, at most 31 of them, to a node of kind 2; returns 0 if there is none. */
Node *fn_801A5ADC(Node *node)
{
    s16 steps;
    if (node == 0) return 0;
    for (steps = 0; steps <= 31; steps++) {
        if (node->kind88 != 1) break;
        node = node->parentC8;
    }
    if (steps > 31) return 0;
    if (node->kind88 == 2) return node;
    return 0;
}
