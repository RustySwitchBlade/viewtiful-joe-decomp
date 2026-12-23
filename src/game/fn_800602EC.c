#include "game.h"

extern u8 lbl_802180A4[];

void fn_800DD9A0(GameEntity *, const void *);
void fn_8006186C(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Sets the entity up; state95 decides the starting values and what fn_800FE8C0 is called with. */
void fn_800602EC(GameEntity *e) {
    e->flags7A8 = 1;
    e->value832 = 10;
    e->state830 = 0;
    e->value2E8 = 100.0f;
    fn_800DD9A0(e, lbl_802180A4);
    e->flags8C &= ~0x700;
    e->valueFAC = 1;
    if (e->state95 == 0) {
        e->value25C = 0.0f;
        e->value260 = 0.0f;
        e->value264 = 0.0f;
        e->referenceY = -32000.0f;
        *(GameVec3 *)&e->value7AC = e->transform.position;
        e->transform.position = *(GameVec3 *)&e->value7C4;
        fn_8006186C(e);
        e->transform.position = *(GameVec3 *)&e->value7AC;
        fn_800FE8C0(e, 1, 0);
    } else if (e->state95 == 1 || (e->state95 >= 0x10 && e->state95 <= 0x19)) {
        e->referenceY = -32000.0f;
        fn_800FE8C0(e, 1, 1);
    } else if (e->state95 == 2 || (e->state95 >= 0x20 && e->state95 <= 0x29)) {
        e->flags8C |= 0x2000;
        e->transform.position.x = 1000.0f;
        fn_800FE8C0(e, 1, 2);
    } else {
        if (e->state95 == 3) {
            e->offset268.y = 700.0f;
        } else if (e->state95 == 4) {
            e->offset268.y = 800.0f;
        } else if (e->state95 == 5) {
            e->offset268.y = 900.0f;
        } else if (e->state95 == 6) {
            e->offset268.y = 1000.0f;
        } else if (e->state95 == 7) {
            e->offset268.y = 1100.0f;
        } else if (e->state95 == 8) {
            e->offset268.y = 1200.0f;
        } else {
            return;
        }
        e->offset268.x = 7.0f;
        e->referenceY = -32000.0f;
        fn_800FE8C0(e, 1, 1);
    }
}
