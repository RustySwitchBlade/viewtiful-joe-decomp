#include "game.h"

/* The parts of the entity this function uses. */
typedef struct Entity775C {
    u8 pad0[0x78];
    f32 value78;
    f32 value7C;
    f32 value80;
    u32 value84;
    u8 pad88[0x95 - 0x88];
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 count9C;
    s16 value9E;
    u8 padA0[0xA4 - 0xA0];
    f32 valueA4;
    f32 valueA8;
    f32 timerAC;
    u8 padB0[0x178 - 0xB0];
    u32 flags178;
    u8 pad17C[0x19C - 0x17C];
    GameVec3 position19C;
    u8 pad1A8[0x27C - 0x1A8];
    f32 matrix27C[3][4];
    u8 pad2AC[0x795 - 0x2AC];
    s8 value795;
    u8 pad796[0x804 - 0x796];
    u32 flags804;
    u8 pad808[0x848 - 0x808];
    s32 sound848;
    s32 sound84C;
} Entity775C;

typedef struct Part775C {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} Part775C;

typedef struct Game775C {
    u8 pad0[0xAB0];
    u32 flagsAB0;
    u8 padAB4[0xC8C - 0xAB4];
    u32 stageC8C;
    u8 padC90[0x52424 - 0xC90];
    f32 height52424;
} Game775C;

typedef struct Effects775C {
    s16 value0;
    s16 value2;
    s16 value4;
} Effects775C;

extern f32 lbl_80338208;

s32 fn_8019D984(void);
u32 fn_8019D630(void);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
void fn_8012A688(s32 *handle, s32 id, Entity775C *entity, s32, s32);
void fn_8012A7CC(s32 *handle, GameVec3 *position, s32 volume, s16 pan);
s32 fn_80126AC0(u16 group, s32 id);
int fn_80129E1C(Entity775C *entity, int sound, int b);
int fn_801A5AB4(Entity775C *entity);
Part775C *fn_8019D610(u32 id, s32 index);
s32 fn_800DEB10(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *out, s32);
void fn_8018F10C(s32 type, GameVec3 *position, s32 size, u32 count, s32, f32, f32);
void fn_8018F408(s32 kind, GameVec3 *position, f32 size, s32 color, u32 flags);

#define GAME ((Game775C *)lbl_803381B0)

/* Steps value78 and valueA4 by amounts that depend on fn_8019D984. When valueA8 reaches 10, finds the first two
   neighbouring objects of the 0x84 list for which fn_800DEB10 succeeds with height52424, and starts effects 20
   below the position it writes. */
void fn_800F775C(Entity775C *entity)
{
    GameVec3 point;
    GameVec3 normal;
    GameVec3 hit;
    Effects775C effects[4] = {
        {0x8236, 0x8237, 0x8238},
        {0x82E5, 0x82E6, 0x82E7},
        {0x8255, 0x8254, 0},
        {0x8250, 0x8246, 0},
    };
    s32 level;
    s32 count;
    s16 i;
    u32 stage = GAME->stageC8C & 0xFFFF0000;

    if (stage == 0x01000000 && !(GAME->flagsAB0 & 0x800000)) {
        return;
    }
    if (stage == 0x04000000 && !(GAME->flagsAB0 & 0x800000)) {
        return;
    }
    level = fn_8019D984();
    switch (level) {
    case 0:
        entity->valueA4 += 0.05f;
        break;
    case 1:
        entity->valueA4 += 0.1f;
        break;
    case 2:
        entity->valueA4 += 0.01f;
        break;
    }
    entity->flags178 |= 0x10;
    if (entity->valueA4 > 1.0f) {
        entity->valueA4 = 0.0f;
    }
    PSMTXTrans(entity->matrix27C, 0.0f, -entity->valueA4, 1.0f);
    if (entity->flags804 & 0x40000000) {
        fn_8012A688(&entity->sound848, 0, entity, 0, 0);
        fn_8012A7CC(&entity->sound848, &entity->position19C, 0xA0, fn_80126AC0(entity->value795, 0));
        fn_8012A688(&entity->sound84C, 1, entity, 0, 0);
        fn_8012A7CC(&entity->sound84C, &entity->position19C, 0xA0, fn_80126AC0(entity->value795, 1));
        if (fn_8019D984() == 1) {
            entity->timerAC -= 1.0f;
            if (entity->timerAC <= 0.0f) {
                entity->timerAC = 30.0f;
                fn_80129E1C(entity, (u8)(fn_8019D630() % 3) + 2, 0);
            }
        } else {
            entity->timerAC = 0.0f;
        }
    }
    if (entity->state95 == 0) {
        switch (level) {
        case 0:
            entity->value78 += -0.01f;
            break;
        case 1:
            entity->value78 += 0.02f;
            break;
        case 2:
            entity->value78 += -0.02f;
            break;
        }
        if (entity->value78 >= 3.0f) {
            entity->value78 = 3.0f;
        }
        if (entity->value78 <= 1.0f) {
            entity->value78 = 1.0f;
        }
        entity->value7C = entity->value78;
        entity->value80 = entity->value78 * 0.8f;
        entity->valueA8 += lbl_80338208;
        if (entity->valueA8 >= 10.0f) {
            entity->valueA8 = 0.0f;
            count = fn_801A5AB4(entity);
            for (i = 0; i < count - 1; i++) {
                Part775C *part = fn_8019D610(entity->value84, i);
                Part775C *next = fn_8019D610(entity->value84, i + 1);
                point.x = 0.0f;
                point.y = GAME->height52424;
                point.z = 0.0f;
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
                if (fn_800DEB10(&part->positionA0, &next->positionA0, &point, &normal, &hit, 0)) {
                    f32 scale = (entity->value78 - 1.0f) * 0.5f;
                    s16 amount = scale * 10.0f + 15.0f;

                    hit.y -= 20.0f;
                    fn_8018F10C(effects[entity->value9E].value2, &hit, 0xF8, 6, amount,
                                scale * 0.5f + 1.0f, 1.0f);
                    entity->count9C++;
                    if (entity->count9C > 5) {
                        entity->count9C = 0;
                        fn_8018F408(effects[entity->value9E].value4, &hit, 0.2f, 0xF8, 1);
                    }
                    break;
                }
            }
        }
    }
}
