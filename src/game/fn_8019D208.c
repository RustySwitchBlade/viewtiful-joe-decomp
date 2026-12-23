#include "game.h"

typedef struct Entity8019D208 {
    u8 pad00[0x78];
    GameVec3 scale78;
    u8 pad84[0x88 - 0x84];
    u8 value88;
    u8 pad89[0x8C - 0x89];
    s32 value8C;
    u8 pad90[0x100 - 0x90];
    f32 value100;
    f32 value104;
    u8 pad108[0x218 - 0x108];
    f32 value218;
    u8 pad21C[0x250 - 0x21C];
    u8 link250[0x274 - 0x250];
    u8 bytes274[4];
    u8 pad278[0x2CA - 0x278];
    u16 value2CA;
} Entity8019D208;

void fn_800EA618(void *link, void *entity, s32 mode);
void fn_801A8ABC(void *entity, GameVec3 *vector324, GameVec3 *vector330);

/* Sets the start values the entity setup functions fn_8019D2C8, fn_8019D378, fn_8019D3E8, fn_8019D424 and
   fn_8019D47C share. */
void fn_8019D208(Entity8019D208 *entity)
{
    GameVec3 vector324;
    GameVec3 vector330;

    entity->value88 = 2;
    entity->value8C = 1;
    entity->scale78.x = 1.0f;
    entity->scale78.y = 1.0f;
    entity->scale78.z = 1.0f;
    entity->bytes274[0] = 0xFF;
    entity->bytes274[1] = 0xFF;
    entity->bytes274[2] = 0xFF;
    entity->bytes274[3] = 0xFF;
    entity->value2CA = 1;
    entity->value100 = 1.0f;
    entity->value104 = 1.0f;
    entity->value218 = 0.3f;
    fn_800EA618(entity->link250, 0, 0);
    vector324.x = 0.0f;
    vector324.y = 0.0f;
    vector324.z = 0.0f;
    vector330.x = 300.0f;
    vector330.y = 300.0f;
    vector330.z = 300.0f;
    fn_801A8ABC(entity, &vector324, &vector330);
}
