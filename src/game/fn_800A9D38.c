#include "game.h"
#include "game_entity.h"

s32 fn_800A1C74(GameEntity *entity, s32 id, u32 mask);
void fn_800A0DB0(GameVec3 *origin, s32 amount, s32 randomVector, f32 angle);
void fn_800F947C(s32, GameVec3 *, u8);
GameWorldObject *fn_800A1FE0(GameEntity *, GameVec3 *);
GameWorldObject *fn_800A2080(GameEntity *, GameVec3 *);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(void *);
s32 fn_800A1DF8(GameEntity *, GameWorldObject *, s32);

/* State handler, switched on 0x91. State 0 moves the object fn_800A1FE0 or fn_800A2080 returns up by 64 and frees
   objectFE0; the first is kept in objectFE4 for state 1, which sets bit 31 of flags7A8 when fn_800A1DF8 returns
   nonzero. */
void fn_800A9D38(GameEntity *e)
{
    GameWorldObject *object = NULL;

    switch (e->state91) {
    case 0:
        e->flags9B6 &= ~6;
        e->value796 = 0;
        if (fn_800A1C74(e, 0xA4, 1)) {
            GameVec3 origin;

            origin.x = e->transform.position.x;
            origin.y = e->transform.position.y + 200.0f;
            origin.z = e->transform.position.z;
            fn_800A0DB0(&origin, 100, 1, 3.1415927f);
        } else {
            fn_800F947C(0, &e->transform.position, e->value831);
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            object = fn_800A1FE0(e, NULL);
            fn_80129D10(0, 0xB3);
            e->objectFE4 = object;
            e->state91++;
        } else {
            object = fn_800A2080(e, NULL);
            fn_80129D10(0, 0x70);
            e->flags7A8 |= 0x80000000;
        }
        if (object != NULL) {
            object->position.y += 64.0f;
        } else {
            e->flags7A8 |= 0x80000000;
        }
        if (e->objectFE0 != NULL) {
            fn_8019CAC0(e->objectFE0);
            e->objectFE0 = NULL;
        }
        break;
    case 1:
        if (fn_800A1DF8(e, e->objectFE4, 1)) {
            e->objectFE4 = NULL;
            e->flags7A8 |= 0x80000000;
        }
        break;
    }
}
