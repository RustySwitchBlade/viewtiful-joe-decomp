#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 data[0x38];
} Entry38;

extern f32 lbl_80338110;
extern Entry38 lbl_80218828[];

double fabs(double);
f64 fn_801B5398(f64);
f32 fn_800E94BC(f32 current, f32 target, f32 maxStep);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
void fn_800EA56C(GameEntity *entity, u8 value274, u8 value275, u8 value276, u8 value277);
void fn_800DDA94(GameEntity *entity, Entry38 *table, s32 count);
void fn_80068D0C(GameEntity *entity);

/*
 * Moves offset268.z toward speed, or toward -speed when rotation.y is more than a quarter turn from 0, by at most
 * step * lbl_80338110. A result within 1.1920929e-07 of 0 becomes 1.1920929e-07.
 */
void fn_80068610(GameEntity *entity, f32 speed, f32 step)
{
    if (entity->transform.rotation.y <= GAME_PI / 2 && entity->transform.rotation.y >= -GAME_PI / 2) {
        entity->offset268.z += fn_800E94BC(entity->offset268.z, speed, step * lbl_80338110);
    } else {
        entity->offset268.z += fn_800E94BC(entity->offset268.z, -speed, step * lbl_80338110);
    }
    if (fabs(entity->offset268.z) <= 1.1920928955078125e-07) {
        entity->offset268.z = 1.1920929e-07f;
    }
}

/*
 * Sets bit 15 of flags8C while the entity is less than 100 above referenceY, then moves position.y: by value7EC, which
 * flagsA14 bit 25 makes follow value9E4 (steered toward value9E8 above referenceY); by the change of referenceY since
 * value9DC when that is under 80; and, above referenceY, by the sine of timer9D8 degrees.
 */
void fn_800686BC(GameEntity *entity)
{
    f32 scale = 1.0f;
    f32 change;
    f32 height;
    s32 zone;

    if (entity->transform.position.y < entity->referenceY + 100.0f) {
        entity->flags8C |= 0x8000;
    } else {
        entity->flags8C &= ~0x8000;
    }
    if (entity->state94 == 0x97) {
        if (entity->flagsA14 & 0x40000000) {
            entity->flagsA14 &= ~0x02000000;
        } else {
            entity->flagsA14 |= 0x02000000;
        }
    }
    if (!(entity->flags7A8 & 0x20)) {
        if (entity->flagsA14 & 0x02000000) {
            zone = 0;
            height = entity->value9E8 + entity->referenceY;
            if (entity->transform.position.y < height - 50.0f) {
                zone = 1;
            }
            if (entity->transform.position.y > height + 50.0f) {
                zone = 2;
            }
            switch (zone) {
            case 0:
                if (entity->value9E4 > 1.8f) {
                    entity->value9E4 -= lbl_80338110 * 0.1f;
                    if (entity->value9E4 < 1.8f) {
                        entity->value9E4 = 1.8f;
                    }
                }
                if (entity->value9E4 < 1.8f) {
                    entity->value9E4 += lbl_80338110 * 0.1f;
                    if (entity->value9E4 > 1.8f) {
                        entity->value9E4 = 1.8f;
                    }
                }
                break;
            case 1:
                entity->value9E4 += lbl_80338110 * 0.1f;
                if (entity->value9E4 > 4.8f) {
                    entity->value9E4 = 4.8f;
                }
                break;
            case 2:
                entity->value9E4 -= lbl_80338110 * 0.1f;
                if (entity->value9E4 < -1.2f) {
                    entity->value9E4 = -1.2f;
                }
                break;
            }
            entity->value7EC = entity->value9E4;
            if (zone == 1 && entity->value7EC >= 0.0f) {
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    scale = 1.0f;
                } else {
                    scale = 4.0f;
                }
            }
        }
        entity->value7EC -= lbl_80338110 * 1.8f;
        if (entity->value7EC > 7.0f) {
            entity->value7EC = 7.0f;
        }
        if (entity->value7EC < -7.0f) {
            entity->value7EC = -7.0f;
        }
        entity->transform.position.y += entity->value7EC * lbl_80338110 * scale;
    }
    change = entity->referenceY - entity->value9DC;
    if (fabs(change) < 80.0) {
        entity->transform.position.y += change;
    }
    if (!(entity->flagsA14 & 0x10000000)) {
        if (entity->transform.position.y > entity->referenceY) {
            f64 y;

            entity->timer9D8 += lbl_80338110 * 2.0f;
            if (entity->timer9D8 >= 360.0f) {
                entity->timer9D8 -= 360.0f;
            }
            y = entity->transform.position.y;
            entity->transform.position.y = y + fn_801B5398(entity->timer9D8 * GAME_PI / 180.0f) * lbl_80338110;
        } else {
            entity->timer9D8 = 0.0f;
        }
    }
}

