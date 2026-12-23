#include "game.h"
#include "game_entity.h"

/* An eight-byte entry of lbl_802148A0: fn_800FE6DC tests the animation frame against bytes 0 and 1, and
   fn_800FE664 starts animation move2. */
typedef struct GrabEntry {
    u8 frame0;
    u8 frame1;
    u8 move2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

typedef struct Flags17C {
    u32 high : 7;
    u32 bit24 : 1;
    u32 bit23 : 1;
    u32 bit22 : 1;
    u32 mid : 6;
    u32 bit15 : 1;
    u32 bit14 : 1;
    u32 low : 14;
} Flags17C;

extern const GrabEntry lbl_802148A0[];
extern u8 lbl_80214580[];
extern u8 lbl_802145B8[];
extern u8 lbl_802145F0[];
extern u8 lbl_802147E8[];

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
GameTransform* fn_8019D610(u32 id, int a);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_8005D564(GameEntity* entity, int a, int b);
void fn_80018CF0(GameEntity* entity, int modeA, int modeB);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE664(GameEntity* entity, const GrabEntry* entry);
int fn_800FE6DC(GameEntity* entity, const GrabEntry* entry, int value);
void fn_80012E44(GameEntity* entity);
void fn_800A241C(GameEntity* entity, void (*callback)(GameEntity*), int a);
void fn_800A26D0(GameEntity* entity);
void fn_800133F8(GameEntity* entity, int flag);
void fn_800DD9A0(GameEntity* entity, const void* table);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

/* Closes in on a point attached to the player, then turns and strikes */
void fn_8003FCAC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameTransform* anchor;
    GameVec3 target;
    Flags17C* flags;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x45, 0, 1, 8);
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        anchor = fn_8019D610(player->value84, 1);
        target.x = anchor->position.x + player->transform.position.x;
        target.y = anchor->position.y + player->transform.position.y;
        target.z = anchor->position.z + player->transform.position.z;
        if (fn_800E90A4(&entity->transform.position, &target) <= 96100.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0x46, 0, 1, 8);
        entity->state92++;
        flags = (Flags17C*)&entity->flags17C;
        flags->bit24 = 0;
        flags->bit23 = 1;
        flags->bit22 = 0;
        flags->bit14 = 0;
        flags->bit15 = 1;
    case 3:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 4:
        fn_800E348C(entity, 0x47, 0, 1, 4);
        if (entity->state94 == 0x14) {
            fn_8005D564(entity, 0, 0);
        } else {
            fn_80018CF0(entity, 2, 0);
            entity->flags17C = (entity->flags17C | 0x4000) & ~0x8000;
        }
        entity->count7D4 = 1;
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8D8(entity, 1, 1, 3, 0);
        }
        break;
    }
}

/* State machine on state92: state 1 turns towards the player until valueA4 runs out, state 2 starts the first
   entry of lbl_802148A0, and state 3 moves along rotation.y at a speed value7B4 that falls to 0, creating object
   0x124 each time valueA4 reaches 4.0 until then. */
void fn_8003FF48(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    f32 distance;
    u32 frame;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x4E, 0, 0, 4);
        if (entity->state94 == 0x14) {
            fn_8005D564(entity, 0, 0);
            entity->flags17C = (entity->flags17C & ~0x1000) | 0x800;
            fn_80129E1C(entity, 0x41, 0);
        } else {
            fn_80018CF0(entity, 2, 0);
            entity->flags17C = (entity->flags17C | 0x4000) & ~0x8000;
            fn_80129E1C(entity, 0x19, 0);
        }
        if (entity->state93 != 0) {
            entity->valueA4 = 20.0f;
        } else {
            entity->valueA4 = 40.0f;
        }
        fn_80129E1C(entity, 0x16, 0);
        entity->state830 = 0xFF;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.10471976f * 2.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800FE664(entity, lbl_802148A0);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->valueA4 = 100.0f;
        entity->value7B4 = 22.0f;
        entity->flag7D0 = 0;
        if (entity->state94 == 0x14) {
            fn_80129E1C(entity, 0x36, 0);
        }
        entity->value796 = 0;
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->value796 == 0) {
                fn_800A241C(entity, fn_80012E44, 0x708);
            } else if (entity->state1041 == 1) {
                fn_800A26D0(entity);
            }
            if (entity->state94 == 0x14) {
                fn_800FE8D8(entity, 1, 1, 2, 0);
            } else {
                entity->value7C4 = 0.0f;
                distance = entity->transform.position.z - player->transform.position.z;
                if (distance < 0.0f) {
                    distance = -distance;
                }
                if (distance <= entity->scale80 * 120.00001f && player->kind90 != 2) {
                    fn_800133F8(entity, 0);
                } else {
                    fn_800FE8D8(entity, 1, 1, 3, 0);
                }
            }
        }
        frame = entity->valueF4;
        if (frame == 0xB || frame == 0x11 || frame == 0x17) {
            fn_80129E1C(entity, 0x15, 0);
        }
        if (fn_800FE6DC(entity, lbl_802148A0, entity->value796) != 0) {
            fn_800DD9A0(entity, lbl_80214580);
            fn_800DD9A0(entity, lbl_802145B8);
            fn_800DD9A0(entity, lbl_802145F0);
            if (entity->state94 == 0x14) {
                fn_800DD9A0(entity, lbl_802147E8);
            }
        } else {
            entity->value796 = 0;
        }
        entity->valueA4 += step;
        if (entity->valueA4 >= 4.0f && entity->value7B4 > 0.0f) {
            object = fn_800C503C(0x124, 1, entity->value84, 0x13);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->valueC4 = 0.9f;
                object->position.y = 30.0f;
                if (entity->transform.rotation.y == 3.1415927f) {
                    object->flagsD0 |= 4;
                }
                object->position.z = -50.0f;
                object->position90.z = 2.0f;
            }
            entity->valueA4 = 0.0f;
        }
        fn_800FE808(entity, entity->value7B4 * step, entity->transform.rotation.y);
        entity->value7B4 -= step;
        if (entity->value7B4 < 0.0f) {
            entity->value7B4 = 0.0f;
        }
        break;
    }
}

