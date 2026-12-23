#include "game.h"
extern u8 lbl_802177D8[];
void fn_800DD9A0(GameEntity *e, void *a);
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity *e, int a, int b);

void fn_800535A8(GameEntity *e) {
    e->value2E8 = 100.0f;
    e->flags8C &= ~0x00000700;
    e->flags8C &= ~0x00008000;
    e->valueFAC = 0;
    e->value832 = 0xA;
    fn_800DD9A0(e, lbl_802177D8);
    fn_800E348C(e, 1, 0, 0x80000401, 0);
    e->transform.rotation.y = 0.0f;
    e->value78 = 1.35f;
    e->value7C = 1.35f;
    e->scale80 = 1.35f;
    if (e->state95 == 1) {
        e->flags8C &= ~0x1000;
        fn_800FE8C0(e, 1, 2);
    } else if (e->state95 == 2) {
        e->flags8C |= 0x10000000;
        e->flags7A8 &= ~1;
        e->flags7A8 |= 0x10;
        fn_800FE8C0(e, 1, 6);
    } else if (e->state95 >= 3 && e->state95 <= 7) {
        e->flags8C &= ~0x1000;
        fn_800FE8C0(e, 1, 7);
    } else {
        fn_800FE8C0(e, 1, 0);
    }
}
