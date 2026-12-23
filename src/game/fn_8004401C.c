#include "game_entity.h"
#include "game.h"

void fn_80044CDC(GameEntity *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_8019CAC0(void *);

/* State handler driven by state92: 0 sets up and falls into 1, which moves the entity until valueA4
 * passes 12; 2 sets value7EC and falls into 3, which raises speed7F0 to 0 and, once position.y is at or
 * below referenceY, clears those fields and calls fn_800FE8C0 or fn_800FE8D8 depending on valueFAC. */
void fn_8004401C(GameEntity *e)
{
    u8 state = e->state92;
    f32 step = lbl_803381B0->value52484;

    switch (state) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_80044CDC(e);
        }
        fn_800E348C(e, 0x5C, 0, 0, 1);
        e->flags8C &= ~0x8000;
        e->state830 = state;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->valueA4 = 0.0f;
        e->state7E7 = 1;
        e->value7EC = 10.0f;
        e->speed7F0 = -8.4f;
        e->countA0 = 1;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->value7EC += step * 0.9f;
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        e->valueA4 += step;
        if (e->valueA4 > 12.0f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x5D, 0, 1, 8);
        e->flags8C |= 0x8000;
        e->value7EC = 3.4f;
        e->state92++;
    case 3:
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        fn_800E36CC(e);
        e->speed7F0 += step * 0.4f;
        if (e->speed7F0 > 0.0f) {
            e->speed7F0 = 0.0f;
        }
        if (e->transform.position.y <= e->referenceY) {
            if (e->state95 <= 1) {
                if (e->objectFEC != NULL) {
                    fn_8019CAC0(e->objectFEC);
                    e->objectFEC = NULL;
                }
                if (e->objectFF0 != NULL) {
                    fn_8019CAC0(e->objectFF0);
                    e->objectFF0 = NULL;
                }
            }
            e->flags7E8 = 0;
            e->value7EC = 0.0f;
            e->state7E7 = 0;
            e->pad9A[0] = 0; /* the byte at 0x9A */
            e->speed7F0 = 0.0f;
            e->flags7A8 &= ~0x10;
            e->countA0 = 0;
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                fn_800FE8D8(e, 2, 1, 4, 0);
            }
        }
        break;
    }
}
