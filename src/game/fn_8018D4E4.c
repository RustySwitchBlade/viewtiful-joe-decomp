#include "game.h"

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f,
                        u8 group);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_8018D4E4(GameEntity *entity, GameVec3 *position)
{
    GameEntity *child;

    if (entity->flags790 & 0x10000) {
        if (!(entity->flags174 & 0x400000)) {
            child = fn_8009F3C4(0, 0x6B707, 0x90, 0, 0xFF, 0.0f, position->x, position->y, position->z, 0x8202,
                                entity->value831, entity->group794);
            if (child != NULL) {
                child->value7EC = 20.0f;
                fn_800FE8C0(child, 1, 6);
            }
        }
        lbl_803381B0->flagsA70 &= ~0x01000000;
    }
    if (entity->flags790 & 0x04000000) {
        child = fn_8009F3C4(0, 0x6B707, 0x75, 0, 0xFF, 0.0f, position->x, position->y, position->z, 0x1202,
                            entity->value831, entity->group794);
        if (child != NULL) {
            child->value7EC = 20.0f;
        }
        lbl_803381B0->flagsA70 &= ~0x01000000;
    }
}
