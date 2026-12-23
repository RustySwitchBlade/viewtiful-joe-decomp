#include "game.h"

typedef struct FollowParams {
    GameVec3 offset;
    GameVec3 start;
    f32 maxScale;
    u8 pad1C[8];
    u32 ownerId;
} FollowParams;

typedef struct Follower {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xC];
    GameVec3 velocity;
    u8 pad64[0x34];
    f32 scale;
    u8 pad9C[8];
    u8 state;
    u8 timer;
    u8 padA6[0xE];
    f32 alpha;
    u8 padB8[0x54];
    u32 flags;
    u8 pad110[4];
    FollowParams params;
    u8 pad13C[0x258 - 0x13C];
    GameEntity *owner;
} Follower;

void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

void fn_800CD48C(Follower *follower)
{
    FollowParams *params = &follower->params;
    GameEntity *owner = follower->owner;
    GameVec3 target;

    if (owner == NULL || (owner->flags8C & 7) != 7 ||
        (*(u32 *)&owner->kind90 & 0xFFFF0000) != (params->ownerId & 0xFFFF0000)) {
        follower->state = 4;
        return;
    }
    follower->alpha += 3.0f;
    if (follower->alpha > 255.0f) {
        follower->alpha = 255.0f;
    }
    if (++follower->timer > 19) {
        follower->flags = 0x100;
        follower->alpha = 255.0f;
        follower->state++;
    } else {
        target.y = owner->transform.position.y + params->offset.y;
        target.z = owner->transform.position.z + params->offset.z;
        follower->velocity.y = (target.y - params->start.y) / 20.0f;
        follower->velocity.z = (target.z - params->start.z) / 20.0f;
        PSVECAdd(&follower->position, &follower->velocity, &follower->position);
    }
    if (follower->scale <= params->maxScale) {
        follower->scale += 0.05f;
    }
}
