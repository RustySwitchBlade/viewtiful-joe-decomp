#include "game.h"

extern f32 lbl_8033810C;
s32 fn_80192B94(void);
u32 fn_8019D630(void);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);

/* State handler: state92 steps through the phases, valueA4 times phases 2 and 3. Phase 2 creates 3 or 5 objects (index9C
   counts them), one every 10 time units, at the summed positions of owner1068 and the entity plus an offset. */
void fn_8006379C(GameEntity *entity)
{
    GameEntity *owner = entity->owner1068;
    GameEntity *child;
    s32 variant;
    s32 count;

    switch (entity->state92) {
    case 0:
        fn_800FE8D8(owner, 1, 0, 0, 0);
        fn_800FE8D8(entity->link106C, 1, 0, 0, 0);
        fn_800FE8D8(entity->link1078, 1, 2, 0, 0);
        fn_800FE8D8(entity->link1074, 1, 1, 0, 0);
        entity->flagsA14 &= ~0x10000000;
        fn_80129E1C(entity, 10, 0);
        entity->state92++;
        break;
    case 1:
        if (entity->flagsA14 & 0x10000000) {
            entity->index9C = 0;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (entity->state94 == 0x17) {
            variant = fn_80192B94();
            count = 5;
        } else {
            variant = 15;
            count = 3;
        }
        entity->valueA4 -= lbl_8033810C;
        if (entity->valueA4 <= 0.0f) {
            GameVec3 position;
            GameMatrix rotation;

            position.x = 0.0f;
            position.y = 0.0f;
            position.z = -50.0f;
            PSMTXRotRad(rotation, 'y', owner->transform.rotation.y + entity->transform.rotation.y);
            PSMTXMultVec(rotation, &position, &position);
            position.x += owner->transform.position.x + entity->transform.position.x;
            position.y += owner->transform.position.y + entity->transform.position.y + 60.0f;
            position.z += owner->transform.position.z + entity->transform.position.z;
            child = fn_8009F3C4(-1, 0x6B707, variant, 0, 0xFF, fn_8019D630() & 1 ? 3.1415927f : 0.0f, position.x,
                                position.y, position.z, 0x100501, 0xFF, 0);
            if (child != NULL) {
                fn_800FE8D8(child, 1, 20, 4, 0);
                fn_80129E1C(entity, 17, 0);
                fn_80129E1C(entity, 18, 0);
            }
            entity->index9C++;
            entity->valueA4 = 10.0f;
        }
        if (entity->index9C >= count) {
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 3:
        entity->valueA4 += lbl_8033810C;
        if (entity->valueA4 >= 20.0f) {
            entity->value9E0 = 240.0f;
            entity->timer9D8 = 60.0f;
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
