#include "game.h"
#include "game_entity.h"

typedef struct HitResult {
    u8 pad0[0x3F];
    u8 value3F;
} HitResult;

extern u8 lbl_80214C8C[];
extern u8 lbl_80214CC4[];
extern u8 lbl_80214CFC[];

u32 fn_8019D630(void);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);
void fn_800A1780(GameEntity* entity, const GameVec3* v, f32 a);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f,
                        u8 group);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_8001EB18(GameEntity* entity, int mode);
void fn_800067D0(s8 group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 const GameVec3* b, int c, int d);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
HitResult* fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80005378(int a, int b, f32 c);

/* Turns to face the player, makes a row of entities with fn_8009F3C4 (seven if state94 is 0xB3, otherwise
 * five) along y, from 10400 up, and z, centred on the player's z, then turns to angle2EC and picks the next state; state 4 sets the launch speeds instead */
void fn_8001AADC(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity* child;
    GameVec3 offset;
    f32 turn;
    f32 animationFrame;
    int choice;
    u32 count;
    u32 i;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 5, 6);
        choice = fn_8019D630() & 3;
        if (choice == 1) {
            fn_80129E1C(entity, 5, 1);
        } else if (choice == 2) {
            fn_80129E1C(entity, 0x27, 1);
        } else {
            fn_80129E1C(entity, 0x28, 1);
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E9358(&entity->transform.position, &player->transform.position, entity->transform.rotation.y,
                           step * 0.09075712f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn == 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        if (entity->state94 == 0xB3) {
            fn_800E348C(entity, 11, 15, 17, 4);
        } else {
            fn_800E348C(entity, 11, 0, 17, 4);
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 6, 1);
        } else {
            fn_80129E1C(entity, 0x37, 1);
        }
        entity->countFB4 = 0;
        entity->value796 = 0;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        offset.x = 0.0f;
        offset.y = 110.0f;
        if (entity->angle2EC > 1.5707964f) {
            offset.z = -230.0f;
        } else {
            offset.z = 230.0f;
        }
        fn_800A1780(entity, &offset, 2.3f);
        entity->toggle7D2 = 0;
        count = 5;
        if (entity->state94 == 0xB3) {
            count = 7;
        }
        for (i = 0; i < count; i++) {
            if (entity->state94 == 0xB3) {
                child = fn_8009F3C4(-1, 0x162007, 0x5E, 0, 0xFF, 1.5707964f, 0.0f, i * 200 + 10400.0f,
                                    player->transform.position.z - 450.0f + i * 150, 2, player->value831,
                                    player->group794);
            } else {
                child = fn_8009F3C4(-1, 0x162007, 0x5E, 0, 0xFF, 1.5707964f, 0.0f, i * 200 + 10400.0f,
                                    player->transform.position.z - 300.0f + i * 150, 2, player->value831,
                                    player->group794);
            }
            if (child != NULL) {
                child->transform.rotation.x = -1.5707964f;
                child->value78 = 0.3f;
                child->value7C = 0.3f;
                child->scale80 = 0.3f;
                child->referenceY = player->referenceY;
                child->speed7F0 = 3.0f;
                fn_800FE8C0(child, 1, 1);
            }
        }
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            if (entity->value796 != 0) {
                entity->state92 = 4;
            } else {
                if (entity->value7D6 <= 1) {
                    fn_8001EB18(entity, 4);
                } else {
                    fn_8001EB18(entity, 6);
                }
                if (++entity->value7D6 > 2) {
                    entity->value7D6 = 0;
                }
            }
        }
        animationFrame = entity->valueF4;
        if (animationFrame == 50.0f) {
            fn_80129E1C(entity, 15, 1);
        }
        if (animationFrame == 30.0f) {
            fn_80129E1C(entity, 14, 1);
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        break;
    case 4:
        fn_800E348C(entity, 3, 0, 0, 6);
        choice = fn_8019D630() & 3;
        if (choice == 1) {
            fn_80129E1C(entity, 5, 1);
        } else if (choice == 2) {
            fn_80129E1C(entity, 0x27, 1);
        } else {
            fn_80129E1C(entity, 0x28, 1);
        }
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7EC = 12.599999f;
        entity->speed7F0 = -2.16f;
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x02000000;
        } else {
            entity->flags7E8 |= 0x01000000;
        }
        entity->flags7A8 |= 0x40;
        entity->angle7B0 = entity->referenceY;
        fn_800E36CC(entity);
        fn_800FE8D8(entity, 1, 2, 3, 0xFF);
        break;
    }
}

