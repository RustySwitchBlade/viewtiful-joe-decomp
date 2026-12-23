#include "game.h"
#include "game_entity.h"

f32 sqrtf(f32 x);
void fn_80005378(int a, int b, f32 c);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f,
                        u8 group);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800A1780(GameEntity* entity, const GameVec3* v, f32 a);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800FAD58(int target, GameEntity* entity);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_8019D630(void);
extern const GameVec3 lbl_80214954[3];

/* Returns 2 if the entity at lbl_802C6280 is within 300 units and its kind90 and state91 are 1 and 6 */
int fn_8001B8C0(GameEntity* entity) {
    GameEntity* other = &lbl_802C6280;

    if (fn_800E90A4(&entity->transform.position, &other->transform.position) < 90000.0f
        && (*(u32*)&other->kind90 & 0xFFFF0000) == 0x01060000) {
        return 2;
    }
    return 0;
}

/*
 * State 0 passes three offsets, mirrored by angle2EC, to fn_800A1780. State 1 turns to angle2EC and
 * calls fn_800FAD58 at most once if fn_8001B8C0 returns nonzero from animation frame 48 to 55. State 2
 * sets the launch speeds.
 */
void fn_8001B924(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 offset;
    f32 animationFrame;
    int choice;
    int target;

    switch (entity->state92) {
    case 0:
        if (entity->state94 == 0xB3) {
            fn_800E348C(entity, 0xC, 0x11, 0, 8);
        } else {
            fn_800E348C(entity, 0xC, 0, 0, 8);
        }
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129E1C(entity, 7, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x42, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x43, 1);
            break;
        case 3:
            fn_80129E1C(entity, 7, 1);
            break;
        }
        entity->countFB4 = 0;
        entity->value796 = 0;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->toggle7D2 = 0;
        entity->count7D4++;
        offset.x = 0.0f;
        offset.y = 40.0f;
        if (entity->angle2EC > 1.5707964f) {
            offset.z = -160.0f;
        } else {
            offset.z = 160.0f;
        }
        fn_800A1780(entity, &offset, 1.2f);
        offset.x = 0.0f;
        offset.y = 35.0f;
        if (entity->angle2EC > 1.5707964f) {
            offset.z = -260.0f;
        } else {
            offset.z = 260.0f;
        }
        fn_800A1780(entity, &offset, 1.2f);
        offset.x = 0.0f;
        offset.y = 30.0f;
        if (entity->angle2EC > 1.5707964f) {
            offset.z = -360.0f;
        } else {
            offset.z = 360.0f;
        }
        fn_800A1780(entity, &offset, 1.2f);
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            if (entity->count7D4 > 3) {
                entity->state92++;
            } else if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.06981317f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        animationFrame = entity->valueF4;
        if (animationFrame == 20.0f) {
            fn_80129E1C(entity, 0x10, 1);
        }
        if (animationFrame >= 48.0f && animationFrame <= 55.0f) {
            target = fn_8001B8C0(entity);
            if (target != 0) {
                if (entity->value796 == 0) {
                    fn_800FAD58(target, entity);
                }
                entity->value796 = 1;
            }
        }
        if (entity->value796 != 0 && entity->valueF4 >= 60.0f) {
            entity->state830 = 0;
        }
        break;
    case 2:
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

void fn_8001BE60(GameEntity* entity) {
    f32 frame;

    switch (entity->state92) {
    case 0:
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129E1C(entity, 0x15, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x34, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x35, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x36, 1);
            break;
        }
        fn_800E348C(entity, 8, 0, 0, 6);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        lbl_803381B0->flagsAAC |= 0x20000000;
        entity->toggle7D2 = 0;
        lbl_803381B0->value1BC8 = 500.0f;
        lbl_803381B0->value1BBC = -0.3f;
        lbl_803381B0->flagsA78 |= 0x800000;
        lbl_803381B0->value52470 = 1;
        entity->target7B8.z = 960.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            fn_80129E1C(entity, 0xC, 1);
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else if (entity->flag7D0 == 0) {
                fn_800FE8C0(entity, 1, 0xB);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        frame = entity->valueF4;
        if (frame == 40.0f) {
            fn_80129E1C(entity, 0x16, 1);
        }
        if (frame == 66.0f) {
            fn_80005378(1, 0xA, 16.0f);
        }
        break;
    }
}

/*
 * Moves toward the nearest of three fixed points until it is back at referenceY, then creates an
 * entity and four world objects. Two animations later it creates a row of five entities (seven when
 * state94 is 0xB3) along y and z, centred on the player's z.
 */
void fn_8001C094(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameWorldObject* object;
    GameEntity* child;
    f32 distance;
    f32 nearest;
    f32 animationFrame;
    int index;
    u32 count;
    u32 i;

    switch (entity->state92) {
    case 0:
        nearest = 20000.0f;
        for (i = 0, index = 0; i < 3; i++) {
            distance = sqrtf(fn_800E90A4(&entity->transform.position, &lbl_80214954[i]));
            if (distance <= nearest) {
                nearest = distance;
                index = i;
            }
        }
        entity->index9C = index;
        fn_800E348C(entity, 3, 0, 0, 6);
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->value7EC = 20.0f;
        if (index == 1) {
            entity->value7EC *= 1.3f;
        }
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 |= 0x2000000;
        } else {
            entity->flags7E8 |= 0x1000000;
        }
        entity->toggle7D2 = 0;
        entity->state92++;
    case 1:
        if (entity->value7EC <= frame * 5.0f) {
            fn_800E348C(entity, 4, 0, 0, 3);
            lbl_803381B0->value1BC8 = 500.0f;
            lbl_803381B0->value1BBC = -0.3f;
            lbl_803381B0->flagsA78 |= 0x800000;
            lbl_803381B0->value52470 = 1;
            entity->target7B8.z = 360.0f;
            entity->state92++;
        }
    case 2:
        fn_800E36CC(entity);
        distance = lbl_80214954[entity->index9C].z - entity->transform.position.z;
        entity->speed7F0 = (int)(distance / 50.0f);
        if (entity->transform.rotation.y >= 1.5707964f) {
            entity->speed7F0 = -entity->speed7F0;
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            entity->state92++;
        } else if (entity->value7EC > 0.0f) {
            entity->value7EC += frame * 1.4f;
        } else {
            entity->value7EC += frame * 1.1999999f;
        }
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        break;
    case 3:
        fn_800E348C(entity, 5, 0, 0, 4);
        fn_8009F3C4(-1, 0x162007, 0xBD, 0, 0xFF, 0.0f, entity->transform.position.x, entity->transform.position.y,
                    entity->transform.position.z, 2, entity->value831, entity->group794);
        object = fn_800C503C(0x128, 1, entity->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->flagsD0 |= 4;
            object->vector58.y = -0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->flagsD0 |= 4;
            object->vector58.y = -0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        fn_80129E1C(entity, 0x14, 1);
        fn_80005378(1, 0xA, 8.0f);
        entity->state92++;
    case 4:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 5:
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129E1C(entity, 0x15, 1);
            break;
        case 1:
            fn_80129E1C(entity, 0x34, 1);
            break;
        case 2:
            fn_80129E1C(entity, 0x35, 1);
            break;
        case 3:
            fn_80129E1C(entity, 0x36, 1);
            break;
        }
        fn_800E348C(entity, 8, 0, 0, 6);
        entity->state92++;
    case 6:
        if (fn_800E36CC(entity) != 0) {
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
            entity->valueA4 = 0.0f;
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else if (entity->flag7D0 == 0) {
                fn_800FE8C0(entity, 1, 0xB);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        animationFrame = entity->valueF4;
        if (animationFrame == 40.0f) {
            fn_80129E1C(entity, 0x16, 1);
        }
        if (animationFrame == 66.0f) {
            fn_80005378(1, 0xA, 16.0f);
        }
        break;
    }
}

/* Turns to the player, then creates an object with fn_800F47C8 on animation frame 47 */
void fn_8001C8D0(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* shot;
    f32 turn;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 5, 2);
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.06981317f);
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
        fn_800E348C(entity, 0xD, 0, 0, 3);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->toggle7D2 = 0;
        lbl_803381B0->value1BC8 = 500.0f;
        lbl_803381B0->value1BBC = -0.3f;
        lbl_803381B0->flagsA78 |= 0x800000;
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
                fn_800FE8C0(entity, 1, 0xC);
            } else {
                fn_800FE8C0(entity, 1, 0xB);
            }
        }
        if (entity->valueF4 == 47.0f) {
            fn_80129E1C(entity, 0x3E, 1);
            entity->flag7D0 = 0;
            entity->flags17C = (entity->flags17C & ~0x100000) | 0x80000;
            if (entity->state94 == 0xB3) {
                shot = fn_800F47C8(0.0f, -1, 0x40007, 0xE3, 0, 0xFF, 0.0f, entity->transform.position.y + 250.0f,
                                   entity->transform.position.z, 2, entity->group794);
            } else {
                shot = fn_800F47C8(0.0f, -1, 0x40007, 0x7D, 0, 0xFF, 0.0f, entity->transform.position.y + 250.0f,
                                   entity->transform.position.z, 2, entity->group794);
            }
            if (shot != NULL) {
                if (entity->transform.rotation.y > 1.5707964f) {
                    shot->transform.position.z -= 220.0f;
                    shot->transform.rotation.x = 3.6415927f;
                    shot->value7AC = -2.7488937f;
                    shot->target7B8.x = 0.25f;
                } else {
                    shot->transform.position.y += 50.0f;
                    shot->transform.position.z += 220.0f;
                    shot->transform.rotation.x = -0.75f;
                    shot->value7AC = -0.3926991f;
                    shot->target7B8.x = -0.25f;
                }
                while (shot->transform.rotation.x >= 3.1415927f) {
                    shot->transform.rotation.x -= 6.2831855f;
                }
                while (shot->transform.rotation.x <= -3.1415927f) {
                    shot->transform.rotation.x += 6.2831855f;
                }
            }
        }
        break;
    }
}
