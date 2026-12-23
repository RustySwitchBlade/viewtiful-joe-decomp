#include "game.h"

void AXFreeVoice(void *);
void MIXReleaseChannel(void *);

typedef struct Node {
    u16 flags;
    u8 pad2[0xE];
    u8 *child;
    struct Node *link;
} Node;

void fn_80121DE0(Node *n) {
    u16 count;
    Node *link;

    if (!(n->flags & 8)) {
        count = *(u16 *)(n->child + 0x146);
        if (count == 0) {
            MIXReleaseChannel(n->child);
            AXFreeVoice(n->child);
            link = n->link;
            if (link != 0) {
                link->flags = count;
                *(s32 *)((u8 *)link + 0x14) = count;
            }
            n->flags = count;
            n->link = (Node *)(u32)count;
            n->child = (u8 *)(u32)count;
        }
    }
}
