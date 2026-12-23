#include "game.h"
#include "game_entity.h"

extern void (*lbl_80214DE8[])(GameEntity* entity);
extern u8 lbl_80214F0C[];

f32 cosf(f32 x);
void fn_80005378(int a, int b, f32 c);
void fn_800067D0(s8 group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 const GameVec3* b, const GameVec3* c, int d);
void fn_80022D08(GameEntity* entity);
void fn_800232C4(GameEntity* entity);
void fn_80023370(GameEntity* entity, int a);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
GameEntity* fn_8009F4E8(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
int fn_800A1C24(GameEntity* entity, int type);
void fn_800A26D0(GameEntity* entity);
void fn_800A39E0(GameEntity* entity);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
GameWorldObject* fn_800C513C(int type, int a, const GameVec3* position);
void fn_800C5430(int id);
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
f32 fn_8019D704(void);

/* Moves y by the speed angle7B0 (from -26, rising by 0.8) until the speed is positive, then up at a fixed rate to
   limit2E0. There it creates a row of 6 entities 250 apart, one of which can be of another kind, or of 8 entities
   180 apart when state94 is 0xB2 */
void fn_80020E30(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;
    GameEntity* child;
    u32 i;
    u32 count;
    u32 pick;
    int kind;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 8, 0, 1, 2);
        entity->flags7A8 |= 0x10;
        entity->state830 = 0xFF;
        entity->transform.rotation.x = 0.0f;
        entity->timerB0 = 600.0f;
        entity->flag7D0 = 1;
        lbl_803381B0->flagsA78 |= 0x800000;
        lbl_803381B0->value1BC8 = 500.0f;
        lbl_803381B0->value1BA8 = 200.0f;
        lbl_803381B0->value1BB4 = 200.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_80129E1C(entity, 3, 1);
        fn_800E348C(entity, 9, 0, 0x15, 1);
        entity->angle7B0 = -26.0f;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        entity->transform.position.y += entity->angle7B0 * step;
        if ((entity->angle7B0 += 0.8f) > 0.0f) {
            object = fn_800C503C(0x203, 0, entity->value84, 1);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->valueD4 = -1;
                object->position90.z = 2.2f;
            }
            entity->flagsD8 &= ~4;
            kind = 0x94;
            if (entity->state94 == 0xB2) {
                kind = 0xE5;
            }
            fn_8009F3C4(-1, 0x16B017, kind, 1, 0xFF, entity->transform.rotation.y, entity->value25C, entity->value260,
                        entity->value264, 2, entity->value831, entity->group794);
            entity->timerAC = 0.0f;
            entity->state92++;
        }
        break;
    case 4:
        fn_800E36CC(entity);
        if ((entity->timerAC += step) >= 6.0f) {
            kind = 0x94;
            if (entity->state94 == 0xB2) {
                kind = 0xE5;
            }
            fn_8009F3C4(-1, 0x16B017, kind, 1, 0xFF, entity->transform.rotation.y, entity->value25C, entity->value260,
                        entity->value264, 2, entity->value831, entity->group794);
            entity->timerAC = 0.0f;
        }
        if ((entity->transform.position.y += step * 48.0f) >= entity->limit2E0) {
            pick = 0xFF;
            fn_80129E1C(entity, 4, 1);
            fn_80129E1C(entity, 0x1A, 1);
            fn_80005378(1, 0x28, 15.0f);
            fn_800C5430(0x203);
            object = fn_800C503C(0x203, 0, entity->value84, 1);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->valueD4 = -1;
                object->position90.z = 5.2f;
                object->valueC4 = 0.91f;
            }
            if (entity->countA0 <= 0) {
                entity->countA0++;
            } else {
                entity->countA0 = 0;
                pick = fn_8019D630() & 3;
                pick += fn_8019D630() & 3;
            }
            count = 6;
            if (entity->state94 == 0xB2) {
                count = 8;
            }
            for (i = 0; i < count; i++) {
                if (entity->state94 == 0xB2) {
                    child = fn_8009F4E8(-1, 0x16B707, 0x1C, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->value831,
                                        entity->group794);
                } else if (i == pick) {
                    child = fn_8009F4E8(-1, 0x16B707, 0x39, 1, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->value831,
                                        entity->group794);
                } else {
                    child = fn_8009F4E8(-1, 0x16B707, 0x1C, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->value831,
                                        entity->group794);
                }
                if (child != NULL) {
                    child->transform.position.x = child->value25C = 0.0f;
                    child->transform.position.y = child->value260 = entity->transform.position.y;
                    if (entity->state94 == 0xB2) {
                        child->transform.position.z = child->value264 =
                            entity->transform.position.z + i * 180 - 540.0f;
                    } else {
                        child->transform.position.z = child->value264 =
                            entity->transform.position.z + i * 250 - 500.0f;
                    }
                }
            }
            entity->state92++;
        } else {
            fn_800DD9A0(entity, lbl_80214F0C);
        }
        break;
    case 5:
        fn_800E348C(entity, 0xA, 0, 0x11, 1);
        entity->state92++;
    case 6:
        if (fn_800E36CC(entity) != 0) {
            entity->flags8C |= 0x8000;
            entity->state830 = 0;
            entity->flags7A8 &= ~0x10;
            fn_800FE8C0(entity, 1, 6);
        }
        break;
    }
}

