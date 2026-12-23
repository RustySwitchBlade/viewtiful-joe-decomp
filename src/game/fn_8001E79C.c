#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800A28E8(int a);
u32 fn_8019D630(void);
int fn_800E36CC(void* object);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 sqrtf(f32 x);
void fn_8001EB18(GameEntity* entity, int mode);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_8001E79C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 7, 0, 0, 0);
        fn_80129E1C(entity, 0xA, 1);
        fn_80129E1C(entity, 0x12, 1);
        if (entity->timer7DC <= 0.0f) {
            entity->countFB4 += fn_800A28E8(100);
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7D1 = 0;
        entity->value7D3++;
        entity->state92++;
    case 1:
        if (entity->timer7DC <= 0.0f && entity->value7D3 > (int)(fn_8019D630() & 3) + 10) {
            if (entity->flag7D0 != 0) {
                entity->state830 = 0xFF;
            } else {
                entity->timerAC = 2.0f;
            }
        }
        if (fn_800E36CC(entity) != 0) {
            if (entity->flag7D0 != 0) {
                if (entity->countFB4 > 0x257 &&
                    sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position)) <= 290.0f) {
                    fn_8001EB18(entity, 3);
                    return;
                }
                if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                    fn_800FE8C0(entity, 1, 0xC);
                } else {
                    fn_800FE8C0(entity, 1, 0);
                }
            } else {
                fn_800FE8C0(entity, 1, 0xB);
            }
        }
        break;
    }
}
