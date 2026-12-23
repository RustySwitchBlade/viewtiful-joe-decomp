#include "game.h"
#include "game_entity.h"

typedef struct HitTable {
    u8 data[0x70];
} HitTable;

extern void (*lbl_8021934C[])(GameEntity *);
extern HitTable lbl_8021815C[];
extern HitTable lbl_80218194[];
extern HitTable lbl_8021838C[];
extern HitTable lbl_802183C4[];
extern HitTable lbl_802192DC[];
extern HitTable lbl_80219314[];
void fn_8019C5C0(GameEntity *entity);
void fn_800DD9A0(GameEntity *entity, HitTable *table);
void fn_800DD4C4(GameEntity *entity);

void fn_8006C754(GameEntity *entity)
{
    lbl_8021934C[entity->kind90](entity);
    if (entity->flags7A8 & 1) {
        entity->transform.position.x = 0.0f;
    }
    if ((s32)entity->flags7A8 < 0) {
        fn_8019C5C0(entity);
        return;
    }
    if (entity->state95 == 0) {
        if (entity->kind90 <= 2) {
            fn_800DD9A0(entity, &lbl_8021815C[entity->state94]);
            if (entity->state94 == 31) {
                fn_800DD9A0(entity, &lbl_8021838C[entity->state94]);
            }
            if (entity->state94 == 32 || entity->state94 == 33) {
                fn_800DD9A0(entity, &lbl_8021838C[entity->state94]);
            }
        }
        fn_800DD9A0(entity, &lbl_80218194[entity->state94]);
        if (entity->state94 == 31) {
            fn_800DD9A0(entity, &lbl_802183C4[entity->state94]);
        }
        if (entity->state94 == 32 || entity->state94 == 33) {
            fn_800DD9A0(entity, &lbl_802183C4[entity->state94]);
        }
    } else {
        fn_800DD9A0(entity, lbl_802192DC);
        fn_800DD9A0(entity, lbl_80219314);
    }
    fn_800DD4C4(entity);
}
