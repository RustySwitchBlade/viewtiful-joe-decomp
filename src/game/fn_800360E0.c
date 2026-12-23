#include "game.h"
#include "game_entity.h"

typedef struct EntityBlockCC {
    u32 words[16];
} EntityBlockCC;

int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_80129D10(int a, int b);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);

void fn_800360E0(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    GameEntity* child;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x2C, 0, 0, 5);
        child = fn_8009F3C4(-1, 0x6B707, entity->state94, 0xF, 0xFF, 2, entity->transform.rotation.y,
                            entity->transform.position.x, entity->transform.position.y,
                            entity->transform.position.z, 0xFF, entity->group794);
        if (child == NULL) {
            break;
        }
        child->valueA4 = 60.0f;
        child->valueA8 = 30.0f;
        child->value7AC = 500.0f;
        if (entity->state91 != 5) {
            child->angle7B0 = entity->transform.position.y + 150.0f;
        }
        child->value7B4 = player->transform.position.z;
        *(EntityBlockCC*)((u8*)child + 0xCC) = *(EntityBlockCC*)((u8*)entity + 0xCC);
        child->kind90 = 9;
        child->state91 = 0;
        child->flags8C |= 0x10;
        child->alpha277 = 0xA0;
        fn_800E36CC(child);
        child->owner1060 = entity;
        entity->timerAC = 20.0f;
        entity->flagsA14 |= 0x40000;
        entity->state92++;
        break;
    case 1:
        fn_800FE8C0(entity, 1, 0);
        break;
    }
}

void fn_8003629C(GameEntity* entity, void (*callback)(GameEntity* entity, int type), u16 value,
                 u32 limit) {
    Game* game = lbl_803381B0;
    u32 blocked = game->flagsA70 & 0x08000000;
    GameWorldObject* object;

    if (blocked || limit > entity->value1054) {
        return;
    }
    if (entity->state1041 == 2 && (game->flagsAA4 & 0x08000000)) {
        return;
    }
    if (entity->state94 == 6) {
        callback(entity, 0x11F);
    }
    if (entity->state94 == 7) {
        callback(entity, 0x11F);
    }
    if (entity->state94 == 12) {
        callback(entity, 0x11E);
    }
    entity->value1050 = value;
    entity->value1054 = blocked;
    entity->state1041 = 1;
    entity->state830 = 0xFF;
    fn_80129D10(0, 0x3F);
    if (entity->state94 == 6) {
        object = fn_800C503C(0x127, 0, entity->value84, 0);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = entity->scale80 * 3.0f;
        }
    }
}
