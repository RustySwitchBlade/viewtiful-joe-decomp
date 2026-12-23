#include "game.h"

void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
GameWorldObject *fn_800A2080(GameEntity *entity, s32 a);
void *fn_80129D10(int a, int b);
extern GameEntity lbl_802C6280;
extern u8 lbl_8021E324[];

void fn_800AC870(GameEntity *entity)
{
    if (entity->transform.position.y <= entity->referenceY + 30.000002f) {
        fn_800FE8C0(entity, 3, 0);
    }
}

/* State handler, stepped by state92: moves the entity along its facing angle, turns it about x and
 * finishes with fn_800FE8C0(entity, 3, 0). */
void fn_800AC8B8(GameEntity *entity)
{
    f32 frame = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        entity->value7EC -= frame * 2.0f;
        if (entity->value7EC < -22.0f) {
            entity->value7EC = -22.0f;
        }
        entity->transform.position.y += entity->value7EC * frame;
    }
    if ((entity->flags2FC & 0xFF000000) != 0x7F000000) {
        if (entity->transform.position.y < entity->referenceY + 30.000002f) {
            entity->value260 = entity->referenceY + 30.000002f;
            entity->transform.position.y = entity->referenceY + 30.000002f;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
    }
    switch (entity->state92) {
    case 0:
        entity->state7E7 = 1;
        if (entity->transform.rotation.y >= 1.5707964f) {
            entity->transform.rotation.y = 3.1415927f;
        } else {
            entity->transform.rotation.y = 0.0f;
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flags7E8 |= 0x01000000;
        } else {
            entity->flags7E8 |= 0x02000000;
        }
        entity->value7EC = entity->value7AC;
        entity->speed7F0 = entity->angle7B0;
        entity->valueA4 = entity->value7B4;
        entity->value796 = 0;
        entity->state92++;
    case 1:
        entity->value78 += frame * 0.09f;
        if (entity->value78 > 1.0f) {
            entity->value78 = 1.0f;
        }
        entity->value7C += frame * 0.09f;
        if (entity->value7C > 1.0f) {
            entity->value7C = 1.0f;
        }
        entity->scale80 += frame * 0.09f;
        if (entity->scale80 > 1.0f) {
            entity->scale80 = 1.0f;
        }
        entity->valueA4 -= frame;
        if (entity->valueA4 > 0.0f) {
            entity->value7EC = frame * 2.0f;
        } else {
            entity->value7EC += frame * 1.4f;
        }
        if (entity->state95 == 1) {
            f32 distance = entity->transform.position.z - player->transform.position.z;

            if (distance < 0.0f) {
                distance = -distance;
            }
            if (distance < 450.0f) {
                entity->valueA4 = 0.0f;
                entity->state93 = 1;
            }
            if (entity->state93 != 0) {
                entity->speed7F0 -= frame * 4.0f;
                if (entity->speed7F0 < 2.8f) {
                    entity->speed7F0 = 2.8f;
                }
            }
            entity->transform.rotation.x -= frame * 0.19634955f;
            while (entity->transform.rotation.x >= 3.1415927f) {
                entity->transform.rotation.x -= 6.2831855f;
            }
            while (entity->transform.rotation.x <= -3.1415927f) {
                entity->transform.rotation.x += 6.2831855f;
            }
        } else {
            entity->transform.rotation.x -= frame * 1.5707964f;
            while (entity->transform.rotation.x >= 3.1415927f) {
                entity->transform.rotation.x -= 6.2831855f;
            }
            while (entity->transform.rotation.x <= -3.1415927f) {
                entity->transform.rotation.x += 6.2831855f;
            }
        }
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        if ((entity->flags2FC & 0xFF000000) != 0x7F000000 &&
            entity->transform.position.y <= entity->referenceY + 30.000002f) {
            entity->state93 = 0;
            entity->state92++;
        } else if (entity->flags174 & 0x20) {
            fn_800FE8C0(entity, 3, 0);
        } else if (entity->value797 == 0) {
            if (entity->value796 != 0) {
                fn_800FE8C0(entity, 3, 0);
            } else {
                fn_800DD9A0(entity, lbl_8021E324);
            }
        }
        break;
    case 2:
        entity->state7E7 = 1;
        entity->value7EC = 12.0f - entity->state93 * 2.0f;
        if (entity->value7EC < 1.0f) {
            entity->value7EC = 1.0f;
        }
        if (entity->state95 == 1) {
            entity->speed7F0 = 8.4f - entity->state93 * 2.0f;
            if (entity->speed7F0 < 1.0f) {
                entity->speed7F0 = 1.0f;
            }
        } else {
            entity->speed7F0 = 22.4f - entity->state93 * 2.0f;
            if (entity->speed7F0 < 1.0f) {
                entity->speed7F0 = 1.0f;
            }
        }
        entity->valueA4 = 3.1415927f - entity->state93 * 0.19634955f * 2.0f;
        if (entity->valueA4 < 0.0f) {
            entity->valueA4 = 0.0f;
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flags7E8 |= 0x01000000;
        } else {
            entity->flags7E8 |= 0x02000000;
        }
        entity->state92++;
    case 3:
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        if (entity->state95 == 1) {
            entity->transform.rotation.x -= frame * 0.19634955f;
            while (entity->transform.rotation.x >= 3.1415927f) {
                entity->transform.rotation.x -= 6.2831855f;
            }
            while (entity->transform.rotation.x <= -3.1415927f) {
                entity->transform.rotation.x += 6.2831855f;
            }
        } else {
            entity->transform.rotation.x -= entity->valueA4 * frame;
            while (entity->transform.rotation.x >= 3.1415927f) {
                entity->transform.rotation.x -= 6.2831855f;
            }
            while (entity->transform.rotation.x <= -3.1415927f) {
                entity->transform.rotation.x += 6.2831855f;
            }
        }
        if (entity->flags174 & 0x20) {
            fn_800FE8C0(entity, 3, 0);
        } else if (entity->transform.position.y <= entity->referenceY + 30.000002f && entity->state7E7 == 0) {
            entity->alpha277 = 0x80;
            entity->flags8C = (entity->flags8C & ~0x700) | 0x10100050;
            entity->state93++;
            if (entity->state93 <= 4) {
                entity->state92 = 2;
            } else {
                fn_800FE8C0(entity, 3, 0);
            }
        }
        break;
    }
}

void fn_800AD018(void)
{
}

void fn_800AD01C(GameEntity *entity)
{
    f32 frame = lbl_803381B0->value52484;
    u8 state = entity->state92;
    GameWorldObject *object;

    switch (state) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->flags8C &= 0xFFFF6FFB;
        object = fn_800A2080(entity, 0);
        fn_80129D10(0, 0x70);
        if (object == NULL) {
            entity->flags7A8 |= 0x80000000;
        }
        entity->objectFE4 = object;
        entity->value78 = 1.0f;
        entity->value7C = 1.0f;
        entity->scale80 = 1.0f;
        entity->valueA4 = 0.0f;
        entity->value796 = state;
        entity->state92++;
        break;
    case 1:
        if (!((entity->valueA4 += frame) < 9.0f)) {
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }
}
