#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

/* A node of the list at TimedEntity::node84, as fn_8018E1F4 reads it. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The fields this function uses of the entity fn_8018DD8C passes it. */
typedef struct TimedEntity {
    u8 pad0[0x84];
    ModelNode *node84;
    u8 pad88[0x97 - 0x88];
    u8 state97;
    u8 pad98[0x178 - 0x98];
    u32 flags178;
    u8 pad17C[0x934 - 0x17C];
    GameEntity *link934;
    u8 pad938[0x980 - 0x938];
    f32 timer980;
    u8 pad984[0x98C - 0x984];
    f32 timer98C;
    f32 timer990;
    f32 timer994;
    f32 timer998;
    u8 pad99C[0xB6C - 0x99C];
    s32 valueB6C;
} TimedEntity;

u8 *fn_800C513C(s32, s32, void *);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);
void fn_8018DD1C(TimedEntity *);
void fn_8018E070(GameVec3 *, s32);
void fn_8018E12C(GameVec3 *);
void fn_8018E1F4(TimedEntity *, s32);
s32 fn_8019D630(void);
s32 fn_8019D984(void);

/* Counts the entity's timers by Game::value52478 unless bit 0x08000000 of flagsA70 is set. While bit 0x100 of
   flags178 is set, and while timer980 is above zero, it also makes a call every 6.0f / value52478 frames. */
void fn_8018DE0C(TimedEntity *entity) {
    f32 step = lbl_803381B0->value52478;
    s32 which;

    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        entity->timer998 -= step;
        if (entity->timer998 <= 0.0f) {
            entity->timer998 = 0.0f;
        }
        if (entity->flags178 & 0x100) {
            if (entity->state97 == 1) {
                if (fn_8019D984() == 1) {
                    entity->timer98C += step;
                    if (entity->timer98C >= 5.0f) {
                        entity->timer98C = 0.0f;
                        fn_8018DD1C(entity);
                    }
                } else {
                    entity->timer98C = 0.0f;
                }
            }
            entity->timer990 += step;
            if (entity->timer990 >= 224.0f) {
                entity->timer990 = 0.0f;
                entity->valueB6C = fn_80129D10(0, 0x30);
            }
            entity->timer994 += step;
            if (entity->timer994 >= 300.0f) {
                fn_8018E1F4(entity, 1);
                fn_8018DD1C(entity);
            }
            if (lbl_803381B0->frameCount % (u32)(6.0f / lbl_803381B0->value52478) == 0) {
                which = 0;
                if (entity->link934 != NULL) {
                    which = 1;
                    if (entity->link934->type222 == 0x105) {
                        which = 0;
                    }
                }
                fn_8018E070(&entity->node84->positionA0, which);
            }
        }
        if (entity->timer980 >= 0.00000011920929f) {
            entity->timer980 -= step;
            if (lbl_803381B0->frameCount % (u32)(6.0f / lbl_803381B0->value52478) == 0) {
                fn_8018E12C(&entity->node84->positionA0);
            }
        }
    }
}

void fn_8018E070(GameVec3 *position, s32 which)
{
    s32 kinds[2] = { 0x126, 0x129 };
    u8 *effect = fn_800C513C(kinds[which], 0, position);
    if (effect == 0) return;
    fn_800C52FC(effect, 0x8000, 0xF0, 5, 5, 0.9700000286102295f, 1.5f, 0.019999999552965164f, 0.0f);
    AT(f32, effect, 0x5C) = 4.0f;
    if (fn_8019D630() & 1) AT(u32, effect, 0xD0) |= 4;
}
