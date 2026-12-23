#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void memset();
void PSMTXIdentity(f32 (*m)[4]);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
void fn_800C3C08(void);

typedef struct EffectHead {
    u8 pad0[0x110];
    void (*callback)(void);
} EffectHead;

void fn_8019D4E0(u8 *effect, s32 id, u8 side)
{
    u32 *bits = (u32 *)((u8 *)lbl_803381B0 + 0x4C2E0);

    bits[id >> 5] |= 1 << (id & 31);
    memset(effect, 0, 0x388);
    PSMTXIdentity((f32 (*)[4])(effect + 0x10));
    PSMTXTrans((f32 (*)[4])(effect + 0x10), 0.0f, 0.0f, 0.0f);
    effect[0xCB] = id;
    ((EffectHead *)effect)->callback = fn_800C3C08;
    if (lbl_803381B0->flagsA70 & 8) {
        AT(u32, effect, 0xD0) |= 0x08000000;
    }
    effect[0x24F] = side;
    AT(f32, effect, 0x90) = 1.0f;
    AT(f32, effect, 0x94) = 1.0f;
    AT(f32, effect, 0x98) = 1.0f;
    AT(f32, effect, 0x23C) = 1.0f;
    AT(f32, effect, 0x240) = 1.0f;
    AT(f32, effect, 0x244) = 1.0f;
    effect[0x10B] = 0x10;
    AT(f32, effect, 0xA8) = 255.0f;
    AT(f32, effect, 0xAC) = 255.0f;
    AT(f32, effect, 0xB0) = 255.0f;
    AT(f32, effect, 0xB4) = 255.0f;
    AT(f32, effect, 0xB8) = 1.0f;
    AT(f32, effect, 0xBC) = 1.0f;
    AT(f32, effect, 0xC0) = 1.0f;
    AT(f32, effect, 0xC4) = 1.0f;
    AT(u32, effect, 0x10C) = 0x100;
    AT(f32, effect, 0x364) = -32000.0f;
    AT(f32, effect, 0x36C) = 32000.0f;
}
