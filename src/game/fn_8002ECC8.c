#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_80032060(GameEntity* entity);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800318D8(GameEntity* entity);
void fn_800A23F8(GameEntity* entity, void (*callback)(GameEntity*), int a, int b, f32 c);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_8019BF80(int a);
void fn_80005378(int a, int b, f32 c);
void fn_8002DDA0(GameEntity* entity, int a, int b);
f32 fn_80032CF8(GameEntity* entity);
f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
struct HitRecord* fn_800FE970(GameEntity* target, GameEntity* entity, s32 bone, GameVec3* offset,
                              f32 radius, u32 flags, s8 power);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800324C0(GameEntity* entity, int a, int index);

extern f32 lbl_802158A8[];
extern u8 lbl_80216004[];

/* Leaps off-screen, drops back in at one of four depths, and lands with a shake */
void fn_8002ECC8(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->state7E7 = 1;
        entity->state830 = 0xFF;
        entity->flags8C &= ~0x3000;
        fn_800E348C(entity, 3, 0, 0, 8);
        entity->valueA4 = 0.0f;
        entity->transform.position.x = 300.0f;
        if (entity->timer9D4 <= 0.0f) {
            fn_800318D8(entity);
        }
        entity->timer9D4 = 800.0f;
        if (!(entity->flags17C & 0x04000000)) {
            entity->flags17C |= 0x04000000;
            entity->value9DC = 10.0f;
            entity->flags9B6 &= ~0x80;
        }
        fn_800A23F8(entity, fn_80032060, 100, 0, 3.0f);
        entity->value1050 = 100;
        entity->flags9B6 |= 3;
        entity->flags7A8 |= 0x10;
        entity->state1041 = 1;
        entity->state92 = 1;
    case 1:
        if (entity->valueA4 > 60.0f) {
            entity->transform.position.z = lbl_802158A8[fn_8019D630() & 3];
            entity->value7EC = 64.3f;
            entity->transform.position.y = 0.0f;
            entity->valueA4 = 0.0f;
            entity->state92 = 2;
            fn_80129E1C(entity, (fn_8019D630() & 1) | 0x20, 1);
            fn_80129E1C(entity, 0x2B, 1);
        }
        entity->valueA4 += frame;
        break;
    case 2:
        fn_800E36CC(entity);
        entity->transform.position.x += frame * -5.0f;
        if (entity->value7EC < 0.0f) {
            entity->state92 = 3;
            entity->value796 = 0;
        }
        if (entity->valueA4 > 60.0f) {
            entity->transform.position.x = 0.0f;
            fn_800E348C(entity, 3, 0, 0, 4);
            entity->state92 = 4;
            entity->flags8C |= 0x3000;
        }
        entity->valueA4 += frame;
        break;
    case 3:
        fn_800E36CC(entity);
        entity->transform.position.x += frame * -5.0f;
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80216004);
        }
        if (entity->valueA4 > 60.0f) {
            entity->transform.position.x = 0.0f;
            fn_800E348C(entity, 3, 0, 0, 4);
            entity->state92 = 4;
            entity->flags8C |= 0x3000;
        }
        entity->valueA4 += frame;
        break;
    case 4:
        fn_800E36CC(entity);
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80216004);
        }
        if (entity->transform.position.y == entity->referenceY) {
            fn_8019BF80(0xC);
            entity->object774->flagsD0 &= ~0x1000;
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_80129E1C(entity, 0x2C, 0);
            } else {
                fn_80129E1C(entity, 0x25, 0);
            }
            fn_80129E1C(entity, 0x25, 0);
            fn_80005378(2, 0xA, 8.0f);
            entity->flags7A8 |= 0x41;
            if (!(entity->flags9B6 & 1)) {
                entity->state830 = 0;
            }
            entity->value796 = 0;
            entity->flags7A8 &= ~0x10;
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}

extern u8 lbl_80215F24[];

/* Running attack: turns around if flagged, charges, and stops near the end of the area */
void fn_8002F080(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    f32 distance = ABS(fn_80032CF8(entity));
    u16 count;

    switch (entity->state92) {
    case 0:
        lbl_803381B0->flagsA90 |= 0x40000000;
        fn_80129E1C(entity, (fn_8019D630() & 1) | 0x18, 0);
        if (entity->mode9BA == 2) {
            fn_800E348C(entity, 8, 0, 5, 4);
        } else {
            fn_800E348C(entity, 8, 0, 1, 4);
        }
        entity->value796 = 0;
        entity->flags7A8 |= 0x20;
        entity->valueA4 = 240.0f;
        entity->angle2EC = fn_80032E28(entity);
        if (entity->flags9B6 & 0x20) {
            entity->angle2EC += 3.1415927f;
            while (entity->angle2EC >= 3.1415927f) {
                entity->angle2EC -= 6.2831855f;
            }
            while (entity->angle2EC <= -3.1415927f) {
                entity->angle2EC += 6.2831855f;
            }
            entity->flags9B6 &= ~0x20;
            fn_800A23F8(entity, fn_80032060, 100, 0, 3.0f);
        }
        fn_800E36CC(entity);
        *(u16*)&entity->index9C = 0;
        entity->state92++;
        break;
    case 1:
        if (entity->valueF4 == 6.0f) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_80129E1C(entity, 0x2D, 0);
            } else {
                fn_80129E1C(entity, 0x26, 0);
            }
        }
        if (entity->valueF4 == 9.0f) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_80129E1C(entity, 0x2C, 0);
            } else {
                fn_80129E1C(entity, 0x25, 0);
            }
        }
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80215F24);
        }
        {
            GameVec3 offset = {0.0f, 0.0f, 63.0f};
            fn_800FE970(&lbl_802C6280, entity, 2, &offset, 61.0f, 0x02000002, 10);
        }
        if (entity->mode9BA != 2) {
            fn_800FE808(entity, frame * 10.0f, entity->angle2EC);
            if ((count = *(u16*)&entity->index9C) == 0 && entity->valueD4 >= 5.0f) {
                goto attack;
            }
        } else {
            fn_800FE808(entity, frame * 20.0f, entity->angle2EC);
            if ((count = *(u16*)&entity->index9C) == 0 && entity->valueD4 >= 5.0f) {
            attack:
                *(u16*)&entity->index9C = count + 1;
                fn_800324C0(entity, 1, 0);
                goto timer;
            }
        }
        if (entity->flags174 & 0x10000) {
            *(u16*)&entity->index9C = 0;
        }
    timer:
        if ((entity->valueA4 -= frame) < 0.0f && entity->transform.position.y == entity->referenceY &&
            distance > lbl_803381B0->period * 0.5f * 0.66f) {
            fn_8002DDA0(entity, 1, 0);
            entity->flags7A8 &= ~0x20;
        }
        break;
    }
}
