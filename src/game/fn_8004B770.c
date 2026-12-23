#include "game.h"
#include "game_entity.h"
extern const f32 lbl_801F9FF0[];
extern const f32 lbl_801F9FF4[];
extern const f32 lbl_801F9FF8[];
extern const f32 lbl_801F9FFC[];
extern const f32 lbl_801FA000[];
extern const f32 lbl_801FA004[];
extern const f32 lbl_801FA008[];
extern const f64 lbl_801FA010[];
extern const f32 lbl_801FA018[];
extern const f32 lbl_801FA01C[];
extern const f32 lbl_801FA020[];
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800E348C(GameEntity* e, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* e, f32 a, f32 b);
int fn_8004B3F0(GameEntity* e, int mode);
void fn_800FE8C0(GameEntity* e, int a, int b);
void fn_800FE8D8(GameEntity* e, int a, int b, int c, int d);

void fn_8004B770(GameEntity* e, f32 range) {
    GameEntity* player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    u32 index = (e->flags98 & 3) << 2;
    e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, dt * lbl_801F9FF0[0]);
    while (e->transform.rotation.y >= lbl_801F9FF4[0]) {
        e->transform.rotation.y -= lbl_801F9FF8[0];
    }
    while (e->transform.rotation.y <= lbl_801F9FFC[0]) {
        e->transform.rotation.y += lbl_801F9FF8[0];
    }
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 2, index, 5, 6);
        if (e->value7C8 <= lbl_801FA000[0]) {
            e->value7C8 = lbl_801FA004[0];
        }
        e->state93++;
        /* fall through */
    case 1: {
        s32 b;
        f32 t;
        f32 limit;
        fn_800E36CC(e);
        fn_800FE808(e, dt * lbl_801FA008[0], e->transform.rotation.y);
        if (fn_8004B3F0(e, 0) == 0) {
            b = *((u8 *)e + 0x1042);
            t = (f32)b * lbl_801FA018[0] + lbl_801FA01C[0];
            limit = t + lbl_801FA020[0];
            if (range >= limit) {
                fn_800FE8C0(e, 1, 5);
            } else if (range <= t) {
                fn_800FE8D8(e, 1, 1, 1, 0);
            }
        }
        break;
    }
    }
}
