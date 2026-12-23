#include "game.h"
#include "game_entity.h"


void fn_80036B1C(GameEntity *);
void fn_800067D0(s8, u32, const GameVec3 *, const GameVec3 *, GameVec3 *, GameVec3 *, s32, s32);
void *fn_800C513C(s32, s32, void *);
f32 fn_800E9F74(s32, f32);
void fn_80129D10(s32, s32);
void fn_8019BF80(s32);
void fn_8019C444(s32);

void fn_8004D508(GameEntity *e) {
    u8 state = e->state92;
    f32 dt = lbl_803381B0->value52484;
    f32 a[3];
    void *object;

    switch (state) {
    case 0:
        fn_8019C444(*(s32 *)((u8 *)e + 0xB28));
        fn_80036B1C(e);
        e->state92++;
        break;
    case 1:
        e->flags8C &= ~0x9004;
        e->flags7A8 |= 0x10;
        *(f32 *)((u8 *)e + 0xAC) = 0.0f;
        e->state92++;
        if (e->state95 == 0xF)
            e->state92++;
    case 2:
        *(f32 *)((u8 *)e + 0xAC) = fn_800E9F74(2, (*(f32 *)((u8 *)e + 0xAC)) - dt);
        if (*(f32 *)((u8 *)e + 0xAC) <= 0.0f) {
            a[0] = 0.0f;
            a[1] = 100.0f;
            a[2] = 0.0f;
            fn_800067D0((s8)(*(u8 *)((u8 *)e + 0x794)), (*(u32 *)((u8 *)e + 0x8C)) & 0x80000,
                        &e->transform.position, &e->transform.rotation, &a[0], &a[0], 0, 0);
            object = fn_800C513C(0x126, 1, a);
            if (object != 0) {
                (*(void **)((u8 *)e + 0x908)) = object;
                *(f32 *)((u8 *)object + 0x9C) = 0.2f;
            }
            fn_80129D10(0, 0x70);
            *(f32 *)((u8 *)e + 0xAC) = 10.0f;
            fn_8019BF80(0xC);
            __asm__ volatile("" ::: "memory");
            e->state92++;
        }
        break;
    case 3:
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x80000000;
        break;
    }
    return;

increment:
    e->state92++;
}
