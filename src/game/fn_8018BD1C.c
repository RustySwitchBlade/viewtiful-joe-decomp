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
void fn_8018BAA4(GameEntity *entity);
int fn_800E348C(GameEntity *entity, int, int, int, int);
int fn_8004D6D4(GameEntity *entity, u32, int, int, int);
int fn_800E36CC(void *object);

/* Three steps selected by state92: set up, move along x until position.y is at or below referenceY, then
   keep moving along x at a second speed. The direction depends on whether the spot number is odd. */
void fn_8018BD1C(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    u8 index = *((u8 *)entity + 0x105E);
    Spot *spot = &lbl_80249A44[index];

    switch (entity->state92) {
    case 0:
        if (!(index & 1)) {
            entity->transform.rotation.y = 1.5707964f;
        } else {
            entity->transform.rotation.y = -1.5707964f;
        }
        entity->flags8C &= ~0x2000;
        fn_8018BAA4(entity);
        entity->state7E7 = 1;
        entity->value7EC = spot->value18;
        entity->flags7E8 = 0x80000100;
        entity->state92++;
        break;
    case 1:
        entity->flags7A8 |= 0x10;
        if (!(index & 1)) {
            entity->transform.position.x += spot->speed14 * step;
        } else {
            entity->transform.position.x -= spot->speed14 * step;
        }
        if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.4f;
            entity->referenceY = entity->transform.position.y - 1.0f;
        } else {
            entity->value7EC += step * 1.4f;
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
                case 0xD:
                    fn_800E348C(entity, 3, 0, 0, 8);
                    /* fall through */
                case 0xB:
                    fn_800E348C(entity, 4, 0, 0, 0);
                    break;
                }
                entity->state93 = 1;
            }
            entity->flags8C |= 0x2000;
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
                case 6:
                case 0xC:
                    fn_8004D6D4(entity, 2, 0, 1, 4);
                    break;
                case 0xD:
                    fn_800E348C(entity, 1, 0, 1, 4);
                    break;
                case 0xB:
                    fn_800E348C(entity, 1, 0, 0, 0);
                    break;
                }
            }
        }
        if (*((u8 *)entity + 0x105E) != 0xB && *((u8 *)entity + 0x105E) != 0xC) {
            if (entity->transform.position.x < 6.0f && entity->transform.position.x > -6.0f) {
                fn_8018B92C(entity);
            }
        }
        break;
    case 2:
        if (!(index & 1)) {
            entity->transform.position.x += spot->speed10 * step;
        } else {
            entity->transform.position.x -= spot->speed10 * step;
        }
        if (*((u8 *)entity + 0x105E) != 0xB && *((u8 *)entity + 0x105E) != 0xC) {
            if (entity->transform.position.x < 6.0f && entity->transform.position.x > -6.0f) {
                fn_8018B92C(entity);
            }
        } else if (entity->transform.position.y == entity->referenceY) {
            fn_8018B92C(entity);
        }
        break;
    }
    if (entity->value9E != 0) {
        fn_800E36CC(entity);
    }
}