/* Hovers toward the target at value7C4 with a cosine bob */
void fn_800213E0(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 0x11, 4);
        entity->transform.rotation.x = 0.0f;
        entity->valueA4 = 240.0f;
        entity->angle7B0 = 0.0f;
        entity->value7B4 = 0.0f;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2)) <= 0.0f) {
            if (entity->flag7D5 != 0) {
                fn_800232C4(entity);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        } else {
            entity->transform.position.y += (entity->value7C8 + 200.0f - entity->transform.position.y) / 20.0f * step;
            entity->transform.position.y += cosf(entity->angle7B0) * 6.0f * step;
            entity->angle7B0 += step * 0.08f;
            entity->transform.position.z += (entity->value7CC - entity->transform.position.z) / 30.0f * step;
            entity->transform.position.z += cosf(entity->value7B4) * 15.0f * step;
            entity->value7B4 += step * 0.04f;
        }
        break;
    }
    fn_800E36CC(entity);
    fn_80023370(entity, 0);
}

/* Turns toward the target at value7C4 while moving y to 200 above it over 40 time units (state93 set) or to 360 above
   it over 20, and moves along its facing by speed7F0, set to -7 in the second case. Then picks the next state. */
void fn_80021654(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 1, 0, 0x15, 4);
        entity->flags8C |= 0x8000;
        if (entity->state93 != 0) {
            entity->angle7B0 = (entity->value7C8 + 200.0f - entity->transform.position.y) / 40.0f;
            if (entity->transform.position.z < entity->value7CC) {
                entity->value7B4 = (entity->value7CC - 180.0f - entity->transform.position.z) / 40.0f;
            } else {
                entity->value7B4 = (entity->value7CC + 180.0f - entity->transform.position.z) / 40.0f;
            }
            entity->valueA4 = 40.0f;
        } else {
            entity->angle7B0 = (entity->value7C8 + 360.0f - entity->transform.position.y) / 20.0f;
            entity->valueA4 = 20.0f;
            entity->speed7F0 = -7.0f;
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2)) <= 0.0f) {
            if (entity->state93 != 0) {
                fn_800FE8C0(entity, 1, 1);
            } else if (entity->flag7D5 == 0) {
                fn_800FE8C0(entity, 1, 0);
            } else {
                fn_800FE8C0(entity, 1, 3);
            }
        } else {
            entity->transform.position.y += entity->angle7B0 * step;
            fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
        }
        break;
    }
    fn_80023370(entity, 0);
}

/* Moves up until valueA4 runs out, creating an object before and after, then picks the next state */
void fn_80021900(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (step) {
    case 0:
        fn_800E348C(entity, 8, 0, 0x11, 0);
        entity->flags7A8 |= 0x10;
        entity->state830 = 0xFF;
        entity->value7D7 = step;
        entity->transform.rotation.x = 0.0f;
        entity->flags8C &= ~0x8000;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 9, 0, 0x11, 1);
        object = fn_800C503C(0x203, 0, entity->value84, 1);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->valueD4 = -1;
            object->position90.z = 2.2f;
            object->value228 = 55.0f;
        }
        fn_80129E1C(entity, 3, 1);
        entity->valueA4 = 50.0f;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        entity->transform.position.y += frame * 12.0f;
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            object = fn_800C503C(0x203, 0, entity->value84, 1);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->valueD4 = -1;
                object->position90.z = 2.2f;
                object->valueC4 = 0.9f;
            }
            entity->state92++;
        }
        fn_800DD9A0(entity, lbl_80214F0C);
        break;
    case 4:
        fn_800E348C(entity, 0xA, 0, 0x11, 1);
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        entity->flags8C |= 0x8000;
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            entity->flags7A8 &= ~0x10;
            if (++entity->value7D3 > 3) {
                if (entity->flag7D5 != 0) {
                    fn_800FE8C0(entity, 1, 7);
                    entity->value7D3 = 0;
                } else {
                    fn_800FE8C0(entity, 1, 6);
                }
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
    fn_80023370(entity, 1);
}

/* Runs the handler for state91 */
void fn_80021BF4(GameEntity* entity) {
    entity->flags7A8 &= ~0x1000;
    lbl_80214DE8[entity->state91](entity);
}

/* Spawns six entities around itself, then hovers toward the target at value7C4 and respawns them when few are left.
   When valueA4 runs out it creates two objects, one after the other, fades alpha277 to 255 and picks the next state */
