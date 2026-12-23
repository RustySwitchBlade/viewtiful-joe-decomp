#include "game.h"
#include "game_math.h"

#define GAME lbl_803381B0

/* What fn_8019D610 returns; only its position is used here. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;

/* The object this function moves; only the fields used here. */
typedef struct FollowPart {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x94 - 0x88];
    u8 state94;
    u8 pad95[0x9C - 0x95];
    s16 index9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 previousZ;
    u8 padA8[0xB0 - 0xA8];
    f32 previousY;
    u8 padB4[0x250 - 0xB4];
    struct FollowPart *link250;
    u8 pad254[0x2D4 - 0x254];
    f32 referenceY;
    u8 pad2D8[0x7C4 - 0x2D8];
    GameVec3 vector7C4;
    u8 pad7D0[0x7EC - 0x7D0];
    f32 value7EC; /* y speed */
    u8 pad7F0[0x1060 - 0x7F0];
    struct FollowPart *links1060[2];
} FollowPart;

ModelNode *fn_8019D610(u32, s32);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

/* Turns the part about x by the z distance link250 has moved since the last call, in degrees. When state94 is 0x25,
   does the same for links1060[0], takes x and z from the node index9C selects plus an offset, and lets y fall at
   value7EC, but no lower than 35 below the node or 85 above referenceY. */
void fn_8006FE90(FollowPart *part)
{
    f32 dt = GAME->value52484;
    FollowPart *owner;
    ModelNode *node;

    if (part->link250 != NULL) {
        /* Both arms do the same; the original still has the compare. */
        if (part->state94 == 0x25) {
            part->transform.rotation.x += (part->previousZ - part->link250->transform.position.z) * GAME_PI / 180.0f;
        } else {
            part->transform.rotation.x += (part->previousZ - part->link250->transform.position.z) * GAME_PI / 180.0f;
        }
        part->previousZ = part->link250->transform.position.z;
    }
    if (part->state94 == 0x25) {
        owner = part->links1060[0];
        part->transform.rotation.x += (part->previousZ - owner->transform.position.z) * GAME_PI / 180.0f;
        part->previousZ = owner->transform.position.z;
        node = fn_8019D610(part->links1060[1]->value84, part->index9C);
        part->previousY = part->transform.position.y;
        part->transform.position = node->position;
        PSVECAdd(&part->transform.position, &part->links1060[1]->vector7C4, &part->transform.position);
        part->transform.position.y = part->previousY;
        part->value7EC -= dt * 1.8f;
        if (part->value7EC < -22.0f) {
            part->value7EC = -22.0f;
        }
        part->transform.position.y += part->value7EC * dt;
        if (part->transform.position.y < node->position.y - 35.0f) {
            part->transform.position.y = node->position.y - 35.0f;
        }
        if (part->transform.position.y < part->referenceY + 85.0f) {
            part->transform.position.y = part->referenceY + 85.0f;
            part->value7EC = 0.0f;
        }
    }
}
