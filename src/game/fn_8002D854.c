#include "game.h"
#include "game_entity.h"

GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
GameEntity* fn_8009F4E8(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
u32 fn_8019D630(void);

/* Spawns the linked type-0xA5 helper for the given mode */
GameEntity* fn_8002D854(GameEntity* entity, int mode) {
    GameEntity* child = NULL;
    GameVec3 position;
    f32 angle;
    int kind;

    memset(&position, 0, sizeof(position));
    angle = 0.0f;
    if (mode == 0) {
        position.x = angle;
        position.y = 1000.0f;
        position.z = lbl_802C6280.transform.position.z + lbl_803381B0->period * 0.5f;
        if (entity->transform.rotation.y > 1.5707964f) {
            angle = 3.1415927f;
        }
        if (entity->mode9B4 != 0) {
            mode = 1;
        }
        child = fn_8009F3C4(-1, 0x62707, 0xA5, mode, 0xFF, 0x202, angle, position.x, position.y, position.z,
                            entity->value831, entity->group794);
    } else if (mode == 6) {
        kind = (fn_8019D630() & 1) | 6;
        position.y = 800.0f;
        child = fn_8009F4E8(-1, 0x62707, 0xA5, kind, 0xFF, 0x202, angle, position.x,
                            position.y, position.z, entity->value831, entity->group794);
    } else if (mode == 1) {
        child = fn_8009F4E8(-1, 0x62707, 0xA5, (fn_8019D630() & 1) | 2, 0xFF, 0x202, angle, position.x,
                            position.y, position.z, entity->value831, entity->group794);
    }
    if (child != NULL) {
        child->link106C = entity;
        entity->link106C = child;
    }
    return child;
}
