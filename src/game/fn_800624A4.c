#include "game.h"

f32 fn_800E90EC(GameVec3 *, GameVec3 *);
f32 fn_800E9358(GameVec3 *, GameVec3 *, f32, f32);
void fn_800EA58C(u8 *, s32, u8 *, s32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
f32 sqrtf(f32);
extern f32 lbl_8033810C;

void fn_800624A4(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 *target;
    GameVec3 *pos;
    f32 rot;

    if (e->transform.rotation.y > 1.5707964f) {
        e->transform.position.z = e->transform.position.z - 2.0f * lbl_8033810C;
    } else {
        e->transform.position.z = e->transform.position.z + 2.0f * lbl_8033810C;
    }
    {
        u8 *o = *(u8 **)((u8 *)e + 0x1060);
        fn_800EA58C(o, 0, o + 0xAC, 6, 2.0f);
    }
    
    {
        u8 *o = *(u8 **)((u8 *)e + 0x1064);
        fn_800EA58C(o, 0, o + 0xAC, 6, 2.0f);
    }
    target = &player->transform.position;
    pos = &e->transform.position;
    if (sqrtf(fn_800E90EC(pos, target)) < 300.0f) {
        fn_800FE8C0(e, 1, 0);
        return;
    }
    rot = e->transform.rotation.y + fn_800E9358(pos, target, e->transform.rotation.y, lbl_8033810C * 0.0017453294f);
    e->transform.rotation.y = rot;
    if (rot >= 3.1415927f) {
        do {
            rot -= 6.2831855f;
        } while (rot >= 3.1415927f);
        e->transform.rotation.y = rot;
    }
    {
        f32 r = e->transform.rotation.y;
        if (r <= -3.1415927f) {
            f32 t;
            do {
                t = r + 6.2831855f;
                r = t;
            } while (t <= -3.1415927f);
            e->transform.rotation.y = t;
        }
    }
}
