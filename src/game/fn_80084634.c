#include "game.h"
#include "game_entity.h"

f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
void fn_80084890(void *entity);
int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);

/* State handler driven by state92. State 0 sets the entity up, turning it to 0 or pi about y depending on target820,
   and falls through. State 1 calls fn_800FE970 with the player, or fn_800FE8C0 once valueA8 passes 360,
   state2C0 or a bit of flags174 is set, or the entity's height leaves its limits. value7EC grows by 1.4 per unit of
   time while it is positive and by 0.7 otherwise. */
void fn_80084634(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_80084890(e);
        }
        e->state830 = 0;
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        if (lbl_803381B0->flagsA8C & 0x40000000) {
            e->transform.rotation.y = fn_80033188(&e->target820, &e->transform.position) < 0.0f ? 0.0f : 3.1415927f;
        } else {
            e->transform.rotation.y = e->target820.z > e->transform.position.z ? 0.0f : 3.1415927f;
        }
        e->speed7F0 = 0.0f;
        e->value7EC = 24.0f;
        e->state7E7 = 2;
        e->flags7E8 = 0x80000100;
        e->state2C0 = 0;
        fn_800E348C(e, 1, 0, 5, 3);
        e->valueA8 = 0.0f;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->valueA8 += dt;
        if (e->valueA8 > 360.0f || e->state2C0 != 0 || (e->flags174 & 0x20) ||
            e->referenceY + 1500.0f <= e->transform.position.y) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->transform.position.y <= e->referenceY + 40.0f && e->state7E7 == 0) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->transform.position.y >= e->limit2E0) {
            fn_800FE8C0(e, 3, 0);
        } else {
            /* The original fills in this vector but passes a null pointer for it. */
            offset.x = 0.0f;
            offset.y = -10.0f;
            offset.z = 0.0f;
            fn_800FE970(player, e, 0, NULL, 45.0f, 0x10020000, 10);
        }
        break;
    }
    e->value7EC += dt * (e->value7EC > 0.0f ? 1.4f : 0.7f);
}
