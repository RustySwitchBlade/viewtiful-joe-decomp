#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80018CF0(s32, s32, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800C23A0(void *arg0) {
    s32 temp_r9;

    temp_r9 = ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFEFF8FF) | 0x50;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = temp_r9;
    fn_800E348C(arg0, 0x42, 0, 1, 4);
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x78)) * 1.5f);
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x7C)) * 1.5f);
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x80)) * 1.5f);
    (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0xFC3F37FF);
    fn_80018CF0(arg0, 0, 0);
    fn_800FE8C0(arg0, 1, 0);
}

void fn_800E36CC(void *);
void fn_800FE808(void *, f32, f32);

void fn_800C2454(u8 *effect)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    fn_800E36CC(effect);
    fn_800FE808(effect, step * 3.0f, AT(f32, effect, 0x70));
    if (!(AT(u32, lbl_803381B0, 0xAA4) & 0x40000000) || AT(u8, lbl_803381B0, 0x52453) == 0) {
        AT(u32, effect, 0x7A8) |= 0x80000000;
    }
    if (effect[0x277] <= 0x18) {
        AT(u32, effect, 0x7A8) |= 0x80000000;
    } else {
        effect[0x277] = effect[0x277] - step * 12.0f;
    }
}
