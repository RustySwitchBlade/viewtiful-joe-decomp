#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FA9A0[];
extern const f32 lbl_801FA9A4[];
extern const f32 lbl_801FA9A8[];
extern const f32 lbl_801FA9AC[];
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800E36CC(void* object);

void fn_800569BC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0, 0, 1, 6);
        entity->index9C = 30 + (fn_8019D630() & 0xF) + entity->flags98;
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0, 0);
        }
        entity->state92 = 1;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, dt * lbl_801FA9A0[0]);
        while (entity->transform.rotation.y >= lbl_801FA9A4[0]) {
            entity->transform.rotation.y -= lbl_801FA9A8[0];
        }
        while (entity->transform.rotation.y <= lbl_801FA9AC[0]) {
            entity->transform.rotation.y += lbl_801FA9A8[0];
        }
        if (entity->index9C == 0) {
            fn_800FE8C0(entity, 1, 1);
        } else {
            entity->index9C--;
        }
        break;
    }
    fn_800E36CC(entity);
}
