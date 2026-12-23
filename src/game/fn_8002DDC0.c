#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80215844[];
extern u8 lbl_80215C14[];
extern u8 lbl_80215C84[];
extern u8 lbl_80215CBC[];
extern u8 lbl_80215CF4[];
extern u8 lbl_80215D2C[];
extern u8 lbl_80215D64[];
extern u8 lbl_802160E4[];
extern s32 lbl_802C738C[];
void fn_800A28EC(GameEntity* entity, int a);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800DD4C4(GameEntity* entity);

static inline f32 clampMin0(f32 v) {
    if (v < 0.0f) {
        return 0.0f;
    }
    return v;
}

/* Per-frame update for the boss: gravity, ground clamp, fade of its two objects */
void fn_8002DDC0(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    f32 fade;
    f32 t;
    GameWorldObject* other;

    player->targetFA8 = entity;
    entity->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (!(entity->flags7A8 & 0x20)) {
            if (entity->transform.position.y > entity->limit2E0) {
                entity->transform.position.y = entity->limit2E0;
                entity->value260 = entity->limit2E0;
            }
            if ((entity->value7EC -= step * 1.8f) < -22.0f) {
                entity->value7EC = -22.0f;
            }
            entity->transform.position.y += entity->value7EC * step;
            if ((entity->flags8C & 0x2000) && entity->transform.position.y <= entity->referenceY) {
                entity->value260 = entity->referenceY;
                entity->flags7E8 = 0;
                entity->value7EC = 0.0f;
                entity->speed7F0 = 0.0f;
                entity->transform.position.y = entity->referenceY;
                entity->state7E7 = 0;
            }
        }
        lbl_80215844[entity->kind90](entity);
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = 0.0f;
        }
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if ((s32)entity->flags7A8 < 0) {
        player->targetFA8 = NULL;
    }
    object = entity->objectFE0;
    if (object != NULL) {
        other = entity->objectFE4;
        if (entity->timer9D4 <= 0.0f) {
            entity->timer9D8 = clampMin0(entity->timer9D8 - step * 0.05f);
        }
        object->valueB4 = entity->timer9D8 * 255.0f;
        other->valueB4 = entity->timer9D8 * 255.0f;
        if (object->valueB4 <= 0.0f) {
            entity->objectFE0 = NULL;
            entity->objectFE4 = NULL;
        }
        if (lbl_802C738C[0] <= 0 && entity->timer9D4 > 0.0f) {
            fn_800DD9A0(entity, lbl_802160E4);
        }
    }
    if (!(entity->flags7A8 & 0x10)) {
        fn_800DD9A0(entity, lbl_80215C14);
        fn_800DD9A0(entity, lbl_80215CF4);
        fn_800DD9A0(entity, lbl_80215C84);
        fn_800DD9A0(entity, lbl_80215CBC);
        fn_800DD9A0(entity, lbl_80215CF4);
        fn_800DD9A0(entity, lbl_80215D2C);
        fn_800DD9A0(entity, lbl_80215D64);
    }
    fn_800DD4C4(entity);
}
