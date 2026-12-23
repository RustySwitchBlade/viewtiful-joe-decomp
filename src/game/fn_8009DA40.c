#include "game.h"

/* The entity fields these functions use. */
typedef struct Entity {
    GameTransform transform;
    GameVec3 vector78;
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93;
    u8 state94;
    u8 pad95[0x9C - 0x95];
    s16 index9C;
    s16 value9E;
    u8 padA0[0xA4 - 0xA0];
    f32 valueA4;
    f32 valueA8;
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x184 - 0xB4];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x304 - 0x198];
    u32* flags304;
    u8 pad308[0x7AC - 0x308];
    GameVec3 start7AC;
    GameVec3 target7B8;
    GameVec3 position7C4;
    u8 pad7D0[0x7EC - 0x7D0];
    f32 value7EC;
    u8 pad7F0[0x9D4 - 0x7F0];
    f32 value9D4;
    f32 value9D8;
    u8 pad9DC[0x9FC - 0x9DC];
    GameVec3 vector9FC;
    GameVec3 vectorA08;
    u32 flagsA14;
    u8 padA18[0x1060 - 0xA18];
    struct Entity* owner1060;
} Entity;

/* A node of the list at Entity::value84, linked through 0x84. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

typedef struct GameFlags {
    u8 pad0[0xA8C];
    u32 flagsA8C;
    u32 flagsA90[2];
    u8 padA98[0xAB0 - 0xA98];
    u32 flagsAB0[8];
} GameFlags;

#define FLAGS ((GameFlags*)lbl_803381B0)

void fn_8008BE94(GameVec3* position, f32 distance, f32 angle);
void fn_8009E168(Entity* e);
void fn_8009E47C(Entity* e);
void fn_8009E528(Entity* e);
void fn_8009E544(Entity* e);
void fn_8009E680(Entity* e);
s32 fn_8009E8E4(Entity* e);
void* fn_80129D10(s32, s32);
ModelNode* fn_8019D610(u32 id, s32);

/* Turns the entity in states 0 to 2 while flagsA14 has 0x40000000. */
void fn_8009DA40(Entity* e) {
    f32 dt = lbl_803381B0->value52484;

    if ((e->flagsA14 & 0x40000000) && e->state92 <= 2) {
        e->transform.rotation.y += dt * 0.01745329238474369f;
    }
}

/* Handles states 0 to 5 (state92): state 0 waits until the player is near, or can
   follow owner1060 while the top bit of flagsA14 is set; the later ones move and turn the entity. */