/*
 * Moves value9EC toward a target chosen from lbl_803381B0's flags and flagsA14, then turns partA about y and partB about
 * x by value9EC degrees times lbl_80338110. Above 15 it sets bit 2 in flags8C of partC and partD and passes both a byte
 * that grows with value9EC; it also keeps two bits of flagsA14 in step with value9EC.
 */
void fn_800689F4(GameEntity *entity, GameEntity *partA, GameEntity *partC, GameEntity *partB, GameEntity *partD)
{
    f32 target;
    f32 step;
    f32 over;
    u8 value277;

    if (entity->state94 == 0x97) {
        return;
    }
    target = 15.0f;
    step = lbl_80338110 * 1.5f;
    if (entity->kind90 != 6 && (lbl_803381B0->flagsAA4 & 0x40000000)) {
        target = 4.0f;
        step = lbl_80338110 * 8.0f;
    }
    if (entity->flagsA14 & 0x04000000) {
        target = 24.0f;
        step = lbl_80338110 * 8.0f;
    }
    if (entity->flagsA14 & 0x40000000) {
        target = 0.0f;
        step = lbl_80338110 * 0.2f;
    }
    if (target == 24.0f && entity->valueA08 != 24.0f) {
        fn_80129E1C(entity, 0xC, 0);
    }
    if (target != 24.0f && entity->valueA08 == 24.0f) {
        fn_80129E1C(entity, 0xD, 0);
    }
    if (target == 0.0f && entity->valueA08 != 0.0f) {
        fn_80129E1C(entity, 5, 0);
    }
    entity->valueA08 = target;
    entity->value9EC += fn_800E94BC(entity->value9EC, target, step);
    partA->transform.rotation.y -= entity->value9EC * lbl_80338110 * GAME_PI / 180.0f;
    partB->transform.rotation.x -= entity->value9EC * lbl_80338110 * GAME_PI / 180.0f;
    if (entity->value9EC > 15.0f) {
        partC->flags8C |= 4;
        partD->flags8C |= 4;
        over = entity->value9EC - 15.0f;
        if (over < 0.0f) {
            over = 0.0f;
        }
        value277 = over / 9.0f * 254.0f;
        fn_800EA56C(partC, 0xFF, 0xFF, 0xFF, value277);
        fn_800EA56C(partD, 0xFF, 0xFF, 0xFF, value277);
    } else {
        partC->flags8C &= ~4;
        partD->flags8C &= ~4;
    }
    if (entity->value9EC >= 14.0f) {
        entity->flagsA14 |= 0x02000000;
    } else {
        entity->flagsA14 &= ~0x02000000;
    }
    if (entity->flagsA14 & 0x04000000) {
        if (entity->value9EC >= 23.0f) {
            entity->flagsA14 |= 0x01000000;
        } else {
            entity->flagsA14 &= ~0x01000000;
        }
    }
    if (entity->flagsA14 & 0x01000000) {
        fn_800DDA94(partA, lbl_80218828, 2);
    }
    fn_80068D0C(entity);
    entity->value9F0 = entity->value9EC;
}
