#include "game.h"
#include "game_entity.h"

#define F32AT(entity, offset) (*(f32*)((u8*)(entity) + (offset)))

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80216898[];
extern u8 lbl_802163C0[];
extern u8 lbl_802163F8[];
extern u8 lbl_80216388[];
extern u8 lbl_80216468[];
extern u8 lbl_80216430[];
void fn_8019D93C(GameEntity* entity);
void fn_800A28EC(GameEntity* entity, int a);
void fn_80036B1C(GameEntity* entity);
void fn_800A402C(GameEntity* entity);
void fn_8019C5C0(GameEntity* entity);
s32 fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800A0A24(GameEntity* entity, int a);
void fn_800A3EB0(GameEntity* entity);
void fn_800DD4C4(GameEntity* entity);

/* Per-frame update for the 0x6/0xC enemy family: gravity, ground clamp, speed mode, hit shapes */
void fn_8003330C(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    u32 kind;

    entity->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (entity->transform.position.y > entity->limit2E0) {
            entity->transform.position.y = entity->limit2E0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            if (!(entity->flags7A8 & 0x20)) {
                if ((entity->value7EC -= frame * 1.8f) < -22.0f) {
                    entity->value7EC = -22.0f;
                }
                entity->transform.position.y += entity->value7EC * frame;
                kind = *(u32*)&entity->kind90 & 0xFFFF0000;
                if (kind != 0x010D0000 && kind != 0x01080000 && kind != 0x01060000 && kind != 0x010A0000) {
                    entity->flags7A8 &= ~0x40;
                }
            }
            if (!(entity->flags7A8 & 0x20) || !(lbl_803381B0->flagsA70 & 0x08000000)) {
                if (entity->transform.position.y <= entity->referenceY &&
                    (!(entity->flags7A8 & 0x40) || (entity->flags2FC & 0xFF000000) != 0x7F000000)) {
                    entity->value260 = entity->referenceY;
                    entity->transform.position.y = entity->referenceY;
                    entity->flags7E8 = 0;
                    entity->value7EC = 0.0f;
                    entity->speed7F0 = 0.0f;
                    entity->state7E7 = 0;
                }
            }
        }
        if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
            if (entity->flagsA14 & 0x8000) {
                entity->value9EC = 1.75f;
                lbl_803381B0->flagsA98 |= 0x40;
                entity->flagsD8 |= 4;
            } else {
                entity->value9EC = 1.0f;
                lbl_803381B0->flagsA98 &= ~0x40;
                entity->flagsD8 &= ~4;
            }
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80216898[entity->kind90](entity);
            fn_8019D93C(entity);
        } else {
            entity->state830 = 0;
        }
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = 0.0f;
        }
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if (entity->state94 == 6) {
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->value9D2 == 0) {
            if (entity->transform.rotation.y > 1.5707964f) {
                entity->flagsD8 |= 0x100;
            } else {
                entity->flagsD8 &= ~0x100;
            }
        }
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_80036B1C(entity);
        fn_800A402C(entity);
        fn_8019C5C0(entity);
        return;
    }
    if (entity->state95 != 0xF) {
        Game* game = lbl_803381B0;

        F32AT(entity, 0xA18) = 0.0f;
        F32AT(entity, 0xA1C) = 469.99997f;
        F32AT(entity, 0xA20) = 130.0f;
        F32AT(entity, 0xA5C) = 0.0f;
        F32AT(entity, 0xA60) = 469.99997f;
        F32AT(entity, 0xA64) = 0.0f;
        F32AT(entity, 0xAA0) = 0.0f;
        F32AT(entity, 0xAA4) = 110.0f;
        F32AT(entity, 0xAA8) = 130.0f;
        F32AT(entity, 0xAE4) = 0.0f;
        F32AT(entity, 0xAE8) = 0.0f;
        F32AT(entity, 0xAEC) = -130.0f;
        if ((game->flagsA70 & 0x08000000) && !(entity->flagsA14 & 0x10000)) {
            entity->object774->flagsD0 |= 0x1000;
        } else {
            entity->object774->flagsD0 &= ~0x1000;
        }
        if (F32AT(entity, 0x103C) <= 0.0f && !(entity->flags7A8 & 0x10)) {
            fn_800DD9A0(entity, lbl_802163C0);
            fn_800DD9A0(entity, lbl_802163F8);
            fn_800DD9A0(entity, lbl_80216388);
            fn_800DD9A0(entity, lbl_80216468);
            fn_800DD9A0(entity, lbl_80216430);
            fn_800DD9A0(entity, lbl_80216468);
            fn_800DD9A0(entity, lbl_80216430);
        }
        if (entity->state95 != 0xF) {
            fn_800A0A24(entity, 2);
        }
    }
    fn_800A3EB0(entity);
    fn_800DD4C4(entity);
}