void fn_80021C3C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* child;
    GameWorldObject* object;
    GameVec3 offset;
    u32 i;

    switch (step) {
    case 0:
        fn_80129E1C(entity, 0x17, 1);
        fn_800C5430(0x203);
        fn_800A39E0(entity);
        lbl_803381B0->flagsAAC &= ~0x40000000;
        entity->state830 = step;
        entity->flags8C &= ~0x8000;
        entity->flags8C &= ~4;
        entity->flags7A8 |= 0x11;
        entity->transform.rotation.x = 0.0f;
        lbl_803381B0->value52470 = 1;
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        entity->valueA4 = 180.0f;
        /* fallthrough */
    case 1:
    case 2:
        for (i = 0; i < 6; i++) {
            if (entity->state94 == 0xB2) {
                child = fn_8009F3C4(-1, 0x62007, 0x1F, 1, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->value831,
                                    entity->group794);
            } else {
                child = fn_8009F3C4(-1, 0x62007, 0x10, 1, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, entity->value831,
                                    entity->group794);
            }
            if (child != NULL) {
                if (fn_8019D630() & 1) {
                    child->transform.rotation.y = -1.5707964f;
                } else {
                    child->transform.rotation.y = 1.5707964f;
                }
                child->transform.position.x = child->value25C = 0.0f;
                child->transform.position.y = child->value260 =
                    fn_8019D704() * 100.0f + entity->transform.position.y + 40.0f;
                child->transform.position.z = child->value264 = fn_8019D704() * 100.0f + entity->transform.position.z;
                child->referenceY = entity->referenceY;
            }
        }
        entity->state92++;
        /* fallthrough */
    case 3:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            lbl_803381B0->flagsAAC |= 0x40000000;
            fn_80129E1C(entity, 5, 1);
            player->value28CC = entity->transform.position.x;
            player->value28D0 = entity->transform.position.y + 80.0f;
            player->value28D4 = entity->transform.position.z;
            entity->valueA4 = 30.0f;
            offset.x = 0.0f;
            offset.y = 80.0f;
            offset.z = 0.0f;
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, &offset, &offset, NULL, 0);
            object = fn_800C513C(0x252, 1, &offset);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.06f;
                object->position90.z = 2.0f;
            }
            entity->state92++;
        } else {
            entity->transform.position.y +=
                (entity->value7C8 + 155.0f - entity->transform.position.y) / 20.0f * frame;
            entity->transform.position.y += cosf(entity->angle7B0) * 2.0f * frame;
            entity->angle7B0 += frame * 0.08f;
            entity->transform.position.z +=
                (entity->value7CC + 90.0f - entity->transform.position.z) / 30.0f * frame;
            entity->transform.position.z += cosf(entity->value7B4) * 6.0f * frame;
            entity->value7B4 += frame * 0.04f;
            entity->valueA8 -= frame;
            if (entity->valueA8 < 0.0f) {
                u32 count;

                if (entity->state94 == 0xB2) {
                    count = fn_800A1C24(entity, 0x1F);
                } else {
                    count = fn_800A1C24(entity, 0x10);
                }
                entity->valueA8 = 60.0f;
                if (count <= 8) {
                    entity->state92 = 2;
                }
            }
        }
        break;
    case 4:
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7C4,
                                                    entity->transform.rotation.y, 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            entity->flags8C |= 0x14;
            entity->flags8C &= ~0x700;
            entity->alpha277 = 0x87;
            entity->valueA4 = 60.0f;
            offset.x = 0.0f;
            offset.y = 80.0f;
            offset.z = 0.0f;
            fn_80129E1C(entity, 0x18, 1);
            fn_80129E1C(entity, 6, 1);
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, &offset, &offset, NULL, 0);
            object = fn_800C513C(0x253, 1, &offset);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.06f;
                object->position90.z = 2.0f;
            }
            entity->state92++;
        }
        break;
    case 5:
        fn_800E36CC(entity);
        if ((int)entity->alpha277 < 255.0f) {
            entity->alpha277 += 6;
        }
        if ((int)entity->alpha277 >= 255.0f) {
            entity->alpha277 = 0xFF;
            entity->flags8C &= ~0x10;
            entity->flags8C |= 0x700;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            entity->flags8C |= 0x9700;
            entity->flags8C &= ~0x10;
            entity->flags7A8 &= ~0x10;
            entity->alpha277 = 0xFF;
            if (++entity->value7D3 > 3) {
                if (entity->flag7D5 != 0) {
                    fn_800FE8C0(entity, 1, 7);
                    entity->value7D3 = 0;
                } else {
                    fn_800FE8C0(entity, 1, 1);
                }
            } else {
                fn_800232C4(entity);
            }
        }
        break;
    }
}

/* Moves up 80 units at once, waits until valueA4 runs out and picks the next state */
void fn_800223F8(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;

    switch (step) {
    case 0:
        if (entity->flags7A8 & 0x200) {
            fn_80022D08(entity);
        }
        fn_800C5430(0x203);
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        entity->value7D7 = step;
        entity->transform.rotation.x = 0.0f;
        entity->flags8C |= 0x8000;
        entity->flags7A8 |= 0x11;
        fn_800E348C(entity, 0x10, 0, 0x10, 6);
        entity->transform.position.y += 80.0f;
        entity->valueA4 = 15.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E36CC(entity);
        if ((entity->valueA4 -= frame) < 0.0f) {
            entity->state830 = 0;
            entity->value7D7 = 0;
            entity->flags7A8 &= ~0x10;
            fn_800FE8C0(entity, 1, 6);
        }
        break;
    }
}
