#include "game_entity.h"
#include "game.h"

void fn_80044CDC(GameEntity *);
void fn_800A26D0(GameEntity *);
int fn_800A28E8(int);
GameWorldObject *fn_800C503C(int, int, u32, int);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
u32 fn_8019D630(void);

/* State handler driven by state92: 0 sets up and falls into 1, which moves the entity
 * until valueA4 passes 22; 2 spawns object 0x107 and falls into 3, which waits for fn_800E36CC. */
void fn_800442C0(GameEntity *e)
{
    GameWorldObject *object;
    u8 state = e->state92;
    f32 step = lbl_803381B0->value52484;

    switch (state) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_80044CDC(e);
        }
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (e->state1041 == 2) {
            fn_800A26D0(e);
        }
        fn_80129E1C(e, 3, 0);
        if (e->timer7DC <= 0.0f) {
            e->countFB4 += fn_800A28E8(0x96);
        }
        e->state830 = state;
        fn_800E348C(e, 0x5C, 0, 0, 1);
        e->state7E7 = 1;
        e->value7EC = 10.0f;
        e->speed7F0 = -8.96f;
        e->valueA4 = 0.0f;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->value7EC += step * 0.9f;
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        e->valueA4 += step;
        if (e->valueA4 > 22.0f) {
            if ((s16)e->value1050 > 0) {
                e->state830 = 0;
            }
            if (e->countFB4 > 0x1C1 || e->state1041 == 1) {
                if (e->state95 & 1) {
                    fn_800FE8C0(e, 1, 3);
                } else {
                    fn_800FE8C0(e, 1, 2);
                }
                e->value7D7 = (fn_8019D630() & 1) + 1;
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        }
        break;
    case 2:
        fn_800E348C(e, 0x5C, 0, 0, 1);
        if ((fn_8019D630() & 3) > 1) {
            fn_80129E1C(e, 3, 0);
        }
        object = fn_800C503C(0x107, 1, e->value84, 4);
        if (object != NULL) {
            object->flagsD0 |= 0x2008;
            if (e->transform.rotation.y >= 1.5707964f) {
                object->flagsD0 |= 4;
            }
            object->value238 = 10.0f;
            object->position90.z = 1.2f;
        }
        e->state92++;
    case 3:
        if (fn_800E36CC(e)) {
            e->state830 = 0;
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        }
        break;
    }
}
