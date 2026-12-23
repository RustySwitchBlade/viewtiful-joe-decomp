#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))
#define PLAYER (&lbl_802C6280)

typedef struct Walker {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0xA2 - 0x92];
    u16 timerA2;
    f32 valueA4;
    f32 valueA8;
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x790 - 0xB4];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    GameVec3 start7AC;
    GameVec3 pad7B8;
    GameVec3 target7C4;
    u8 pad7D0[0x9B4 - 0x7D0];
    u16 mode9B4;
    s16 flags9B6;
    s16 index9B8;
    u8 pad9BA[0x9E0 - 0x9BA];
    GameVec3 value9E0;
    f32 value9EC;
    u8 pad9F0[0xA14 - 0x9F0];
    s32 flagsA14;
    u8 padA18[0x109C - 0xA18];
    GameEntity *target109C;
} Walker;

void fn_8008BE04(Walker *);
s32 fn_8018A114(GameVec3 *, s16);
s32 fn_80129D10(s32, s32);
void fn_8008BE94(GameVec3 *, f32, f32);

void fn_8008B094(Walker *e)
{
    GameEntity *player = PLAYER;
    GameEntity *best = NULL;
    f32 nearest = 10000.0f;
    GameEntity *o;
    f32 d;
    f32 dz;
    register f32 frames __asm__("fr11"); /* matching aid: the compiler otherwise picks fr0 */
    f32 dy;

    if ((s16)--e->timerA2 < 0) {
        fn_8008BE04(e);
        e->timerA2 = 0x40;
    }
    e->flags8C |= 0x3000;
    e->flags7A8 &= ~0x20;
    if (lbl_803381B0->flagsA8C & 0x2000) return;

    for (o = lbl_803381B0->entityListC78; o != NULL; o = o->next784) {
        if ((o->flags8C & 0x140007) == 0x40007 && o != (GameEntity *)e && (o->flags790 & 1) && o->state94 != 9) {
            d = e->transform.position.z - o->transform.position.z;
            if (d < 0.0f) d = -d;
            if (nearest > d) {
                nearest = d;
                best = o;
            }
        }
    }
    d = e->transform.position.z - player->transform.position.z;
    if (d < 0.0f) d = -d;
    if (best != NULL && nearest < d) {
        e->target109C = best;
        e->mode9B4 = AT(u16, best, 0x1260);
    } else {
        e->target109C = player;
    }
    dz = e->target109C->transform.position.z - e->transform.position.z;
    if (dz < 0.0f) dz = -dz;
    dy = e->target109C->transform.position.y - e->transform.position.y;
    if (dy < 0.0f) dy = -dy;
    if (e->flagsA14 < 0 && fn_8018A114(&e->target109C->vector19C, e->index9B8) == 0) return;
    if (dz < 200.0f && dy < 300.0f) {
        e->state91 = 1;
        if (e->target109C == player) fn_80129D10(0, 0x60);
        e->flagsA14 &= 0x7FFFFFFF;
        frames = 40.0f;
        e->value9E0.x = e->target109C->position184.x;
        e->value9E0.y = e->target109C->position184.y;
        e->value9E0.z = e->target109C->position184.z;
        e->value9EC = e->target109C->referenceY;
        e->flags790 |= 0x08000000;
        e->timerB0 = 0.0f;
        e->valueA8 = 1.0f / frames;
        e->start7AC = e->transform.position;
        e->target7C4 = e->target109C->transform.position;
        fn_8008BE94(&e->target7C4, -60.0f, player->transform.rotation.y);
        if (e->target109C == player) lbl_803381B0->flagsA8C |= 0x2000;
    }
}
