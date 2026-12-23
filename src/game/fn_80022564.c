#include "game.h"
#include "game_entity.h"

void fn_80022D08(GameEntity* entity);
void fn_800C5430(int id);
void fn_800A26D0(GameEntity* entity);
s32 fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, GameVec3* c, int d);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800DD9A0(GameEntity* entity, const void* table);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800232C4(GameEntity* entity);
void fn_80023370(GameEntity* entity, int both);

extern u8 lbl_80214DF4[];

/* Ten steps in state92; steps 0-6 first raise position.y to referenceY and add value7EC, which falls to -22 */
void fn_80022564(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 position;
    GameWorldObject* object;

    if (entity->state92 <= 6) {
        if (entity->transform.position.y < entity->referenceY) {
            entity->value260 = entity->referenceY;
            entity->transform.position.y = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            if ((entity->value7EC -= step * 1.8f) < -22.0f) {
                entity->value7EC = -22.0f;
            }
            entity->transform.position.y += entity->value7EC * step;
        }
    }
    switch (entity->state92) {
    case 0:
        if (entity->flags7A8 & 0x200) {
            fn_80022D08(entity);
        }
        fn_800C5430(0x203);
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129E1C(entity, 0x1C, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x1D, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x1E, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x1C, 1);
            break;
        }
        entity->value7D7 = 1;
        entity->flags8C |= 0x8000;
        entity->transform.rotation.x = 0.0f;
        entity->flags7A8 |= 1;
        if (entity->value7D6 != 0) {
            goto step4;
        }
        fn_800E348C(entity, 0x10, 0, 0x11, 6);
        entity->flags7A8 |= 0x10;
        entity->transform.position.y += 80.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0xC, 0, 0x15, 0);
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY) {
            fn_80129E1C(entity, 7, 1);
            fn_80129E1C(entity, 0x10, 1);
            fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, NULL, &position, NULL, 0);
            position.y += 80.0f;
            object = fn_800C513C(0x12C, 1, &position);
            if (object != NULL) {
                object->position90.z = 1.7f;
            }
            entity->flags7A8 &= ~0x10;
            entity->value7D6 = 1;
            entity->state92++;
        }
        break;
    case 4:
    step4:
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129E1C(entity, 0x1C, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x1D, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x1E, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x1C, 1);
            break;
        }
        fn_800E348C(entity, 0xD, 0, 0x10, 2);
        fn_800C5430(0x203);
        entity->state830 = 0;
        entity->flags8C |= 0x8000;
        if (entity->state94 == 0xB2) {
            entity->target7B8.z += 5.0f;
        }
        entity->state92 = 5;
    case 5:
        fn_800E36CC(entity);
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 6, 0);
            break;
        }
        if ((entity->target7B8.z += step) >= 120.0f) {
            entity->target7B8.z = 0.0f;
            entity->state830 = 0xFF;
            entity->flags7A8 |= 0x10;
            entity->count7D4 = 0;
            entity->value7D6 = 0;
            entity->value7D7 = 0;
            fn_800FE8C0(entity, 1, 8);
        } else if (!(entity->flags7A8 & 0x10)) {
            fn_800DD9A0(entity, lbl_80214DF4);
        }
        if (entity->flags174 & 0x40) {
            if ((entity->target7B8.y -= step) <= 0.0f) {
                entity->valueFAC -= 5;
                if (entity->valueFAC <= 0) {
                    entity->valueFAC = 1;
                }
                entity->target7B8.y = 20.0f;
            }
        }
        break;
    case 6:
        fn_800E348C(entity, 0xE, 0, 0x10, 1);
        entity->state830 = 0xFF;
        entity->flags7A8 |= 0x10;
        entity->value7D6 = 0;
        entity->value7D7 = 0;
        fn_80129E1C(entity, 0x11, 1);
        entity->state92++;
    case 7:
        if (fn_800E36CC(entity) != 0) {
            entity->flags8C |= 0x8000;
            entity->state92++;
        }
        break;
    case 8:
        fn_800E348C(entity, 7, 0, 0x11, 2);
        fn_80129E1C(entity, 0, 1);
        entity->state92++;
    case 9:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        fn_800FE808(entity, step * 2.0f, 3.1415927f - entity->transform.rotation.y);
        entity->transform.position.y += step * 4.0f;
        if (fn_800E36CC(entity) != 0) {
            fn_80129E1C(entity, 0, 1);
        }
        if (entity->value7C8 + 360.0f < entity->transform.position.y) {
            entity->flags7A8 &= ~0x10;
            entity->target7B8.z = 0.0f;
            entity->flags8C &= ~0x8000;
            entity->state830 = 0;
            entity->value7D7 = 0;
            if (++entity->value7D3 > 3) {
                if (entity->flag7D5 != 0) {
                    fn_800FE8C0(entity, 1, 7);
                    entity->value7D3 = 0;
                } else {
                    fn_800FE8C0(entity, 1, 6);
                }
            } else {
                fn_800232C4(entity);
            }
        }
        fn_80023370(entity, 0);
        break;
    }
}