void fn_8009DA7C(Entity* e) {
    Entity* player = (Entity*)&lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    f32 dy = 0.0f; /* always set before use; the initial value puts 0.0f first in the constant pool */
    f32 dz = 0.0f;
    ModelNode* part;
    u32 ready = 0;
    u32 needed;

    if ((e->flagsA14 & 0x40000000) && e->state92 <= 2) {
        e->transform.rotation.y += dt * 0.01745329238474369f;
    }
    fn_8009E168(e);

    switch (e->state92) {
    case 0:
        if (lbl_803381B0->flagsA8C & 0x2000) {
            break;
        }
        if (e->flagsA14 & 0x80000000) {
            if ((e->flagsA14 & 0x08000000) && e->owner1060 != NULL) {
                if (fn_8009E8E4(e) == 1) {
                    fn_8009E680(e);
                    if (e->flagsA14 & 0x01000000) {
                        e->transform.rotation.y = e->owner1060->transform.rotation.y;
                    }
                    if (e->flagsA14 & 0x00800000) {
                        e->transform.rotation.y = e->owner1060->transform.rotation.y - 3.1415927410125732f;
                    }
                } else {
                    e->value7EC = 18.0f;
                    e->flagsA14 &= ~0x80000000;
                    e->flagsA14 &= ~0x08000000;
                }
            }
        } else {
            dz = player->transform.position.z - e->transform.position.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            dy = player->transform.position.y - e->transform.position.y;
            if (dy < 0.0f) {
                dy = -dy;
            }
            if (dz < 200.0f && dy < 300.0f) {
                e->state92 = 1;
                e->vector9FC.x = e->target7B8.x;
                e->vector9FC.y = e->target7B8.y;
                e->vector9FC.z = e->target7B8.z;
                e->vectorA08.x = e->start7AC.x;
                e->vectorA08.y = e->start7AC.y;
                e->vectorA08.z = e->start7AC.z;
                e->valueA8 = 40.0f; /* overwritten at once, but it decides the registers used here */
                e->valueA8 = 1.0f / e->valueA8;
                e->start7AC = e->transform.position;
                e->position7C4 = player->transform.position;
                fn_8008BE94(&e->position7C4, e->value9D4, player->transform.rotation.y);
                fn_80129D10(0, 0x60);
                e->owner1060 = player;
                fn_8009E528(e);
            }
        }
        break;
    case 1:
        part = fn_8019D610(e->owner1060->value84, 0);
        e->position7C4 = player->transform.position;
        e->position7C4.y = part->positionA0.y + e->value9D8;
        fn_8008BE94(&e->position7C4, e->value9D4, player->transform.rotation.y);
        fn_8009E47C(e);
        if (e->timerB0 >= 1.0f) {
            e->position7C4.x = e->vectorA08.x;
            e->position7C4.y = e->vectorA08.y;
            e->position7C4.z = e->vectorA08.z;
            e->flags8C &= ~0xF000;
            e->state92++;
        }
        break;
    case 2:
        fn_8009E680(e);
        if (e->flagsA14 & 0x01000000) {
            e->transform.rotation.y = player->transform.rotation.y;
        }
        if (e->flagsA14 & 0x00800000) {
            e->transform.rotation.y = player->transform.rotation.y - 3.1415927410125732f;
        }
        if (e->flagsA14 & 0x10000000) {
            break;
        }
        dz = e->position7C4.z - player->transform.position.z;
        if (dz < 0.0f) {
            dz = -dz;
        }
        dy = e->position7C4.y - player->transform.position.y;
        if (dy < 0.0f) {
            dy = -dy;
        }
        if (dz < 200.0f && dy < 200.0f) {
            ready |= 1;
        }
        if (FLAGS->flagsAB0[e->value9E >> 5] & (0x80000000 >> (e->value9E & 0x1F))) {
            ready |= 2;
        }
        needed = 3;
        if (e->value9E == -1) {
            needed = 1;
        }
        if (ready == needed) {
            e->flags8C |= 0xC0000;
            e->transform.rotation.y = 0.0f;
            e->transform.rotation.x = 0.0f;
            e->transform.rotation.z = 0.0f;
            part = fn_8019D610(e->owner1060->value84, 0);
            e->timerB0 = e->transform.position.y - part->positionA0.y;
            e->position184 = e->owner1060->position184;
            e->transform.position = e->position184;
            e->transform.position.x -= 5.0f;
            e->transform.position.y = part->positionA0.y + e->timerB0;
            fn_8008BE94(&e->transform.position, -60.0f, e->owner1060->angle194);
            e->timerB0 = 0.0f;
            e->timerAC = 50.0f;
            e->valueA8 = 1.0f / e->timerAC;
            e->start7AC = e->transform.position;
            e->vectorA08.x = e->vector78.z;
            fn_80129D10(0, 0x51);
            e->flagsA14 |= 0x400000;
            e->state92++;
            e->flags8C &= ~0x3000;
        }
        break;
    case 3:
        e->vector78.x -= (e->vectorA08.x - e->valueA4) / e->timerAC * dt;
        e->vector78.y = e->vector78.x;
        e->vector78.z = e->vector78.x;
        e->transform.rotation.x += e->vector9FC.x / e->timerAC * dt;
        e->transform.rotation.y += e->vector9FC.y / e->timerAC * dt;
        e->transform.rotation.z += e->vector9FC.z / e->timerAC * dt;
        e->transform.position.x += (e->position7C4.x - e->start7AC.x) / e->timerAC * dt;
        fn_8009E47C(e);
        if (e->timerB0 >= 1.0f) {
            e->owner1060 = NULL;
            fn_8009E544(e);
            FLAGS->flagsA90[e->index9C >> 5] |= 0x80000000 >> (e->index9C & 0x1F);
            if (e->flagsA14 & 0x20000000) {
                e->flags8C &= ~0x700;
            }
            e->flagsA14 |= 0x02000000;
            if (e->flags304 != NULL) {
                *e->flags304 |= 0x04000000;
            }
            e->flags8C &= ~0x3000;
            e->state92++;
        }
        break;
    case 4:
        if (e->state94 == 0x9C || e->state94 == 0x9D) {
            fn_80129D10(1, 0x23);
        } else if (e->state94 == 0x51) {
            fn_80129D10(1, 6);
        } else if (e->state94 == 0x8C) {
            fn_80129D10(1, 0xD);
        }
        e->state92++;
        /* falls through */
    case 5:
        e->transform.position = e->position7C4;
        break;
    }
}
