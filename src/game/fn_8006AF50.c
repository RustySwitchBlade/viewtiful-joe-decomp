#include "game.h"
#include "game_entity.h"

/* A field the shared struct doesn't name yet: a pointer to a flag word. */
#define FLAGS304(e) (*(u32 **)((u8 *)(e) + 0x304))

void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* State handler driven by state92. State 0 sets the entity up, facing along z towards target820, and falls through.
   State 1 turns it about x by a step that shrinks each call and moves it at speed7F0; for a time of 60 (valueA4) it
   also rises from angle7B0 by target7B8.y. It calls fn_800FE8C0 when state2C0 or bit 0x20 of flags174 is set, or
   when the time is over and position.y is at most referenceY + 70. */
void fn_8006AF50(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = GAME_PI;
        }
        e->transform.position.y += 10.0f;
        e->valueA4 = 60.0f;
        e->value7AC = 4.0f;
        e->angle7B0 = e->transform.position.y;
        e->target7B8.y = 0.0f;
        e->state2C0 = 0;
        *FLAGS304(e) &= ~0x04000000;
        e->state92++;
        /* fall through */
    case 1:
        e->value7AC *= 0.97f;
        e->transform.rotation.x += e->value7AC * dt;
        if (e->valueA4 > 0.0f) {
            e->transform.position.y = e->angle7B0 + e->target7B8.y;
        }
        e->target7B8.y += dt * 4.0f;
        if (e->target7B8.y > 60.000004f) {
            e->target7B8.y = 60.000004f;
        }
        e->speed7F0 = -16.8f;
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        if (e->state2C0 != 0 || (e->flags174 & 0x20)) {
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
        e->valueA4 -= dt;
        if (e->valueA4 < 0.0f) {
            if (e->transform.position.y <= e->referenceY + 70.0f) {
                fn_800FE8C0(e, 3, 0);
            }
        } else {
            e->value7EC = dt * 1.8f;
        }
        break;
    }
}
