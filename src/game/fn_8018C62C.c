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
int fn_800E348C(GameEntity *entity, int, int, int, int);
int fn_8004D6D4(GameEntity *entity, u32, int, int, int);

/* Four steps selected by state92: set up; move along x by speed10 down to a limit that depends on the spot index;
   move along x by speed14 down to 0 while value7EC increases, until position.y is at or below referenceY and
   state7E7 is 0; then keep moving along x. If x is between
   -6 and 6, step 2 calls fn_8018B92C once as it ends and step 3 calls it every time. */
void fn_8018C62C(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    u8 index = *((u8 *)entity + 0x105E);
    Spot *spot = &lbl_80249A44[index];
    f32 limit;

    if (index == 0xD) {
        limit = 100.0f;
    } else {
        limit = 500.0f;
    }
    switch (entity->state92) {
    case 0:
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
        entity->transform.rotation.y = 4.712389f;
        entity->flags7A8 |= 0x10;
        entity->flags8C &= ~0x2000;
        entity->referenceY = entity->transform.position.y - 1.0f;
        entity->state92++;
        break;
    case 1:
        entity->transform.position.x -= spot->speed10 * step;
        if (entity->transform.position.x <= limit) {
            entity->transform.position.x = limit;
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
                fn_800E348C(entity, 3, 0, 0x10, 4);
                break;
            case 6:
            case 0xC:
                fn_8004D6D4(entity, 4, 0, 0x10, 4);
                break;
            }
            entity->state7E7 = 1;
            entity->flags7E8 = 0x80000100;
            entity->value7EC = 8.0f;
            entity->flags8C |= 0x2000;
            entity->state92++;
        }
        break;
    case 2:
        entity->transform.position.x -= spot->speed14 * step;
        if (entity->transform.position.x <= 0.0f) {
            entity->transform.position.x = 0.0f;
        }
        if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.4f;
        } else {
            entity->value7EC += step * 1.5999999f;
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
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
            entity->state92++;
            if (entity->transform.position.x < 6.0f && entity->transform.position.x > -6.0f) {
                fn_8018B92C(entity);
            }
        }
        break;
    case 3:
        entity->transform.position.x -= spot->speed10 * step;
        if (entity->transform.position.x < 6.0f && entity->transform.position.x > -6.0f) {
            fn_8018B92C(entity);
        }
        break;
    }
}
