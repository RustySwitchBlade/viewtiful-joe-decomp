#include "game.h"

typedef struct Spot {
    u32 id;
    GameVec3 offset;
    f32 speed10;
    f32 speed14;
    f32 value18;
    u8 pad1C[0x28 - 0x1C];
} Spot;

extern Spot lbl_80249A44[];

void fn_8018B92C(GameEntity *entity);
s32 fn_80189E50(s32 index, void *position);
int fn_800E348C(GameEntity *entity, int, int, int, int);
int fn_8004D6D4(GameEntity *entity, u32, int, int, int);
int fn_800E36CC(void *object);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);

/* Four steps selected by state92: set up, move along z until fn_80189E50 returns nonzero, turn towards
   value7C4 while moving along x until position.y is at or below referenceY, then keep moving along x.
   The last two call fn_8018B92C while x is between -6 and 6. */
void fn_8018C108(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    Spot *spot = &lbl_80249A44[*((u8 *)entity + 0x105E)];

    switch (entity->state92) {
    case 0:
        entity->flags8C &= ~0x8000;
        switch (entity->state94) {
        case 0:
        case 8:
        case 9:
        case 10:
        case 0xF:
        case 0x4C:
        case 0x81:
        case 0xC2:
        case 0xC3:
            fn_800E348C(entity, 2, 0, 1, 0);
            break;
        case 6:
        case 0xC:
            fn_8004D6D4(entity, 2, 0, 1, 0);
            break;
        }
        if (entity->countA2 == 1) {
            entity->transform.rotation.y = 0.0f;
        }
        if (entity->countA2 == 0) {
            entity->transform.rotation.y = GAME_PI;
        }
        entity->state92++;
        break;
    case 1:
        if (fn_80189E50(entity->countA0, &entity->vector19C) == 0) {
            if (entity->countA2 == 1) {
                entity->transform.position.z += step * 3.0f;
            }
            if (entity->countA2 == 0) {
                entity->transform.position.z -= step * 3.0f;
            }
        } else {
            entity->state92++;
            *(GameVec3 *)&entity->value7C4 = entity->transform.position;
            entity->value7C4 -= 300.0f;
            entity->state7E7 = 1;
            entity->value7EC = spot->value18;
            entity->flags7E8 = 0x80000100;
            switch (entity->state94) {
            case 0:
            case 8:
            case 9:
            case 10:
            case 0xF:
            case 0x4C:
            case 0x81:
            case 0xC2:
            case 0xC3:
                fn_800E348C(entity, 3, 0, 0, 4);
                break;
            case 0xC:
                fn_8004D6D4(entity, 4, 0, 0, 4);
                break;
            }
        }
        break;
    case 2:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3 *)&entity->value7C4,
                                                    entity->transform.rotation.y, step * 0.20943952f);
        if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.4f;
        } else {
            if (entity->state93 == 0) {
                switch (entity->state94) {
                case 0:
                case 8:
                case 9:
                case 10:
                case 0xF:
                case 0x4C:
                case 0x81:
                case 0xC2:
                case 0xC3:
                    fn_800E348C(entity, 4, 0, 0, 8);
                    break;
                case 6:
                case 0xC:
                    fn_8004D6D4(entity, 5, 0, 0, 8);
                    break;
                }
                entity->state93 = 1;
            }
            entity->value7EC += step * 1.4f;
        }
        entity->transform.position.x -= spot->speed10 * step;
        if (entity->transform.position.y <= entity->referenceY) {
            entity->state92++;
            switch (entity->state94) {
            case 0:
            case 8:
            case 9:
            case 10:
            case 0xF:
            case 0x4C:
            case 0x81:
            case 0xC2:
            case 0xC3:
                fn_800E348C(entity, 2, 0, 1, 4);
                break;
            case 0xC:
                fn_8004D6D4(entity, 2, 0, 1, 4);
                break;
            }
        }
        if (entity->transform.position.x < 6.0f && entity->transform.position.x > -6.0f) {
            fn_8018B92C(entity);
        }
        break;
    case 3:
        entity->flags7A8 |= 0x10;
        entity->flags8C |= 0x8000;
        entity->transform.position.x -= spot->speed10 * step;
        if (entity->transform.position.x < 6.0f && entity->transform.position.x > -6.0f) {
            fn_8018B92C(entity);
        }
        break;
    }
    if (entity->value9E != 0) {
        fn_800E36CC(entity);
    }
}
