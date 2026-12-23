#include "game.h"

int fn_80129E1C(GameEntity *, int, int);
s32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
void *fn_8019D610(u32, s32);
GameWorldObject *fn_800C513C(s32, s32, void *);
GameWorldObject *fn_800A1FE0(GameEntity *, GameVec3 *);
GameWorldObject *fn_800A2080(GameEntity *, GameVec3 *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_8009AE8C(GameEntity *);

extern const u8 lbl_8021CAA4[];
extern const u8 lbl_8021CA6C[];

/* While bit 0x20 of flags7A8 is clear, lowers value7EC (not below -22) and moves the entity along y by it, stopping 50
   above referenceY if bit 0x2000 of flags8C is set, which also clears bit 0x1 of flags9B6. State 0 sets the entity up and
   falls into state 1, and that into state 2, which waits for the cleared bit. States 3 and 4 run down valueA8 and wait
   on valueA4, state 5 switches value275 and value276 between two values every four calls. States 2 to 4 set bit
   0x80000000 of flags7A8 and call fn_8009AE8C if y is below 550, state 5 does once valueA4 passes 60. Afterwards
   rotation.y and rotation.x are advanced by valueA8 and kept within pi. */
void fn_8009A99C(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;

    entity->transform.position.x = 0.0f;
    if (!(entity->flags7A8 & 0x20)) {
        entity->value7EC -= step * 1.8f;
        if (entity->value7EC < -22.0f) {
            entity->value7EC = -22.0f;
        }
        entity->transform.position.y += entity->value7EC * step;
        if ((entity->flags8C & 0x2000) && entity->transform.position.y <= entity->referenceY + 50.0f) {
            entity->flags9B6 &= ~1;
            entity->transform.position.y = entity->value260 = entity->referenceY + 50.0f;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
    }

    entity->valueA4 += step;
    switch (entity->state92) {
    case 0:
        lbl_803381B0->flagsA78 |= 0x800000;
        lbl_803381B0->value1BC8 = 150.0f;
        if (entity->state94 == 150) {
            fn_80129E1C(entity, 2, 0);
        }
        entity->flags9B6 |= 1;
        entity->flags8C |= 0x50000;
        entity->flags7A8 |= 0x10;
        entity->value78 = 1.0f;
        entity->value7C = 1.0f;
        entity->scale80 = 1.0f;
        entity->valueA4 = 0.0f;
        entity->valueA8 = fn_8019D6A4() * 5.0f + 70.0f;
        entity->value7EC = 80.0f;
        entity->state92++;
        /* fall through */
    case 1:
        if (entity->valueA4 > 30.0f) {
            entity->flags7A8 &= ~0x10;
            entity->state92++;
        }
        /* fall through */
    case 2:
        entity->value796 = 0;
        fn_800DD9A0(entity, lbl_8021CAA4);
        fn_800FE808(entity, step * 5.0f, entity->transform.rotation.y);
        if (!(entity->flags9B6 & 1)) {
            if (entity->transform.position.y < 550.0f) {
                entity->flags7A8 |= 0x80000000;
                fn_8009AE8C(entity);
            } else {
                entity->flags7E8 = 0x80000000;
                entity->value7EC = 10.0f;
                entity->speed7F0 = 0.0f;
                entity->state7E7 = 1;
            }
            fn_800DD9A0(entity, lbl_8021CA6C);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 3:
        if (entity->valueA8 > 10.0f) {
            entity->valueA8 -= step;
        } else {
            entity->valueA8 = 0.0f;
            entity->state92++;
        }
        if (entity->transform.position.y < 550.0f) {
            entity->flags7A8 |= 0x80000000;
            fn_8009AE8C(entity);
        }
        break;
    case 4:
        if (entity->valueA4 > 540.0f) {
            entity->valueA4 = 0.0f;
            entity->index9C = 0;
            entity->state92++;
        }
        if (entity->transform.position.y < 550.0f) {
            entity->flags7A8 |= 0x80000000;
            fn_8009AE8C(entity);
        }
        break;
    case 5:
        if (entity->valueA4 > 60.0f) {
            entity->flags8C &= ~0x9004;
            entity->flags7A8 |= 0x10;
            entity->flags7A8 |= 0x80000000;
            fn_8009AE8C(entity);
        } else {
            entity->flags8C |= 0x10;
            entity->index9C++;
            if (entity->index9C & 4) {
                entity->value275 = entity->value276 = 20;
            } else {
                entity->value275 = entity->value276 = 255;
            }
        }
        break;
    }

    entity->transform.rotation.y += entity->valueA8 * 0.017453292f;
    while (entity->transform.rotation.y >= GAME_PI) {
        entity->transform.rotation.y -= GAME_TAU;
    }
    while (entity->transform.rotation.y <= -GAME_PI) {
        entity->transform.rotation.y += GAME_TAU;
    }
    entity->transform.rotation.x += entity->valueA8 * 0.2f * 0.017453292f;
    while (entity->transform.rotation.x >= GAME_PI) {
        entity->transform.rotation.x -= GAME_TAU;
    }
    while (entity->transform.rotation.x <= -GAME_PI) {
        entity->transform.rotation.x += GAME_TAU;
    }
}

/* Spawns five objects of types 0x822F-0x8233, with y and z values in vector58 that are random except for the first
   one's y, and after each one sets objectFE0 from fn_800A1FE0 or fn_800A2080, depending on a bit of flagsAA4. */
void fn_8009AE8C(GameEntity *entity) {
    GameVec3 v;
    GameWorldObject *object;
    s32 i;

    for (i = 0; i <= 4; i++) {
        object = NULL;
        v.x = 0.0f;
        switch (i) {
        case 0:
            v.y = i * (fn_8019D630() & 3) + 10.0f;
            v.z = fn_8019D704() * 10.0f;
            object = fn_800C513C(0x822F, 2, (u8 *)fn_8019D610(entity->value84, 0) + 0xA0);
            if (object != NULL) {
                object->position90.z = 2.0f;
            }
            break;
        case 1:
            v.y = i * (fn_8019D630() & 3) + 17.0f;
            v.z = fn_8019D704() * 7.0f;
            object = fn_800C513C(0x8230, 2, (u8 *)fn_8019D610(entity->value84, 0) + 0xA0);
            if (object != NULL) {
                object->position90.z = 2.0f;
                object->position.y -= 20.0f;
                object->position.z -= 40.0f;
            }
            break;
        case 2:
            v.y = i * (fn_8019D630() & 7) + 8.0f;
            v.z = -4.0f - i * (fn_8019D630() & 3);
            object = fn_800C513C(0x8231, 2, (u8 *)fn_8019D610(entity->value84, 0) + 0xA0);
            if (object != NULL) {
                object->position90.z = 2.0f;
                object->position.y -= 40.0f;
                object->position.z += 40.0f;
            }
            break;
        case 3:
            v.y = i * (fn_8019D630() & 7) + -8.0f;
            v.z = i * (fn_8019D630() & 3) + 4.0f;
            object = fn_800C513C(0x8232, 2, (u8 *)fn_8019D610(entity->value84, 0) + 0xA0);
            if (object != NULL) {
                object->position90.z = 2.0f;
                object->position.y -= 40.0f;
                object->position.z -= 40.0f;
            }
            break;
        case 4:
            v.y = i * (fn_8019D630() & 3) + 15.0f;
            v.z = fn_8019D704() * i;
            object = fn_800C513C(0x8233, 2, (u8 *)fn_8019D610(entity->value84, 0) + 0xA0);
            if (object != NULL) {
                object->position90.z = 2.0f;
                object->position.y -= 60.0f;
                object->position.z += 40.0f;
            }
            break;
        }
        if (object != NULL) {
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->position90.z = 0.7f;
            object->vector58.y = fn_8019D6A4() * 2.0f;
            object->vector58.y = v.y;
            object->vector58.z = v.z * 1.2f;
            object->value88 = (i + 2) * 360.0f * 0.000244140625f;
        }
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            entity->objectFE0 = fn_800A1FE0(entity, NULL);
            if (entity->state94 == 0x96) {
                fn_80129E1C(entity, 1, 0);
            }
        } else {
            entity->objectFE0 = fn_800A2080(entity, NULL);
            if (entity->state94 == 0x96) {
                fn_80129E1C(entity, 0, 0);
            }
        }
    }
}
