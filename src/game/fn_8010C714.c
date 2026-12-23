#include "game.h"

typedef struct Debris {
    u8 pad0[0x58];
    GameVec3 velocity;
    u8 pad64[0xC];
    f32 gravity;
    u8 pad74[0x24];
    f32 scale;
    u8 pad9C[0x34];
    u32 flags;
    u8 padD4[0x40];
    GameVec3 start;
    u8 pad120[0x128];
    u32 flags248;
    u8 group;
} Debris;

f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
u32 fn_8019D630(void);
Debris *fn_800C513C(s32 id, s32 tag, GameVec3 *position);

void fn_8010C714(GameEntity *entity, s32 id)
{
    GameVec3 position;
    Debris *debris;
    GameVec3 *start;

    position.x = entity->transform.position.x;
    position.y = fn_8019D6A4() * 100.0f + entity->transform.position.y + 50.0f;
    position.z = fn_8019D6A4() * 100.0f + entity->transform.position.z;
    debris = fn_800C513C(id, 15, &position);
    if (debris != NULL) {
        start = &debris->start;
        debris->flags248 |= 0x40000;
        debris->group = entity->group794;
        debris->flags |= 0x2000;
        debris->velocity.y = fn_8019D704() * 2.0f + 12.0f;
        if (entity->transform.rotation.y >= 1.5707964f) {
            debris->flags |= 4;
            debris->velocity.z = 4.0f;
        } else {
            debris->velocity.z = -4.0f;
        }
        debris->velocity.z += fn_8019D704() * 2.0f;
        if (fn_8019D630() & 1) {
            debris->velocity.z = -debris->velocity.z;
        }
        debris->scale = 1.1f;
        debris->gravity = 1.8f;
        start->x = debris->velocity.x;
        start->y = debris->velocity.y;
        start->z = debris->velocity.z;
    }
}