/* Turns to face the player, makes up to two type-0x204 objects, then moves forward passing three tables to
 * fn_800DD9A0 until a limit or timer ends it, and picks the next state */
void fn_8001B1B4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    HitResult* hit;
    GameVec3 offset;
    f32 turn;
    int choice;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 5, 6);
        choice = fn_8019D630() & 3;
        if (choice == 1) {
            fn_80129E1C(entity, 5, 1);
        } else if (choice == 2) {
            fn_80129E1C(entity, 0x27, 1);
        } else {
            fn_80129E1C(entity, 0x28, 1);
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E9358(&entity->transform.position, &player->transform.position, entity->transform.rotation.y,
                           step * 0.13962634f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (turn == 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 9, 0, 1, 4);
        entity->index9C = 0;
        entity->toggle7D2 = 0;
        entity->count7D4 = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        if (entity->valueF4 == 20.0f || entity->valueF4 == 46.0f) {
            choice = fn_8019D630() & 3;
            if (choice == 1) {
                fn_80129E1C(entity, 0x24, 1);
            } else if (choice == 2) {
                fn_80129E1C(entity, 0x25, 1);
            } else {
                fn_80129E1C(entity, 0xB, 1);
            }
        }
        if ((entity->valueA4 += step) >= 26.0f && entity->index9C <= 1) {
            offset.x = 0.0f;
            offset.y = -10.0f;
            if (entity->transform.rotation.y < 1.5707964f) {
                offset.z = -60.0f;
            } else {
                offset.z = 60.0f;
            }
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, &offset, &offset, 0, 0);
            object = fn_800C513C(0x204, 1, &offset);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                    object->vector58.z = -5.0f;
                } else {
                    object->vector58.z = 5.0f;
                }
                object->value238 = 30.0f;
                object->position90.z = 2.0f;
            }
            entity->valueA4 = 0.0f;
            entity->index9C++;
        }
        break;
    case 4:
        if (entity->state94 == 0xB3) {
            fn_800E348C(entity, 10, 0, 5, 5);
        } else {
            fn_800E348C(entity, 10, 0, 1, 5);
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 4, 1);
        } else {
            fn_80129E1C(entity, 0x26, 1);
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->countFB4 = 0;
        entity->value796 = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 5:
        fn_800E36CC(entity);
        if (entity->valueF4 == 9.0f || entity->valueF4 == 18.0f) {
            fn_80129E1C(entity, 0xC, 1);
        }
        if (entity->state94 == 0xB3) {
            fn_800FE808(entity, step * 11.0f * 2.0f, entity->transform.rotation.y);
        } else {
            fn_800FE808(entity, step * 11.0f, entity->transform.rotation.y);
        }
        entity->valueA4 += step;
        if ((!(entity->valueAD4 <= 250.0f) || entity->valueADC != 0) && (entity->flags174 & 0x20)) {
            entity->state92++;
            goto testHits;
        } else if (entity->value796 == 0 && entity->valueA4 < 600.0f) {
        testHits:
            hit = fn_800DD9A0(entity, lbl_80214C8C);
            if (entity->state94 == 0xB3 && hit != NULL) {
                hit->value3F <<= 1;
            }
            hit = fn_800DD9A0(entity, lbl_80214CC4);
            if (entity->state94 == 0xB3 && hit != NULL) {
                hit->value3F <<= 1;
            }
            hit = fn_800DD9A0(entity, lbl_80214CFC);
            if (entity->state94 == 0xB3 && hit != NULL) {
                hit->value3F <<= 1;
            }
        } else {
            entity->timerAC = 3.0f;
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else if (entity->flag7D0 == 0) {
                fn_800FE8C0(entity, 1, 0xB);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    case 6:
        fn_800E348C(entity, 0xE, 0, 1, 2);
        fn_80129E1C(entity, 8, 1);
        fn_80129E1C(entity, 0xD, 1);
        fn_80005378(1, 20, 15.0f);
        entity->state830 = 0;
        entity->state92++;
    case 7:
        if (fn_800E36CC(entity) != 0) {
            entity->timer7DC = 90.0f;
            fn_800FE8C0(entity, 1, 9);
        }
        fn_800FE808(entity, -(step * 2.4f), entity->transform.rotation.y);
        break;
    }
}
