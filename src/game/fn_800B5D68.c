#include "game.h"

typedef struct Glow {
    u8 pad0[0x9C];
    f32 scale;
    u8 padA0[0x30];
    u32 flags;
} Glow;

extern GameEntity lbl_802C6280;
Glow *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
void fn_800FA450(GameEntity *, s32);
void *fn_80129D10(s32, s32);
void fn_8019BF80(s32);
s32 fn_800A1DF8(GameEntity *, Glow *, s32);

void fn_800B5D68(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    u8 state = entity->state92;
    Glow *glow;

    switch (state) {
    case 0:
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            glow = fn_800C513C(0x141, 5, &entity->vector19C);
            *(Glow **)&entity->objectFE4 = glow;
            if (glow == NULL) {
                entity->flags7A8 |= 0x80000000;
            }
            fn_800FA450(player, 2);
            entity->value796 = state;
            *(s16 *)((u8 *)entity + 0xFB2) = -1;
            entity->valueA4 = 0.0f;
            fn_80129D10(0, 0x71);
            fn_8019BF80(10);
            entity->state92++;
        } else {
            glow = fn_800C513C(0x126, 1, &entity->vector19C);
            if (glow != NULL) {
                glow->flags |= 0x2000;
                glow->scale = 0.1f;
            }
            entity->flags8C &= ~0x9000;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            entity->flags7A8 |= 0x80000000;
        }
        break;
    case 1:
        if (fn_800A1DF8(entity, *(Glow **)&entity->objectFE4, 1)) {
            entity->objectFE4 = NULL;
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }
}
