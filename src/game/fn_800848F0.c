#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

GameWorldObject *fn_800A1FE0(GameEntity *entity, GameVec3 *position);
s32 fn_800A1DF8(GameEntity *entity, GameWorldObject *object, s32 a);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void fn_800EA618(void *link, GameEntity *entity, int mode);
void fn_80129D10(s32, s32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_8019BF80(s32);
void fn_800A1198(GameEntity *entity);

/* State handler. State 0 takes its placement from the entity linked at 0x250, if any, then either creates objectFE4 and
   goes on to state 1, or finishes at once with a call of fn_8019BF80 whose argument depends on the value at 0x1044.
   State 1 passes objectFE4 to fn_800A1DF8 until that returns nonzero. */
void fn_800848F0(GameEntity *entity) {
    GameEntity *owner = (GameEntity *)entity->unk250;
    GameWorldObject *object;
    s32 amount;

    switch (entity->state92) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->flags8C &= ~0x9000;
        entity->flags8C &= ~4;
        if (owner != NULL) {
            GameMatrix m;

            entity->flags8C |= 0x40000;
            entity->group794 = owner->group794;
            entity->transform.rotation.y = owner->transform.rotation.y;
            fn_800F89C4(m, owner->transform.rotation);
            PSMTXMultVec(m, &entity->transform.position, &entity->transform.position);
            PSVECAdd(&entity->transform.position, &owner->transform.position, &entity->transform.position);
            entity->flags8C |= 0x1000;
            entity->value25C = owner->transform.position.x;
            entity->value260 = owner->transform.position.y;
            entity->value264 = owner->transform.position.z;
            fn_800EA618(&entity->unk250, NULL, 0);
            entity->limit2E0 = owner->limit2E0;
            entity->referenceY = owner->referenceY;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            entity->state93 = 1;
        }
        if (entity->state93) {
            entity->objectFE4 = fn_800A1FE0(entity, NULL);
            if (entity->objectFE4 == NULL) {
                entity->flags7A8 |= 0x80000000;
            }
            fn_80129D10(0, 0xB3);
            entity->value796 = 0;
            entity->valueA4 = 0.0f;
            entity->state92++;
        } else {
            object = fn_800C513C(0x126, 1, &entity->vector19C);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.1f;
            }
            entity->flags8C &= ~0x9000;
            entity->flags7A8 |= 0x80000000;
            fn_80129E1C(entity, 1, 0);
            amount = 0;
            if (AT(f32, entity, 0x1044) < 300.0f) {
                amount = 9;
            } else if (AT(f32, entity, 0x1044) < 600.0f) {
                amount = 6;
            } else if (AT(f32, entity, 0x1044) < 900.0f) {
                amount = 3;
            }
            fn_8019BF80(amount);
            fn_800A1198(entity);
        }
        break;
    case 1:
        if (fn_800A1DF8(entity, entity->objectFE4, 1) != 0) {
            entity->objectFE4 = NULL;
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }
}
