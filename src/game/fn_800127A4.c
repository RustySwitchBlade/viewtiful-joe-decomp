#include "game.h"
#include "game_entity.h"

void fn_800F947C(int a, GameVec3* position, u8 group);
void fn_800A1198(GameEntity* entity);
void fn_800FA450(GameEntity* entity, int a);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
GameTransform* fn_8019D610(u32 id, int a);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
void* fn_80129D10(int a, int b);
void fn_800A2080(GameEntity* entity, GameVec3* offset);
void fn_8019BF80(int a);

#define BONE(entity, index) ((u8*)fn_8019D610((entity)->value84, (index)) + 0xA0)

/* Spawns six parts of types 0xE2-0xE5 with random velocities and plays sounds chosen by state94 */
void fn_800127A4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    GameWorldObject* part;
    GameVec3 v;
    u32 i;

    if (lbl_803381B0->flagsAA4 & 0x49000000) {
        fn_800F947C(0, &entity->transform.position, 3);
    }
    if (lbl_803381B0->modeC8C == 2 && lbl_803381B0->padC8D[0] == 0) { /* bytes 0xC8C and 0xC8D */
        if (entity->transform.position.y >= 500.0f) {
            fn_800F947C(0, &entity->transform.position, entity->value831);
            fn_800A1198(entity);
        }
    } else {
        if (entity->value831 != 3) {
            fn_800F947C(0, &entity->transform.position, entity->value831);
        }
        fn_800A1198(entity);
    }
    if (entity->value82C < 0) {
        if (entity->state94 == 0x14) {
            fn_800FA450(player, 5);
        } else if (entity->state94 == 8) {
            fn_800FA450(player, 2);
        } else if (entity->state94 == 0x81) {
            fn_800FA450(player, 3);
        } else if (entity->state94 == 0x4C || entity->state94 == 0xF) {
            fn_800FA450(player, 2);
        } else if (entity->state94 == 0xA) {
            fn_800FA450(player, 1);
        } else {
            switch (entity->state95) {
            case 0:
                fn_800FA450(player, 1);
                break;
            case 1:
                fn_800FA450(player, 1);
                break;
            case 2:
                fn_800FA450(player, 1);
                break;
            }
        }
    }
    for (i = 0; i <= 5; i++) {
        part = NULL;
        switch (i) {
        case 0:
            v.x = fn_8019D6A4() * 10.0f + 5.0f;
            v.y = i * (fn_8019D630() & 3) + 10.0f;
            v.z = fn_8019D704() * 10.0f;
            part = fn_800C513C(0xE3, 2, BONE(entity, 2));
            break;
        case 1:
            v.x = fn_8019D6A4() * 20.0f + 5.0f;
            v.y = i * (fn_8019D630() & 3) + 17.0f;
            v.z = fn_8019D704() * 7.0f;
            part = fn_800C513C(0xE2, 2, BONE(entity, 4));
            break;
        case 2:
            v.x = fn_8019D6A4() * 8.0f;
            v.y = i * (fn_8019D630() & 7) + 8.0f;
            v.z = -4.0f - i * (fn_8019D630() & 3);
            part = fn_800C513C(0xE4, 2, BONE(entity, 7));
            break;
        case 3:
            v.x = fn_8019D6A4() * 12.0f;
            v.y = i * (fn_8019D630() & 7) + 8.0f;
            v.z = i * (fn_8019D630() & 3) + 4.0f;
            part = fn_800C513C(0xE4, 2, BONE(entity, 0xB));
            if (part != NULL) {
                part->flagsD0 |= 4;
            }
            break;
        case 4:
            v.x = fn_8019D6A4() * 15.0f; /* matching aid: overwritten below; the original's loop hoists 15.0f, so it has a second use */
            v.x = 10.0f;
            v.y = i * (fn_8019D630() & 3) + 15.0f;
            v.z = fn_8019D704() * i;
            part = fn_800C513C(0xE5, 2, BONE(entity, 0xF));
            break;
        case 5:
            fn_8019D6A4();
            v.x = 10.0f;
            v.y = 10.0f - i * (fn_8019D630() & 3);
            v.z = fn_8019D704() * 5.0f;
            part = fn_800C513C(0xE5, 2, BONE(entity, 0x12));
            if (part != NULL) {
                part->flagsD0 |= 4;
            }
            break;
        }
        if (part != NULL) {
            part->valueC4 = 0.97f;
            part->vector58.x = -v.x;
            part->vector58.y = v.y;
            part->vector58.z = v.z * 1.7f;
            part->value70 = -1.3f;
            part->value88 = (i + 2) * 360.0f * 0.00024414063f;
        }
    }
    if (entity->state94 == 8 || entity->state94 == 0x81) {
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0x1B, 0);
        } else {
            fn_80129E1C(entity, 0x1C, 0);
        }
    } else if (entity->state94 == 0x14) {
        fn_80129E1C(entity, 0x3D, 0);
    } else if ((fn_8019D630() & 3) > 1) {
        i = fn_8019D630() & 3;
        if (i == 0) {
            fn_80129E1C(entity, 0x24, 0);
        } else if (i <= 2) {
            fn_80129E1C(entity, 0x25, 0);
        } else {
            fn_80129E1C(entity, 0x26, 0);
        }
    }
    fn_80129E1C(entity, 8, 0);
    fn_80129D10(0, 0x5C);
    v.z = v.x = 0.0f;
    v.y = 60.0f;
    fn_800A2080(entity, &v);
    entity->flags8C &= ~0x9000;
    entity->flags7A8 |= 0x80000000;
    fn_8019BF80(0xA);
}
