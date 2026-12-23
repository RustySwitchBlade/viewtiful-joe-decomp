#include "game.h"

void PSVECScale(GameVec3 *, GameVec3 *, f32);
void fn_80032FC0(GameVec3 *, GameVec3 *, GameVec3 *);
int fn_800A9F7C(GameEntity *entity);
void fn_800AA1F0(GameEntity *entity, int a, int b, int c, u32 d, int e);
int fn_80129E1C(GameEntity *entity, int sound, int b);
u32 fn_8019D630(void);

void fn_800A96A0(GameEntity *e) {
    GameVec3 dir;

    e->valueA8 = e->valueA4 = 0.0f;
    fn_800AA1F0(e, 3, fn_800A9F7C(e), 0, e->value84, 0);
    fn_80129E1C(e, (u8)(fn_8019D630() % 7), 1);
    fn_80032FC0(&lbl_802C6280.transform.position, &e->transform.position, &dir);
    fn_800EA3D0(&dir, &dir);
    PSVECScale(&dir, (GameVec3 *)&e->value7AC, 20.0f);
    fn_80129E1C(e, 0x2E, 1);
    e->state93 = 0;
    e->flags8C &= ~0x8000;
    e->state92++;
}
