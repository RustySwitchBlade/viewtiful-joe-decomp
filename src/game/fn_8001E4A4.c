#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800A28E8(int a);
int fn_8019D630(void);
int fn_800E36CC(void* object);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 sqrtf(f32 x);
void fn_8001EB18(GameEntity* entity, int mode);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_8001E4A4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x10, 0, 0, 0);
        switch (fn_8019D630() & 7) {
        case 0:
            fn_80129E1C(entity, 0x2F, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x30, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x31, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x32, 1);
            break;
        case 4:
            fn_80129E1C(entity, 0x33, 1);
            break;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if (entity->timer7DC <= 0.0f) {
            entity->countFB4 += fn_800A28E8(100);
        }
        if (entity->timerB0 <= 0.0f) {
            entity->timerB0 = 60.0f;
        }
        entity->value7D3++;
        entity->state92++;
    case 1:
        if (entity->timer7DC <= 0.0f) {
            if (entity->flag7D0 != 0 && (entity->timerB0 -= step) <= 0.0f) {
                entity->state830 = 0xFF;
            }
            if (entity->value7D3 > (fn_8019D630() & 3) + 10) {
                if (entity->flag7D0 != 0) {
                    entity->state830 = 0xFF;
                    if (entity->countFB4 > 0x257 &&
                        sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position)) <= 290.0f) {
                        fn_800E36CC(entity);
                        fn_8001EB18(entity, 3);
                        return;
                    }
                } else {
                    entity->timerAC = 2.0f;
                }
            }
        }
        if (fn_800E36CC(entity) != 0) {
            if (entity->timer7DC <= 0.0f) {
                if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                    fn_800FE8C0(entity, 1, 0xC);
                } else if (entity->flag7D0 == 0) {
                    fn_800FE8C0(entity, 1, 0xB);
                } else {
                    fn_800FE8C0(entity, 1, 0);
                }
            } else {
                fn_800FE8C0(entity, 1, 9);
            }
        }
        break;
    }
}
