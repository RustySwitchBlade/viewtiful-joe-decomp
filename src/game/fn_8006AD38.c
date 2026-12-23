#include "game.h"
#include "game_entity.h"

/* A field the shared struct doesn't name yet: a pointer to a flag word. */
#define FLAGS304(e) (*(u32 **)((u8 *)(e) + 0x304))

void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* State handler driven by state92. State 0 sets the entity up, facing along z towards target820, and falls through.
   State 1 turns it about x by a step that shrinks each call. It calls fn_800FE8C0 when state2C0 or bit 0x20 of
   flags174 is set, or when position.y is at most referenceY + 70 and state7E7 is 0. Every call then raises value7EC
   and moves the entity at speed7F0. */
void fn_8006AD38(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = GAME_PI;
        }
        e->state7E7 = 2;
        e->state2C0 = 0;
        e->value7EC = 24.0f;
        e->speed7F0 = -16.8f;
        e->flags7E8 = 0x80000100;
        e->value7AC = 4.0f;
        *FLAGS304(e) &= ~0x04000000;
        e->state92++;
        /* fall through */
    case 1:
        e->value7AC *= 0.97f;
        e->transform.rotation.x += e->value7AC * dt;
        if (e->state2C0 != 0 || (e->flags174 & 0x20)
            || (e->transform.position.y <= e->referenceY + 70.0f && e->state7E7 == 0)) {
            fn_800FE8C0(e, 3, 0);
        } else {
            offset.x = 0.0f;
            offset.y = 40.0f;
            offset.z = 0.0f;
            fn_800FE970(player, e, 0, &offset, 40.0f, 0x800, 10);
            offset.x = 0.0f;
            offset.y = -30.0f;
            offset.z = 0.0f;
            fn_800FE970(player, e, 0, &offset, 30.0f, 0x800, 10);
        }
        break;
    }
    e->value7EC += dt * (e->value7EC > 0.0f ? 1.4f : 0.7f);
    fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
}