typedef struct HitInfo {
    u8 pad0[0x102];
    s16 count102;
} HitInfo;

void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800A270C(GameEntity* entity, int amount);
void fn_8003B2D8(GameEntity* entity);
void fn_8003629C(GameEntity* entity, void (*callback)(GameEntity*), int a, int b);
void fn_800A3F44(GameEntity* entity, int a);

/* Damage handling for the 0x6/0xC enemy family: guard timer, hit counter, difficulty-scaled damage */
void fn_800337A0(GameEntity* entity) {
    f32 damage = 100.0f;
    HitInfo* hit = (HitInfo*)((u8*)entity + 0x5E8);
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    f32 dz;

    entity->value9E8 += frame;
    if (entity->state95 == 0xF || (entity->flags7A8 & 0x80000000) || entity->kind90 == 3) {
        return;
    }
    if (entity->valueFAC <= 0) {
        fn_800FE8C0(entity, 3, 0);
        return;
    }
    if (entity->state94 == 0xC && (entity->flags178 & 0x100)) {
        fn_800A270C(entity, 100);
        return;
    }
    if (entity->valueFAC > 0 && (entity->timer9D8 -= frame) < 0.0f) {
        if (entity->state1041 == 0) {
            entity->flagsA14 &= ~0x4000;
            fn_8003629C(entity, fn_8003B2D8, 1000, 0);
            entity->flagsA14 |= 0x10000000;
        } else {
            entity->flagsA14 &= ~0x10000000;
        }
    }
    if (entity->state94 == 0xC && entity->timer9D8 > 0.0f && (*(u32*)&entity->kind90 & 0xFFFF0000) != 0x010C0000 &&
        hit->count102 == 0) {
        if ((lbl_803381B0->flagsAA4 & 0x01000000) && entity->kind90 != 2) {
            dz = entity->transform.position.z - player->transform.position.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            if (dz < 400.0) {
                fn_800FE8C0(entity, 2, 8);
            }
        }
        return;
    }
    if (entity->flags7A8 & 0x10) {
        entity->state830 = 0;
        return;
    }
    if (hit->count102 == 0) {
        return;
    }
    entity->value9D2 = 0;
    entity->flags8C |= 0x8000;
    fn_800A3F44(entity, 5);
    if (entity->value9E8 < 30.0f) {
        entity->count9BC++;
    } else {
        entity->count9BC = 0;
    }
    entity->value9E8 = 0.0f;
    if (entity->state1041 == 1) {
        if (!(entity->flagsA14 & 0x80000000)) {
            if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
                fn_800FE8C0(entity, 1, 9);
            } else {
                fn_800FE8C0(entity, 1, 0xC);
            }
        } else if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_800FE8C0(entity, 1, 0xC);
        }
        if (entity->state95 != 0) {
            fn_800A270C(entity, 1);
        }
    } else if (entity->state94 == 6) {
        switch (entity->state95) {
        case 0:
            damage = 100.0f;
            break;
        case 1:
        case 2:
            damage = 20.0f;
            break;
        case 3:
            damage = 20.0f;
            break;
        }
        damage = 50.0f;
        if (lbl_803381B0->flagsAA4 & 0x41000000) {
            switch (entity->state95) {
            case 0:
                damage = 100.0f;
                break;
            case 1:
                damage = 100.0f;
                break;
            case 2:
                damage = 80.0f;
                break;
            case 3:
                damage = 40.0f;
                if (lbl_803381B0->flagsAA4 & 0x01000000) {
                    damage = 10.0f;
                }
                break;
            }
        }
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            switch (entity->state95) {
            case 0:
                damage = 100.0f;
                break;
            case 2:
                damage = 40.0f;
                break;
            case 1:
            case 3:
                damage = 20.0f;
                break;
            }
        }
        switch (entity->state95) {
        case 0:
            fn_800A270C(entity, damage);
            break;
        case 1:
            fn_800A270C(entity, damage);
            break;
        case 2:
            fn_800A270C(entity, damage);
            break;
        case 3:
            fn_800A270C(entity, damage);
            break;
        }
    } else {
        damage = 100.0f;
        if (lbl_803381B0->flagsAA4 & 0x41000000) {
            damage = 80.0f;
        }
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            damage = 60.0f;
        }
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            fn_800FE8C0(entity, 2, 3);
        }
        fn_800A270C(entity, damage);
    }
    if (entity->state95 == 0xF) {
        fn_800A270C(entity, 100);
    }
    if (entity->timer9D8 > 0.0f && (*(u32*)&entity->targetFA8 & 0xFFFF0000) == 0x01060000) {
        fn_800FE8C0(entity, 2, 3);
        entity->timer9D8 = 240.0f;
    }
    entity->state830 = 0;
}
