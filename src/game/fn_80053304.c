#include "game.h"
#include "game_entity.h"

f32 cosf(f32);
void fn_800A270C(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_80053304(GameEntity *e) {
    u8 *work = (u8 *)e + 0x5E8;
    f32 dt = lbl_803381B0->value52484;
    u8 *object;
    u8 state;
    f32 angle;
    f32 lower;
    f32 wrapped;

    if (*(s16 *)(work + 0x102) == 0) {
        if ((e->flags7A8 & 0x2000) && *(f32 *)((u8 *)e + 0xB0) <= 60.0f) {
            e->flags8C |= 0x10;
            if (*((u8 *)e + 0x275) > 60) {
                *((u8 *)e + 0x275) -= 6;
                if (*((u8 *)e + 0x275) < 60)
                    *((u8 *)e + 0x275) = 60;
            }
            if (*((u8 *)e + 0x276) > 60) {
                *((u8 *)e + 0x276) -= 6;
                if (*((u8 *)e + 0x276) < 60)
                    *((u8 *)e + 0x276) = 60;
            }
            angle = dt * 0.6f + *(f32 *)((u8 *)e + 0xAC);
            *(f32 *)((u8 *)e + 0xAC) = angle;
            if (angle >= 3.1415927f) {
                do {
                    angle -= 6.2831855f;
                } while (angle >= 3.1415927f);
                *(f32 *)((u8 *)e + 0xAC) = angle;
            }
            lower = *(f32 *)((u8 *)e + 0xAC);
            if (lower <= -3.1415927f) {
                do {
                    wrapped = lower + 6.2831855f;
                    lower = wrapped;
                } while (wrapped <= -3.1415927f);
                *(f32 *)((u8 *)e + 0xAC) = wrapped;
            }
            e->value78 = cosf(*(f32 *)((u8 *)e + 0xAC)) * 0.65f * dt + 1.35f;
            e->value7C = cosf(*(f32 *)((u8 *)e + 0xAC)) * 0.7f * dt + 1.35f;
            e->scale80 = cosf(*(f32 *)((u8 *)e + 0xAC)) * 0.65f * dt + 1.35f;
        }
    } else {
        state = e->state95;
        object = *(u8 **)(work + 0xC0);
        if (state == 1) {
            if (*(u32 *)(object + 0x38) & 0x200)
                fn_800A270C(e, 5);
            else
                fn_800A270C(e, 10);
            *(u16 *)((u8 *)lbl_803381B0 + 0x5246E) += *(u16 *)((u8 *)e + 0xFAC);
        } else {
            u32 raw = state;
            __asm__("" : "+r"(raw));
            if ((u8)(raw - 3) > 4) {
            if (*(s16 *)(work + 0x100) != 0)
                fn_800FE8C0(e, 3, 0);
            else if (e->flags7A8 & 0x2000)
                fn_800FE8C0(e, 3, 2);
            else if (*(u32 *)(object + 0x38) & 0x40)
                fn_800FE8C0(e, 2, 6);
            else if (*(u32 *)(object + 0x38) & 0x10)
                fn_800FE8C0(e, 2, 5);
            else
                fn_800FE8C0(e, 2, 4);
            }
        }
    }
}
