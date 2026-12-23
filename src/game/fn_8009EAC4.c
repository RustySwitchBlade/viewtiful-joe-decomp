#include "game_entity.h"

extern u8 lbl_8021CF64[];

void fn_800A3E34(GameEntity *entity, s32, s32, s32, s32, s32);
GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
void fn_800DDA94(GameEntity *entity, void *table, s32 count);

/* Sets up the entity: creates owner1060 and objectFE0, then applies extra settings when state95
   is 2 or 3. */
void fn_8009EAC4(GameEntity *entity) {
    GameWorldObject *object;

    fn_800A3E34(entity, 30000, 1, 0, 0, 0);
    entity->flags8C &= ~0x700;
    entity->flags8C = (entity->flags8C & ~0x3000) | 0x30000;
    entity->owner1060 = fn_800F47C8(-1, 7, 0xCE, 0, 0xFF, 0.0f, 0.0f, -90.0f, 0.0f, 0x1000202, 0);
    if (entity->owner1060 != NULL) {
        fn_800EA618(&entity->owner1060->unk250, entity, -1);
    }
    object = fn_800C503C(0x11C, 0, entity->value84, 0);
    entity->objectFE0 = object;
    if (object != NULL) {
        object->position.x = 0.0f;
        object->position.y = 135.0f;
        object->position.z = 0.0f;
        fn_800C52FC(object, 0, 0x80, 0x10, 0, 1.0f, 3.5f, 0.0f, 0.0f);
        fn_800EA618(&object->unk258, entity, -1);
    }
    object = entity->objectFE0;
    if (object != NULL) {
        object->flagsD0 |= 0x1000;
    }
    entity->flags17C = (entity->flags17C | 0x08000000) & ~0x20000000;
    if (entity->owner1060 == NULL) {
        entity->flags7A8 |= 0x80000000;
    }
    if (entity->state95 == 2) {
        entity->countA2 = 5;
        entity->flags7A8 |= 0x10;
        entity->flags17C = (entity->flags17C & ~0x08000000) | 0x20000000;
        object = entity->objectFE0;
        if (object != NULL) {
            object->flagsD0 &= ~0x1000;
        }
    }
    if (entity->state95 == 3) {
        fn_800DDA94(entity, lbl_8021CF64, 1);
        entity->flags8C |= 0x8000;
    }
    entity->kind90++;
}
