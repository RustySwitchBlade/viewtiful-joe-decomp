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
void fn_80036B1C(GameEntity* entity);
void fn_80036BBC(GameEntity* entity);
void fn_8019C444(void* handle);

#define BONE(entity, index) ((u8*)fn_8019D610((entity)->value84, (index)) + 0xA0)

/*
 * In state 0, when state94 is 0xC, creates six world objects at nodes linked from the entity with random vectors and
 * sets the entity's flag 0x80000000. Otherwise lowers alpha277 by 2 per call in state 2 and sets that flag at 2 or less.
 */
void fn_80034F78(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    GameWorldObject* part;
    GameVec3 v;
    u32 i;
    u32 voice;

    switch (entity->state92) {
    case 0:
        if (entity->state94 == 0xC) {
            if (!(entity->flags178 & 0x100)) {
                fn_800F947C(0, &entity->transform.position, entity->value831);
            }
            fn_800A1198(entity);
            fn_800FA450(player, 5);
            if (!(fn_8019D630() & 3)) {
                voice = fn_8019D630() & 1;
                if (voice == 0) {
                    fn_80129E1C(entity, 0x13, 1);
                } else if (voice == 1) {
                    fn_80129E1C(entity, 0x14, 1);
                }
            }
            for (i = 0; i <= 5; i++) {
                part = NULL;
                switch (i) {
                case 0:
                    v.x = fn_8019D6A4() * 10.0f + 5.0f;
                    v.y = i * (fn_8019D630() & 3) + 10.0f;
                    v.z = fn_8019D704() * 10.0f;
                    part = fn_800C513C(0x3EF, 2, BONE(entity, 2));
                    break;
                case 1:
                    v.x = fn_8019D6A4() * 20.0f + 5.0f;
                    v.y = i * (fn_8019D630() & 3) + 17.0f;
                    v.z = fn_8019D704() * 7.0f;
                    part = fn_800C513C(0x3F0, 2, BONE(entity, 4));
                    break;
                case 2:
                    v.x = fn_8019D6A4() * 8.0f;
                    v.y = i * (fn_8019D630() & 7) + 8.0f;
                    v.z = -4.0f - i * (fn_8019D630() & 3);
                    part = fn_800C513C(0x3F1, 2, BONE(entity, 7));
                    break;
                case 3:
                    v.x = fn_8019D6A4() * 12.0f;
                    v.y = i * (fn_8019D630() & 7) + 8.0f;
                    v.z = i * (fn_8019D630() & 3) + 4.0f;
                    part = fn_800C513C(0x3F1, 2, BONE(entity, 0xB));
                    if (part != NULL) {
                        part->flagsD0 |= 4;
                    }
                    break;
                case 4: {
                    f32 baseY = 15.0f; /* matching aid: a named local, so that the constant is loaded before the loop */

                    fn_8019D6A4();
                    v.x = 10.0f;
                    v.y = i * (fn_8019D630() & 3) + baseY;
                    v.z = fn_8019D704() * i;
                    part = fn_800C513C(0x3F2, 2, BONE(entity, 0xF));
                    break;
                }
                case 5:
                    fn_8019D6A4();
                    v.x = 10.0f;
                    v.y = 10.0f - i * (fn_8019D630() & 3);
                    v.z = fn_8019D704() * 5.0f;
                    part = fn_800C513C(0x3F2, 2, BONE(entity, 0x12));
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
            fn_80129D10(0, 0x5C);
            v.x = 0.0f;
            v.y = 60.0f;
            v.z = 0.0f;
            fn_800A2080(entity, &v);
            entity->flags8C &= ~0x9000;
            entity->flags7A8 |= 0x80000000;
            fn_8019BF80(0xA);
            break;
        }
        entity->flags7A8 |= 0x10;
        fn_80036B1C(entity);
        entity->state92++;
        break;
    case 1:
        entity->state92++;
        entity->flags8C |= 0x10;
        entity->flags7A8 &= ~0x20;
        /* fall through */
    case 2:
        entity->alpha277 -= 2;
        fn_80036BBC(entity);
        if (entity->alpha277 <= 2) {
            entity->state92 = 0xB;
            fn_8019C444(entity->handleB28);
            entity->flags8C &= ~0x9000;
            entity->flagsA14 |= 0x40000;
            if (entity->owner1060 != NULL) {
                entity->owner1060->flagsA14 &= ~0x40000;
                entity->owner1060 = NULL;
            }
            entity->flagsA14 |= 0x20000;
            if (entity->owner1060 != NULL) {
                entity->owner1060->flagsA14 &= ~0x20000;
                entity->owner1060 = NULL;
            }
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }
}
