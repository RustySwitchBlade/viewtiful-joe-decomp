#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800A1B68(GameEntity* entity);
int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800133F8(GameEntity* entity, int flag);

/* Backflip retreat: up to five flips, then lands and picks the next action */
void fn_8001108C(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 9, 0, 0, 3);
        entity->flags8C &= ~0x8000;
        entity->flags7A8 |= 0x10;
        if (entity->state93 != 0) {
            if (entity->transform.rotation.y < 1.5707964f) {
                entity->transform.rotation.y = 3.1415927f;
            } else {
                entity->transform.rotation.y = 0.0f;
            }
        } else if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        fn_800A1B68(entity);
        entity->flags7A8 &= ~0x100;
        entity->timer7DC = 0.0f;
        entity->state92++;
        entity->state93 = 0;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        fn_800FE808(entity, frame * 4.0f, entity->transform.rotation.y);
        break;
    case 2:
        fn_800E348C(entity, 0xA, 0, 4, 1);
        fn_80129E1C(entity, 6, 0);
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            fn_80129E1C(entity, 6, 0);
            if (++entity->state93 > 4) {
                entity->state92 = 4;
            } else {
                entity->state92 = 2;
            }
        }
        fn_800FE808(entity, frame * 8.0f, entity->transform.rotation.y);
        break;
    case 4:
        fn_800E348C(entity, 0xB, 0, 0, 6);
        entity->flags8C |= 0x8000;
        entity->state92++;
    case 5:
        fn_800FE808(entity, frame * 4.0f, entity->transform.rotation.y);
        if (fn_800E36CC(entity) != 0) {
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                entity->state7E7 |= 1;
            }
            entity->flags7A8 &= ~0x10;
            if (entity->state94 == 0x14) {
                if (entity->state95 == 0) {
                    if (fn_8019D630() & 1) {
                        fn_800FE8D8(entity, 1, 1, 3, 0);
                    } else {
                        fn_800FE8C0(entity, 1, 0x25);
                    }
                } else {
                    fn_800133F8(entity, 0);
                }
            }
            if (entity->state94 == 0x81) {
                if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                    fn_800FE8C0(entity, 1, 8);
                } else if (entity->value1042 == 0) {
                    entity->state830 = 0xFF;
                    fn_800FE8C0(entity, 1, 0xD);
                } else {
                    fn_800FE8C0(entity, 1, 0);
                }
            } else if (entity->state94 == 0xF) {
                if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                    fn_800FE8C0(entity, 1, 8);
                } else if (entity->value1042 == 0) {
                    entity->state830 = 0xFF;
                    fn_800FE8C0(entity, 1, 0x11);
                } else {
                    fn_800FE8C0(entity, 1, 0);
                }
            } else if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 8);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}
