#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800A3E34(GameEntity *entity, s32, s32, s32, s32, s32);
u8 *fn_800C503C(s32 type, s32 a, u32 b, s32 c);
void fn_800C52FC(u8 *effect, u32 a, s32 b, s32 c, s32 d, f32 e, f32 f, f32 g, f32 h);

void fn_8007B114(GameEntity *entity)
{
    u8 *glow;

    fn_800A3E34(entity, 30000, 1, 0, 0, 0);
    entity->flags8C |= 0x10100000;
    if (entity->transform.rotation.y == 3.1415927f) {
        AT(f32, entity, 0x1AC) = 0.0f;
        AT(f32, entity, 0x194) = 0.0f;
        entity->transform.rotation.y = 0.0f;
        AT(u32, entity, 0xA14) |= 0x20000000;
    }
    glow = fn_800C503C(0x11C, 0, entity->value84, 0);
    AT(u8 *, entity, 0xFE0) = glow;
    if (glow != NULL) {
        AT(f32, glow, 0x40) = -110.0f;
        AT(f32, glow, 0x44) = 0.0f;
        AT(f32, glow, 0x48) = 0.0f;
        fn_800C52FC(glow, 0, 0x80, 0x10, 0, 1.0f, 3.0f, 0.0f, 0.0f);
    }
    glow = fn_800C503C(0x11F, 0, entity->value84, 0);
    AT(u8 *, entity, 0xFE4) = glow;
    if (glow != NULL) {
        AT(f32, glow, 0x40) = -110.0f;
        AT(f32, glow, 0x44) = 0.0f;
        AT(f32, glow, 0x48) = 0.0f;
        fn_800C52FC(glow, 0, 0x80, 0x10, 0, 1.0f, 3.0f, 0.0f, 0.0f);
    }
    entity->kind90++;
}
