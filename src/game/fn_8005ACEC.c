#include "game.h"
#include "game_entity.h"

s32 fn_8005B5F8(s32, s32);
s32 fn_8005D564(GameEntity *, int, int);
int fn_800E348C(GameEntity *, int, int, int, int);
s32 fn_800E36CC(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
s32 fn_800FE808(GameEntity *, f32, f32);
s32 fn_800FE8D8(GameEntity *, int, int, int, int);

void fn_8005ACEC(void *arg0, s32 arg1, f32 farg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f13;
    s32 temp_r30;
    u8 temp_r0;

    temp_f31 = lbl_803381B0->value52484;
    temp_r30 = ((*(u16 *)((u8 *)arg0 + 0x98)) * 4) & 0xC;
    var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E9358(arg0 + 0x60, &player->transform.position, (*(f32 *)((u8 *)arg0 + 0x70)), temp_f31 * 0.10471976f);
    (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg0 + 0x70));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
    }
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x93));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 2, temp_r30, 5, 6);
        fn_8005D564(arg0, 0, 0);
        (*(u8 *)((u8 *)arg0 + 0x93)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x93)) + 1);

    case 1:
        fn_800E36CC(arg0);
        if (fn_8005B5F8(arg0, 0) == 0) {
            if ((farg0 <= 330.0f) || ((s32) (*(u8 *)((u8 *)arg0 + 0x1042)) != 0)) {
                if (arg1 != 0) {
                    fn_800FE8D8(arg0, 1, 1, 3, 0);
                } else {
                    fn_800FE8D8(arg0, 1, 1, 1, 0);
                }
            }
            fn_800FE808(arg0, temp_f31 * 8.0f, (*(f32 *)((u8 *)arg0 + 0x70)));
        }
        return;
    }
}

void fn_8005AEBC(GameEntity *entity, f32 delay) {
    register f32 dt __asm__("fr31") = lbl_803381B0->value52484;
    register f32 arg __asm__("fr30") = delay;
    register u16 index __asm__("r0") = *(u16 *)((u8 *)entity + 0x98);
    register s32 direction __asm__("r5") = (index & 3) << 2;

    switch (*(u8 *)((u8 *)entity + 0x93)) {
    case 0:
        fn_800E348C(entity, 6, direction, 5, 6);
        fn_8005D564(entity, 0, 0);
        entity->valueA4 = 15.0f;
        (*(u8 *)((u8 *)entity + 0x93))++;
    case 1:
        fn_800E36CC(entity);
        { f32 speed = 4.0f; speed = dt * speed; fn_800FE808(entity, -speed, entity->transform.rotation.y); }
        entity->valueA4 -= dt;
        if (entity->valueA4 < 0.0f || arg > 450.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        }
        break;
    }
}

s32 fn_800FE8C0(GameEntity *, int, int);
s32 fn_8019D630(void);
s32 fn_80129E1C(GameEntity *, int, int);
void fn_8005AFC8(GameEntity *entity) {
    register f32 dt __asm__("fr31") = lbl_803381B0->value52484;
    GameEntity *target = &lbl_802C6280;
    register f32 timer __asm__("fr2");
    register f32 next __asm__("fr0");

    switch (*(u8 *)((u8 *)entity + 0x93)) {
    case 0:
        fn_800E348C(entity, 3, 0, 20, 4);
        if (target->transform.position.z > entity->transform.position.z) {
            (*(f32 *)((u8 *)entity + 0x2EC)) = 0.0f;
        } else {
            (*(f32 *)((u8 *)entity + 0x2EC)) = 3.1415927f;
        }
        entity->state7E7 = 1;
        entity->value7EC = 11.0f;
        if ((*(u32 *)((u8 *)target + 0x90) & 0xFFFF0000) == 0x010A0000) {
            entity->speed7F0 = 8.5f;
        } else {
            entity->speed7F0 = -4.5f;
        }
        entity->flags7E8 = 0x80000101;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000101;
        } else {
            entity->flags7E8 = 0x81000101;
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0x3F, 0);
        } else {
            fn_80129E1C(entity, 0x40, 0);
        }
        fn_8005D564(entity, 0, 0);
        *(u16 *)((u8 *)entity + 0xA2) = 0;
        (*(u8 *)((u8 *)entity + 0x93))++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position,
            (GameVec3 *)((u8 *)target + 0x60), entity->transform.rotation.y, dt * 0.20943952f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, entity->speed7F0 * dt, (*(f32 *)((u8 *)entity + 0x2EC)));
        if (*(u32 *)((u8 *)lbl_803381B0 + 0xAA4) & 0x40000000) {
            entity->flags7A8 |= 0x10;
        } else {
            entity->flags7A8 &= ~0x10;
        }
        if (entity->flags174 & 0x20) {
            entity->flags7A8 &= ~0x10;
            fn_800FE8C0(entity, 1, 4);
        }
        timer = entity->value7EC;
        if (entity->transform.position.y <= *(f32 *)((u8 *)entity + 0x2D4) && entity->state7E7 == 0 && timer <= 0.0f) {
            entity->flags7A8 &= ~0x10;
            fn_800FE8D8(entity, 1, 1, 3, 0);
            return;
        }
        if (timer > 0.0f) {
            next = timer + dt * 1.4699999f;
            entity->value7EC = next;
        } else {
            next = timer + dt * 0.7f;
            entity->value7EC = next;
            entity->flags7A8 &= ~0x10;
        }
        break;
    }
}
