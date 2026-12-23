#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct HitSpec {
    s32 id;
    Vec3 offset;
    Vec3 rotation;
    Vec3 size;
    s32 x28;
    u16 x2C;
    u16 x2E;
    u8 x30;
    u8 pad31[3];
    s32 x34;
} HitSpec;

void fn_800DD9A0(void *, void *);

void fn_800B844C(u8 *entity)
{
    HitSpec spec = { -1, { 0.0f, 0.0f, -80.0f }, { 0.0f, 0.0f, 0.0f }, { 40.0f, 40.0f, 40.0f }, 0, 1, 0, 10 };
    if ((AT(u32, &lbl_802C6280, 0x90) & 0xFFFF0000) == 0x010D0000) {
        s16 i;
        for (i = 0; i <= 2; i++) {
            fn_800DD9A0(entity, &spec);
            spec.offset.z += 80.0f;
        }
    }
}
