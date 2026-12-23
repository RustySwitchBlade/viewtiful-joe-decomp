#include "game.h"
#include "game_entity.h"

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 x, f32 y, f32 z, f32 rotationY, int e, u8 f, u8 group);
int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
GameWorldObject *fn_800C503C(int id, int tag, u32 model, int mode);
int fn_800E36CC(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, int a, int b);
int fn_80129E1C(GameEntity *entity, int sound, int b);
u32 fn_8019D630(void);

/* State handler, stepped by state92: 0 sets up and falls into 1, which waits for flag 0x10000 of
   flags174 and then makes an object with fn_800C503C; 2 makes four entities of type 0x1016B017,
   numbered 0-3 or 8-11 at random, whose link1070 is this one, and calls fn_800FE8C0. */
void fn_800B099C(GameEntity *entity)
{
    GameWorldObject *object;
    GameEntity *child;
    u32 i;
    int first;

    switch (entity->state92) {
    case 0:
        entity->mode9B4 &= ~8;
        fn_800A42C4(entity, 0x8000000A, 0, 0, 3);
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            object = fn_800C503C(0x12F, 1, entity->value84, 2);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position90.z = 0.2f;
                object->value10B = 2;
                object->value238 = 40.0f;
                object->value88 = 87.890625f;
                object->value9C = 0.06f;
                object->valueD4 = -1;
            }
            fn_80129E1C(entity, 0x39, 0);
            entity->state92++;
        }
        break;
    case 2:
        first = (fn_8019D630() & 1) ? 8 : 0;
        entity->count9BC = 0;
        for (i = 0; i < 4; i++) {
            child = fn_8009F3C4(-1, 0x1016B017, 0xA2, first + i, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202,
                                entity->value831, entity->group794);
            if (child != NULL) {
                child->link1070 = entity;
            }
        }
        fn_800FE8C0(entity, 1, 1);
        break;
    }
}
