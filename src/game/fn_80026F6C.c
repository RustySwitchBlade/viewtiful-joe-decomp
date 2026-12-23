#include "game.h"
#include "game_entity.h"

extern u8 lbl_802152F8[];
extern s16 lbl_802153D8[][2];
int fn_80027DD4(GameEntity* entity);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
u32 fn_8019D630(void);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int abs(int value);

/* States 0-2 move towards z value7B4, faster while 200 or more away, and repeat until closer than that;
   states 3 and 4 raise valueFAC in steps, up to maxFAE, until timerB0 reaches 1000. */
void fn_80026F6C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameWorldObject* object;
    int distance;
    int area;

    fn_80027DD4(entity);
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 2, 0);
        fn_80129E1C(entity, 0x16, 0);
        entity->state93 = 0;
        area = 3;
        entity->value7AC = 0.0f;
        entity->angle7B0 = lbl_802153D8[area][0];
        entity->value7B4 = lbl_802153D8[area][1];
        if (entity->value7B4 >= entity->transform.position.z) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if ((s32)lbl_803381B0->flagsA90 < 0) {
            if (player->transform.position.y < 100.0f) {
                entity->angle7B0 = 600.0f;
            }
            if (player->transform.position.z < 1700.0f) {
                entity->value7B4 = 3600.0f;
            }
            if (player->transform.position.z > 3100.0f) {
                entity->value7B4 = 1200.0f;
            }
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0x16, 0);
        } else {
            fn_80129E1C(entity, 0x1B, 0);
        }
        fn_800E348C(entity, 4, 0, 0, 4);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->state7E7 = 1;
        distance = entity->transform.position.z - entity->value7B4;
        distance = abs(distance);
        if (distance < 200.0f) {
            entity->value7EC = 27.2f;
        } else {
            entity->value7EC = 12.8f;
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        entity->flags7A8 |= 0x10;
        entity->state92++;
    case 1:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 5, 0, 0, 4);
            entity->state92++;
        }
    case 2:
        fn_800E36CC(entity);
        distance = entity->transform.position.z - entity->value7B4;
        distance = abs(distance);
        if (distance < 200.0f) {
            fn_800FE808(entity, frame * 3.6f, entity->transform.rotation.y);
        } else {
            fn_800FE808(entity, frame * 7.2f, entity->transform.rotation.y);
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 && entity->value7EC <= 0.0f) {
            fn_80129E1C(entity, 0x17, 0);
            if (distance < 200.0f) {
                entity->state92 = 3;
            } else {
                entity->state92 = 0;
            }
            break;
        }
        if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        }
        break;
    case 3:
        fn_800E348C(entity, 0x18, 0, 1, 9);
        fn_80129E1C(entity, 9, 0);
        entity->value796 = 0;
        entity->toggle7D2 = 0;
        entity->valueA4 = 0.0f;
        entity->value7D7 = 0;
        entity->flags7A8 &= ~0x10;
        entity->timerB0 = 0.0f;
        entity->state92++;
    case 4:
        if (fn_800E36CC(entity) != 0) {
            fn_80129E1C(entity, 9, 0);
            if (entity->flags174 & 0x80) {
                object = fn_800C503C(0x23C, 1, entity->value84, 4);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    object->position90.z = 2.5f;
                    object->vector58.y = 2.0f;
                    object->value9C = 0.1f;
                    if (entity->transform.rotation.x > 1.5707964f) {
                        object->vector58.z = -5.0f;
                    } else {
                        object->vector58.z = 5.0f;
                    }
                    if (entity->state93 & 1) {
                        object->flagsD0 |= 4;
                    }
                }
            }
            if (entity->state94 == 0xB4) {
                entity->valueFAC += 150;
                entity->timerB0 += 150.0f;
            } else {
                entity->valueFAC += 100;
                entity->timerB0 += 100.0f;
            }
            if (entity->valueFAC > (s16)entity->maxFAE) {
                entity->valueFAC = entity->maxFAE;
            }
            if (entity->timerB0 >= 1000.0f) {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}

void fn_80027578(GameEntity* entity) {
    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0xF, 0, 0, 4);
        fn_80129E1C(entity, 0xA, 0);
        fn_80129E1C(entity, 0x15, 0);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7CC = 0.0f;
        lbl_803381B0->flagsA90 |= 0x80000000;
        entity->state92++;
        entity->flag7D5 = 0;
        entity->value796 = 0;
        entity->state830 = 0xF0;
        entity->flags7A8 &= ~0x10;
        lbl_803381B0->value1BC8 = 500.0f;
        lbl_803381B0->value1BBC = -0.3f;
        lbl_803381B0->flagsA78 |= 0x800000;
        entity->value7C4 = 360.0f;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            fn_800FE8C0(entity, 1, 0);
        } else {
            fn_800DD9A0(entity, lbl_802152F8);
        }
        if (*(f32*)((u8*)entity + 0xF4) == 110.0f) {
            fn_80129E1C(entity, 0xB, 0);
        }
        break;
    }
}
