#include "game.h"

extern u8 lbl_8021926C[];
void fn_800DD9A0(GameEntity *entity, void *table);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f,
                        u8 group);
void fn_800EA618(void *link, GameEntity *entity, int mode);

void fn_8006C8D8(GameEntity *entity)
{
    GameVec3 home = {0.0f, -300.0f, 0.0f};
    GameEntity *child = NULL;

    entity->valueFAC = 100;
    entity->flags8C = (entity->flags8C & ~0x1700) | 0x200000;
    entity->state830 = 0;
    entity->flags7A8 = 1;
    if (entity->state95 == 0xF) {
        fn_800DD9A0(entity, lbl_8021926C);
        child = fn_8009F3C4(-1, 0x6B707, 0x3E, 0, 0xFF, 0.0f, entity->transform.position.x,
                            entity->transform.position.y + 200.0f, entity->transform.position.z, 0x202,
                            entity->value831, entity->group794);
        if (child != NULL) {
            entity->transform.position = entity->position184 = entity->vector19C = home;
            entity->flags8C &= ~0x40000;
            fn_800EA618(&entity->unk250, child, 0);
        }
    }
    entity->kind90++;
}
