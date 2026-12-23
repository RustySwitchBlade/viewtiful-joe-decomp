#include "game.h"

typedef struct SoundSlot {
    f32 volume;
    u8 pad4[0x40];
} SoundSlot;

typedef struct SoundWork {
    u8 pad0[0x1CF0];
    SoundSlot slots[1];
} SoundWork;

extern GameEntity lbl_802C6280;
extern f32 lbl_80338128;
extern u8 lbl_8021AB0C[];
u32 fn_8019D630(void);
void fn_800DDA94(GameEntity *entity, void *table, s32 count);
f32 fn_800E90EC(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32);

void fn_80081484(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 distance;

    entity->transform.rotation.z = (s32)(fn_8019D630() & 1) * 3.1415927f / 180.0f;
    if (player->id30C == *(s32 *)((u8 *)entity + 0x304) &&
        player->transform.position.y <= player->referenceY + 10.0f) {
        lbl_803381B0->flagsA90 |= 0x400000;
    }
    if (!(lbl_803381B0->flagsA90 & 0x400000)) {
        fn_800DDA94(entity, lbl_8021AB0C, 10);
    }
    if (entity->state95 == 0 || entity->state95 == 3) {
        entity->timerB0 += lbl_80338128;
        if (entity->timerB0 > 120.0f) {
            entity->timerB0 = 0.0f;
        }
        distance = sqrtf(fn_800E90EC(&player->vector19C, &entity->vector19C));
        ((SoundWork *)lbl_803381B0)->slots[*(s16 *)((u8 *)entity + 0x79A)].volume =
            (3000.0f - distance) / 3000.0f * 5.0f;
    }
}
