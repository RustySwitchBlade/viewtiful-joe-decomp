#include "game.h"
#include "game_entity.h"

f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
GameEntity* fn_8009F910(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_80034990(GameEntity* entity);
int fn_800E36CC(void* object);

/* Faces the player and, every fourth frame, pairs up with a nearby partner */
void fn_8003474C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    GameEntity* other;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y,
                                                lbl_803381B0->value52484 * entity->value9EC * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (entity->state93) {
    case 0:
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x80000002, 0, 1, 0xA);
        } else {
            fn_800A42C4(entity, 0x80000000, 0, 1, 0xA);
        }
        entity->state93 = 1;
        entity->valueA4 = 32.0f;
    case 1:
        other = fn_8009F910(entity);
        if (other != NULL && entity->count9C2 == 4) {
            entity->count9C2 = 0;
            if (entity->value1043 == 0) {
                entity->flagsA14 |= 0x2000;
                other->flagsA14 |= 0x1000;
                if (other->value1043 != 0) {
                    fn_800FE8C0(entity, 1, 0x12);
                } else {
                    goto partner;
                }
            } else {
                entity->flagsA14 |= 0x1000;
                other->flagsA14 |= 0x2000;
                if (other->value1043 == 1) {
                partner:
                    fn_800FE8C0(other, 1, 0xE);
                } else {
                    fn_800FE8C0(entity, 1, 0x12);
                }
            }
            fn_800FE8C0(entity, 1, 0x12);
            other->flagsA14 |= 0x800;
            entity->flagsA14 |= 0x800;
            break;
        }
        entity->count9C2++;
        fn_80034990(entity);
        fn_800E36CC(entity);
        break;
    }
}

f32 fn_8019D6A4(void);
u32 fn_8019D630(void);

/* Picks an attack from the distance to the player, health and a random roll */
void fn_80034990(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    int pick = 0;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    f32 r = fn_8019D6A4();
    int dz;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, frame * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    dz = (int)(entity->transform.position.z - player->transform.position.z);
    dz = dz < 0 ? -dz : dz;
    switch (entity->state93) {
    case 0:
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x80000002, 0, 1, 0xA);
        } else {
            fn_800A42C4(entity, 0x80000000, 0, 1, 0xA);
        }
        entity->state93 = 1;
        entity->valueA4 = 32.0f;
    case 1:
        if (player->kind90 == 2) {
            fn_800FE8C0(entity, 1, 1);
            entity->valueA8 = (u8)(fn_8019D630() % 20) + 30;
        } else if (dz > 600) {
            fn_800FE8C0(entity, 1, 0xE);
        } else if ((f32)dz > 230.00002f) {
            if (entity->state95 != 0) {
                if (r < 0.4f) {
                    fn_800FE8C0(entity, 1, 7);
                } else if (r <= 1.0f) {
                    fn_800FE8C0(entity, 1, 0xE);
                }
            } else {
                fn_800FE8C0(entity, 1, 8);
            }
        } else if ((f32)dz > 115.0f) {
            if (entity->state95 != 0) {
                if (r < 0.2f) {
                    fn_800FE8C0(entity, 1, 7);
                } else if (r < 0.4f) {
                    fn_800FE8C0(entity, 1, 0xA);
                } else if (r < 0.6f) {
                    fn_800FE8C0(entity, 1, 2);
                } else if (r <= 1.0f) {
                    if (r <= 0.7f) {
                        entity->flagsA14 |= 0x00800000;
                    } else if (r <= 0.9f) {
                        entity->flagsA14 |= 0x02000000;
                    } else {
                        entity->flagsA14 |= 0x01000000;
                    }
                    fn_800FE8C0(entity, 1, 0xE);
                }
            } else {
                if (entity->valueFAC > (s16)entity->maxFAE / 2) {
                    if (r < 0.6f) {
                        fn_800FE8C0(entity, 1, 2);
                    } else if (r <= 1.0f) {
                        pick = 1;
                    }
                } else {
                    pick = 1;
                }
                if (pick != 0) {
                    if (entity->state95 == 0) {
                        entity->flagsA14 |= 0x04000000;
                    } else {
                        if (r < 0.7f) {
                            entity->flagsA14 |= 0x04000000;
                        } else if (r < 0.8f) {
                            entity->flagsA14 |= 0x02000000;
                        } else if (r < 0.9f) {
                            entity->flagsA14 |= 0x01000000;
                        }
                        entity->flagsA14 |= 0x00800000;
                    }
                    fn_800FE8C0(entity, 1, 0xE);
                }
            }
        } else {
            if (entity->valueFAC > (s16)entity->maxFAE / 2) {
                if (r < 0.6f) {
                    fn_800FE8C0(entity, 1, 2);
                } else if (r <= 1.0f) {
                    pick = 1;
                }
            } else {
                pick = 1;
            }
            if (pick != 0) {
                if (entity->state95 == 0) {
                    entity->flagsA14 |= 0x04000000;
                } else {
                    if (r < 0.7f) {
                        entity->flagsA14 |= 0x04000000;
                    } else if (r < 0.8f) {
                        entity->flagsA14 |= 0x02000000;
                    } else if (r < 0.9f) {
                        entity->flagsA14 |= 0x01000000;
                    }
                    entity->flagsA14 |= 0x00800000;
                }
                fn_800FE8C0(entity, 1, 0xE);
            }
        }
        if (entity->transform.position.y != entity->referenceY) {
            entity->value7EC = frame * 0.19999993f;
        }
        fn_800E36CC(entity);
        break;
    }
}