/* State machine on state92: state 1 turns towards the player until valueA4 runs out, state 2 starts the second
   entry of lbl_802148A0, and state 3 moves along rotation.y at a speed value7B4 that rises to 20.0 and then drops
   back to 10.0, creating object 0x124 each time valueA4 reaches 4.0. */
void fn_80040494(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    f32 distance;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x50, 0, 0, 4);
        if (entity->state94 == 0x14) {
            fn_8005D564(entity, 0, 0);
            entity->flags17C = (entity->flags17C & ~0x1000) | 0x800;
        } else {
            fn_80018CF0(entity, 2, 0);
            entity->flags17C = (entity->flags17C | 0x4000) & ~0x8000;
        }
        if (entity->state93 != 0) {
            entity->valueA4 = 20.0f;
        } else {
            entity->valueA4 = 40.0f;
        }
        fn_80129E1C(entity, 0x1A, 0);
        entity->state830 = 0xFF;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.10471976f * 2.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800FE664(entity, &lbl_802148A0[1]);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->valueA4 = 100.0f;
        entity->value7B4 = 1.0f;
        entity->flag7D0 = 0;
        entity->value796 = 0;
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->value796 == 0) {
                fn_800A241C(entity, fn_80012E44, 0x708);
            } else if (entity->state1041 == 1) {
                fn_800A26D0(entity);
            }
            if (entity->state94 == 0x14) {
                fn_800FE8D8(entity, 1, 1, 2, 0);
            } else {
                entity->value7C4 = 0.0f;
                distance = entity->transform.position.z - player->transform.position.z;
                if (distance < 0.0f) {
                    distance = -distance;
                }
                if (distance <= entity->scale80 * 120.00001f && player->kind90 != 2) {
                    fn_800133F8(entity, 0);
                } else {
                    fn_800FE8D8(entity, 1, 1, 3, 0);
                }
            }
        }
        if (fn_800FE6DC(entity, &lbl_802148A0[1], entity->value796) != 0) {
            fn_800DD9A0(entity, lbl_80214580);
            fn_800DD9A0(entity, lbl_802145B8);
            fn_800DD9A0(entity, lbl_802145F0);
            if (entity->state94 == 0x14) {
                fn_800DD9A0(entity, lbl_802147E8);
            }
        }
        entity->valueA4 += step;
        if (entity->valueA4 >= 4.0f && entity->value7B4 > 0.0f) {
            object = fn_800C503C(0x124, 1, entity->value84, 0x13);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->valueC4 = 0.9f;
                object->position.y = 30.0f;
                if (entity->transform.rotation.y == 3.1415927f) {
                    object->flagsD0 |= 4;
                }
                object->position.z = -50.0f;
                object->position90.z = 2.0f;
            }
            entity->valueA4 = 0.0f;
        }
        fn_800FE808(entity, entity->value7B4 * step, entity->transform.rotation.y);
        entity->value7B4 += step * 2.0f;
        if (entity->value7B4 > 20.0f) {
            entity->value7B4 = 10.0f;
        }
        break;
    }
}
