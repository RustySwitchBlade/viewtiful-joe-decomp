#include "game.h"
#include "game_entity.h"

typedef struct Target {
    GameTransform transform;
    u8 pad78[0x19C - 0x78];
    GameVec3 center19C;
    u8 pad1A8[0x250 - 0x1A8];
    GameEntity *parent250;
    u8 pad254[0x790 - 0x254];
    u32 flags790;
} Target;

typedef struct Walker {
    u8 pad0[0x790];
    u32 flags790;
    u8 pad794[0x1098 - 0x794];
    Target *found1098;
    GameEntity *target109C;
} Walker;

void fn_8008BE94(GameVec3 *, f32, f32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
f32 sqrtf(f32);

/* Tests whether o is of the kind the walker's flags790 asks for and near enough to its target; if so, stores
   it in found1098 and returns 1. The copies of o's position into pos are never read; the original makes them too. */
s32 fn_8008C204(Walker *e, Target *o)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset, pos, center, rot;

    if (e->flags790 & 0x1000) {
        if (o->flags790 & 0x4000) {
            if (o->parent250 == NULL) {
                center = o->center19C;
                pos = o->transform.position;
            } else {
                rot = o->parent250->transform.rotation;
                offset = o->transform.position;
                pos = o->parent250->transform.position;
                fn_8008BE94(&pos, offset.z, rot.y);
                pos.y += offset.y;
                fn_800067D0(player->group794, 0x80000, &pos, &o->parent250->transform.rotation, NULL, &center, NULL, 0);
            }
            if (sqrtf(fn_800E90A4(&e->target109C->vector19C, &center)) < 200.0f) {
                e->found1098 = o;
                return 1;
            }
        }
    } else if (e->flags790 & 0x8000) {
        if (o->flags790 & 0x20000) {
            if (sqrtf(fn_800E90A4(&e->target109C->vector19C, &o->center19C)) < 250.0f) {
                e->found1098 = o;
                pos = o->transform.position;
                return 1;
            }
        }
    }
    return 0;
}
