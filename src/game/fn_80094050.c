#include "game.h"
#include "game_entity.h"

void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE808(GameEntity *e, f32 a, f32 b);

typedef struct {
    u8 pad0[0xC0];
    u8 *linkC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} Sub94050;

void fn_80094050(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    Sub94050 *sub = (Sub94050 *)((u8 *)e + 0x5E8);
    GameEntity *player = &lbl_802C6280;
    u8 *link;
    if (sub->count102 == 0) {
        return;
    }
    link = sub->linkC0;
    if (*(GameEntity **)(link + 0x28) != player) {
        fn_800FE8C0(e, 1, 0);
    }
    *(GameVec3 *)((u8 *)e + 0x7AC) = (*(GameEntity **)(link + 0x28))->transform.position;
    if (e->transform.position.y != e->referenceY + 50.0f) {
        fn_800FE8C0(e, 2, 2);
    }
    if (e->transform.position.z < ((GameVec3 *)((u8 *)e + 0x7AC))->z) {
        e->speed7F0 = -10.0f;
    } else {
        e->speed7F0 = 10.0f;
    }
    fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
    e->speed7F0 = 0.0f;
}
