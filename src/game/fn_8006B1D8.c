#include "game.h"
#include "game_entity.h"

/* A field the shared struct doesn't name yet: a pointer to a flag word. */
#define FLAGS304(e) (*(u32 **)((u8 *)(e) + 0x304))

void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* State handler driven by state92. State 0 raises the entity by 30.6, sets it up and falls through. State 1 raises
   value7EC and turns the entity about x by a step that shrinks each call. It calls fn_800FE8C0 when state2C0 is set,
   or when position.y is at most referenceY + 70 or at least limit2E0. */
void fn_8006B1D8(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        e->transform.position.y += 30.6f;
        e->value7AC = 4.0f;
        e->state830 = 0;
        e->state2C0 = 0;
        e->value7EC = 30.6f;
        *FLAGS304(e) &= ~0x04000000;
        e->state92++;
        /* fall through */
    case 1:
        e->value7EC += dt * 1.4f;
        e->value7AC *= 0.97f;
        e->transform.rotation.x += e->value7AC * dt;
        if (e->state2C0 != 0 || e->transform.position.y <= e->referenceY + 70.0f
            || e->transform.position.y >= e->limit2E0) {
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
}
