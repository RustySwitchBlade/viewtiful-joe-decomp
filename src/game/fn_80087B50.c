#include "game.h"

/* Entity fields that GameEntity does not have yet. */
typedef struct {
    u8 pad0[0x304];
    u32 *flags304;
    u8 pad308[0x5E4 - 0x308];
    u32 flags5E4;
} EntityExtra;

void fn_800A3E34(GameEntity *entity, s32 a, s32 b, s32 c, s32 d, s32 e);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800C52FC(GameWorldObject *object, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);
void fn_800DDA94(GameEntity *entity, void *table, s32 count);
void fn_800FE8C0(GameEntity *entity, int a, int b);
void fn_801A8D30(GameEntity *entity, f32 value);
extern u8 lbl_8021B858[];
extern u8 lbl_8021B890[];

/* Sets the entity up. With state95 2 it gets an object 0x11F in objectFE0 and a scale of 0.1, otherwise two tables, a
   copy of its position in value7AC.. and the next kind90. */
void fn_80087B50(GameEntity *entity)
{
    s32 value = 200;

    if (entity->state95 == 2) {
        value = 0;
    }
    fn_800A3E34(entity, 300, 8, 1, value, 10);
    entity->flags8C &= ~0x300;
    ((EntityExtra *)entity)->flags5E4 |= 0x80;
    if (entity->state95 == 2) {
        entity->objectFE0 = fn_800C503C(0x11F, 0, entity->value84, 0);
        if (entity->objectFE0 != NULL) {
            fn_800C52FC(entity->objectFE0, 0, 0xC0, 0x10, 0, 1.0f, 2.0f, 0.0f, 0.0f);
        }
        entity->value78 = 0.1f;
        entity->value7C = 0.1f;
        entity->scale80 = 0.1f;
        if (((EntityExtra *)entity)->flags304 != NULL) {
            *((EntityExtra *)entity)->flags304 &= ~0x04000000;
        }
        fn_800FE8C0(entity, 1, 2);
        fn_801A8D30(entity, 0.5f);
    } else {
        entity->flags8C |= 0x18000;
        fn_800DDA94(entity, lbl_8021B858, 1);
        fn_800DDA94(entity, lbl_8021B890, 1);
        ((EntityExtra *)entity)->flags5E4 |= 3;
        *(GameVec3 *)&entity->value7AC = entity->transform.position;
        fn_801A8D30(entity, 2.0f);
        entity->kind90++;
    }
}
