#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct HitTable {
    u8 data[0x70];
} HitTable;

extern HitTable lbl_8021E854[];
void fn_800DD9A0(GameEntity *entity, HitTable *table);
void fn_800FE8C0(GameEntity *entity, s32, s32);
GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z, f32 w, s32 f, u8 group);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
u8 *fn_800C503C(s32 type, s32 a, u32 b, s32 c);

void fn_800B7908(GameEntity *entity)
{
    GameEntity *child;
    u8 *glow;

    AT(f32, entity, 0x2E8) = 100.0f;
    entity->flags8C &= ~0x700;
    entity->flags8C &= ~0x8000;
    entity->flags8C |= 0x00901010;
    fn_800DD9A0(entity, lbl_8021E854);
    AT(s16, entity, 0xFAC) = 5000;
    AT(f32, entity, 0x7AC) = 0.0f;
    AT(f32, entity, 0x7B0) = 0.0f;
    if (entity->state95 == 1) {
        AT(f32, entity, 0x7B4) = 80.0f;
    } else {
        AT(f32, entity, 0x7B4) = 320.0f;
    }
    AT(u8, entity, 0x796) = 0;
    fn_800FE8C0(entity, 1, 0);
    child = fn_800F47C8(-1, 7, 0xBF, 0, 0xFF, 0.0f, 0.0f, 0.0f, -40.0f, 0x202, 0);
    if (child != NULL) {
        fn_800EA618((u8 *)child + 0x250, entity, 0);
        child->value78 += child->value78;
        child->value7C += child->value7C;
        child->scale80 += child->scale80;
    }
    glow = fn_800C503C(0x11C, 0, entity->value84, 0);
    if (glow != NULL) {
        AT(u32, glow, 0x10C) = 0x01040100;
        AT(f32, glow, 0xB4) = 120.0f;
        AT(f32, glow, 0x98) = 2.5f;
        AT(s16, glow, 0xD4) = -1;
    }
    AT(u8 *, entity, 0xFE0) = glow;
    entity->valueA4 = 120.0f;
}
