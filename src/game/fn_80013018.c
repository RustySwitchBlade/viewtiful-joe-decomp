#include "game.h"
#include "game_entity.h"

int fn_800A1C24(GameEntity* entity, int type);
int fn_800E95A8(const GameTransform* a, const GameTransform* b);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
int fn_8000DD44(GameEntity* entity);
u32 fn_8019D630(void);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Looks for a nearby type-0xF partner and picks a joint attack or a solo action */
void fn_80013018(GameEntity* entity) {
    int far = 0;
    GameEntity* player = &lbl_802C6280;
    GameEntity* partner;
    GameEntity* other;

    if (lbl_803381B0->flagsAA8 & 0x1280) {
        return;
    }
    if (player->kind90 != 1) {
        return;
    }
    if (fn_800A1C24(entity, 0xF) == 0) {
        fn_800FE8C0(entity, 1, 0x11);
        return;
    }
    partner = NULL;
    for (other = lbl_803381B0->entityListC78; other != NULL; other = other->next784) {
        if ((other->flags8C & 7) == 7 && other != entity && other->state94 == 0xF &&
            fn_800E95A8(&entity->transform, &other->transform) != 0) {
            if (fn_800E90A4(&entity->transform.position, &other->transform.position) <= 90000.0f) {
                partner = other;
            } else {
                far = 1;
            }
        }
    }
    if (partner == NULL) {
        if (entity->value1042 == 0 && entity->kind90 == 1 && entity->state91 <= 1) {
            if (fn_8000DD44(entity) != 0) {
                if (far == 0) {
                    fn_800FE8C0(entity, 1, 0x12);
                } else {
                    fn_800FE8C0(entity, 1, 0x11);
                }
            } else if (far == 0) {
                if (fn_8019D630() > 0x80) {
                    fn_800FE8C0(entity, 1, 0x11);
                } else {
                    fn_800FE8C0(entity, 1, 0x17);
                }
            } else {
                fn_800FE8C0(entity, 1, 0x12);
            }
        }
        return;
    }
    if (partner->kind90 == 2) {
        fn_800FE8C0(entity, 1, 0x13);
    } else if (partner->kind90 == 1 && partner->state91 > 1) {
        if (fn_8000DD44(entity) != 0) {
            fn_800FE8C0(entity, 1, 0x11);
        }
    } else if (entity->kind90 == 1 && entity->state91 > 1) {
        if (fn_8000DD44(entity) != 0) {
            fn_800FE8C0(entity, 1, 0x11);
        }
    } else if (partner->transform.position.z > entity->transform.position.z
                   ? entity->transform.position.z <= player->transform.position.z &&
                         player->transform.position.z <= partner->transform.position.z
                   : partner->transform.position.z <= player->transform.position.z &&
                         player->transform.position.z <= entity->transform.position.z) {
        switch ((int)(fn_8019D630() & 3)) {
        case 0:
            if (entity->transform.rotation.y <= 1.5707964f ? !(player->transform.rotation.y <= 1.5707964f)
                                                           : player->transform.rotation.y <= 1.5707964f) {
                fn_800FE8C0(entity, 1, 0x11);
                if (partner->timer7DC <= 0.0f) {
                    fn_800FE8C0(partner, 1, 0x13);
                }
            } else {
                fn_800FE8C0(entity, 1, 0x13);
                if (partner->timer7DC <= 0.0f) {
                    fn_800FE8C0(partner, 1, 0x11);
                }
            }
            break;
        case 1:
            if (entity->transform.rotation.y <= 1.5707964f ? !(player->transform.rotation.y <= 1.5707964f)
                                                           : player->transform.rotation.y <= 1.5707964f) {
                fn_800FE8C0(entity, 1, 0x11);
                if (partner->timer7DC <= 0.0f) {
                    fn_800FE8C0(partner, 1, 3);
                }
            } else {
                fn_800FE8C0(entity, 1, 3);
                if (partner->timer7DC <= 0.0f) {
                    fn_800FE8C0(partner, 1, 0x11);
                }
            }
            break;
        case 2:
        case 3:
            fn_800FE8C0(entity, 1, 0x13);
            if (partner->timer7DC <= 0.0f) {
                fn_800FE8C0(partner, 1, 0x13);
            }
            break;
        }
    }
}
