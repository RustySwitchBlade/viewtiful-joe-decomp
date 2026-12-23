#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Parent {
    u8 pad0[0x78];
    f32 scale;
    u8 pad7C[0x8C - 0x7C];
    u32 flags;
    u8 pad90[0x95 - 0x90];
    u8 linked;
    u8 pad96[0x274 - 0x96];
    s32 x274;
    u8 pad278[0x808 - 0x278];
    u8 *children[3];
} Parent;

void fn_800F3D74(Parent *entity)
{
    s16 i;
    if (entity->linked == 0) return;
    if (entity->flags & 0x10) {
        for (i = 0; i <= 2; i++) {
            if (entity->children[i] != 0) {
                u8 *child;
                AT(u32, entity->children[i], 0x8C) |= 0x10;
                AT(s32, entity->children[i], 0x274) = entity->x274;
                child = entity->children[i];
                AT(f32, child, 0x78) = AT(f32, child, 0x7C) = AT(f32, child, 0x80) = entity->scale;
            }
        }
    } else {
        for (i = 0; i <= 2; i++) AT(u32, entity->children[i], 0x8C) &= ~0x10;
    }
}
