#include "game.h"
#include "game_entity.h"

void fn_8019C7CC(void *);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);

/* State handler, switched on 0x92: calls fn_8019C7CC on owner1060, lowers position.y while turning about y until it
   is 35 above referenceY, then counts valueFAC down to 0. */
void fn_800AB9A4(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;

    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        fn_8019C7CC(e->owner1060);
        e->owner1060 = NULL;
        fn_80129E1C(e, 8, 0);
        e->value7EC = 0.0f;
        e->state92++;
    case 1:
        e->transform.rotation.y += dt * 0.2617994f;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        e->value7EC -= dt * 0.9f;
        if (e->value7EC < -14.0f) {
            e->value7EC = -14.0f;
        }
        e->transform.position.y += e->value7EC * dt;
        if (e->transform.position.y < e->referenceY + 35.0f) {
            e->value260 = e->referenceY + 35.0f;
            e->transform.position.y = e->referenceY + 35.0f;
            e->flags7E8 = 0;
            e->value7EC = 0.0f;
            e->speed7F0 = 0.0f;
            e->state7E7 = 0;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        if (--e->valueFAC <= 0) {
            e->state830 = 0xFF;
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
}
