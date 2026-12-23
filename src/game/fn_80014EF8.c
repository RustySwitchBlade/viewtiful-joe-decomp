#include "game.h"
#include "game_entity.h"

/*
 * Fields of this enemy, read through an overlay so they stay struct-member accesses.
 * include/game_entity.h names all of them but the u16 at 0x1056; if it gains that, the overlay
 * can go: fn_8001560C, its only user, also matches with real GameEntity fields.
 */
typedef struct EnemyExtra {
    u8 pad0[0x7D8];
    u8 value7D8;
    u8 value7D9;
    u8 pad7DA[0x1056 - 0x7DA];
    u16 value1056;
    u8 pad1058[0x105A - 0x1058];
    u8 value105A;
} EnemyExtra;

#define EXTRA(e) ((EnemyExtra*)(e))

void fn_80012538(GameEntity* entity);
void fn_800A26D0(GameEntity* entity);
int fn_800A28E8(int a);
void fn_800FA450(GameEntity* entity, int a);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800A23F8(GameEntity* entity, void (*callback)(GameEntity*), int a, int b, f32 c);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);
int fn_800E36CC(void* object);
int fn_800E95A8(const GameTransform* a, const GameTransform* b);
void fn_800133F8(GameEntity* entity, int flag);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_80012E44(GameEntity* entity);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
u32 fn_8019D630(void);
void* fn_80129D10(int a, int b);
extern u16 lbl_80214920[];

/* Spawns an object at a random offset above the entity with a random drift */
void fn_80014EF8(GameEntity* entity, int type) {
    GameVec3 position;
    GameWorldObject* object;
    GameVec3* drift;

    position.x = entity->transform.position.x;
    position.y = fn_8019D6A4() * 100.0f + entity->transform.position.y + 30.0f;
    position.z = fn_8019D6A4() * 50.0f + entity->transform.position.z;
    object = fn_800C513C(type, 0xF, &position);
    if (object != NULL) {
        object->flags248 |= 0x40000;
        drift = &object->vector114;
        object->group24C = entity->group794;
        object->flagsD0 |= 0x2000;
        object->vector58.y = 2.0f * fn_8019D704() + 12.0f;
        if (entity->transform.rotation.y >= 1.5707964f) {
            object->flagsD0 |= 4;
            object->vector58.z = 4.0f;
        } else {
            object->vector58.z = -4.0f;
        }
        object->vector58.z += 2.0f * fn_8019D704();
        if (fn_8019D630() & 1) {
            object->vector58.z = -object->vector58.z;
        }
        object->position90.z = 0.8f;
        object->value70 = 1.8f;
        drift->x = object->vector58.x;
        drift->y = object->vector58.y;
        drift->z = object->vector58.z;
    }
}

/*
 * Compares valueFAC with 3/4, 1/2 and 1/4 of maxFAE. For each one it is below, sets the type passed
 * to fn_80014EF8 and, if flagsAA4 bit 0x40000000 or the argument is set, updates flags17C and spawns
 * objects 0x160 and 0x161 at the entity.
 */
void fn_80015054(GameEntity* entity, int a) {
    GameVec3 position;
    GameWorldObject* object;
    int type;
    f32 scale;

    if (entity->state94 == 0xB) {
        scale = 1.2f;
    } else {
        scale = 1.0f;
    }
    type = 0xC6;
    if ((lbl_803381B0->flagsAA4 & 0x40000000) || a != 0) {
        entity->flags17C |= 0x80000;
        entity->flags17C &= ~0x08000000;
    }
    if (entity->valueFAC < (s16)entity->maxFAE / 4 * 3) {
        type = 0xC7;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) || a != 0) {
            entity->flags17C |= 0x40000;
            entity->flags17C &= ~0x04000000;
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 120.0f;
            if (entity->transform.rotation.y >= 1.5707964f) {
                position.z = entity->transform.position.z + 90.0f;
            } else {
                position.z = entity->transform.position.z - 90.0f;
            }
            object = fn_800C513C(0x160, 0, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->position90.z = scale * 1.5f;
            }
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 40.0f;
            position.z = entity->transform.position.z;
            object = fn_800C513C(0x161, 0, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->position90.z = scale * 2.0f;
            }
        }
    }
    if (entity->valueFAC < (s16)entity->maxFAE / 4 * 2) {
        type = 0xC9;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) || a != 0) {
            entity->flags17C |= 0x230000;
            entity->flags17C &= ~0x80000000;
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 120.0f;
            if (entity->transform.rotation.y >= 1.5707964f) {
                position.z = entity->transform.position.z + 90.0f;
            } else {
                position.z = entity->transform.position.z - 90.0f;
            }
            object = fn_800C513C(0x160, 0, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->position90.z = scale * 2.5f;
            }
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 40.0f;
            position.z = entity->transform.position.z;
            object = fn_800C513C(0x161, 0, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->position90.z = scale * 4.0f;
            }
        }
    }
    if (entity->valueFAC < (s16)entity->maxFAE / 4) {
        type = 0xC8;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) || a != 0) {
            entity->flags17C |= 0x100000;
            entity->flags17C &= ~0x40000000;
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 120.0f;
            if (entity->transform.rotation.y >= 1.5707964f) {
                position.z = entity->transform.position.z + 90.0f;
            } else {
                position.z = entity->transform.position.z - 90.0f;
            }
            object = fn_800C513C(0x160, 0, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->position90.z = scale * 2.5f;
            }
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 40.0f;
            position.z = entity->transform.position.z;
            object = fn_800C513C(0x161, 0, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                object->group24C = entity->group794;
                object->flagsD0 |= 0x2000;
                if (entity->transform.rotation.y < 1.5707964f) {
                    object->flagsD0 |= 4;
                }
                object->position90.z = scale * 6.0f;
            }
        }
    }
    if (fn_8019D630() & 1) {
        fn_80014EF8(entity, type);
    }
    if ((lbl_803381B0->flagsAA4 & 0x40000000) || a != 0) {
        if (entity->valueFAC < (s16)entity->maxFAE / 4) {
            fn_80129D10(0, 0x55);
        } else if (entity->valueFAC < (s16)entity->maxFAE / 4 * 2) {
            fn_80129D10(0, 0x54);
        }
    }
}

/* Chance threshold (out of 999) by hundreds of the entity's counter at 0xFB4 */
static inline u16 limitFor(u32 level) {
    if (level > 6) {
        return 10000;
    }
    return lbl_80214920[level];
}

/* 1 when b's height is within range of a's */
static inline int inRangeY(GameEntity* a, GameEntity* b, f32 range) {
    int result = 1;

    if (a->transform.position.y - range > b->transform.position.y) {
        result = 0;
    }
    if (a->transform.position.y + range < b->transform.position.y) {
        result = 0;
    }
    return result;
}

/*
 * State handler driven by state92, probably an enemy's hit reaction. State 0 picks an animation by
 * value105A, target820 and facing, plays a sound and may go to state 2; states 1/2 wait for the
 * animation and choose what follows;
 * states 3/4 are a variant that spawns object 0x107 first.
 */
void fn_8001560C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    GameWorldObject* object;
    int anim;
    f32 dz;

    switch (entity->state92) {
    case 0:
        entity->count7D4 = 1;
        if (entity->flags7A8 & 0x200) {
            fn_80012538(entity);
        }
        fn_80015054(entity, 0);
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        if (entity->state1041 == 2) {
            fn_800A26D0(entity);
        }
        if (entity->timer7DC <= 0.0f) {
            if (entity->state94 == 8 || entity->state94 == 0x81) {
                entity->countFB4 += fn_800A28E8(300);
            } else {
                entity->countFB4 += fn_800A28E8(150);
            }
        } else {
            fn_800FA450(player, 1);
        }
        if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
            if (EXTRA(entity)->value105A == 0) {
                anim = 0x1D;
            } else {
                anim = 0x1E;
            }
        } else if (EXTRA(entity)->value105A == 0) {
            if (entity->transform.rotation.y <= 1.5707964f) {
                entity->transform.rotation.y = 0.0f;
                if (entity->target820.z > entity->transform.position.z) {
                    anim = 0x19;
                } else {
                    anim = 0x1A;
                }
            } else {
                entity->transform.rotation.y = 3.1415927f;
                if (entity->target820.z > entity->transform.position.z) {
                    anim = 0x1A;
                } else {
                    anim = 0x19;
                }
            }
        } else {
            if (entity->transform.rotation.y <= 1.5707964f) {
                entity->transform.rotation.y = 0.0f;
                if (entity->target820.z > entity->transform.position.z) {
                    anim = 0x1B;
                } else {
                    anim = 0x1C;
                }
            } else {
                entity->transform.rotation.y = 3.1415927f;
                if (entity->target820.z > entity->transform.position.z) {
                    anim = 0x1C;
                } else {
                    anim = 0x1B;
                }
            }
        }
        if (entity->state94 == 0x14) {
            fn_800E348C(entity, 0x86, 0, 0x10, 0);
            if (entity->target820.z > entity->transform.position.z) {
                entity->transform.rotation.y = 0.0f;
            } else {
                entity->transform.rotation.y = 3.1415927f;
            }
            fn_80129E1C(entity, 0x37, 0);
        } else {
            fn_800E348C(entity, anim, 0, 0x10, 0);
            if (entity->state94 == 8 || entity->state94 == 0x81) {
                if (fn_8019D630() & 1) {
                    fn_80129E1C(entity, 0x14, 0);
                } else {
                    fn_80129E1C(entity, 0x1D, 0);
                }
            } else if ((fn_8019D630() & 3) > 1) {
                fn_80129E1C(entity, 3, 0);
            }
        }
        entity->state830 = 0;
        entity->flags8C |= 0x8000;
        EXTRA(entity)->value7D8++;
        if (entity->state94 == 0x14 && EXTRA(entity)->value1056 >= 300) {
            EXTRA(entity)->value1056 -= 300;
            EXTRA(entity)->value7D9 = (EXTRA(entity)->value7D9 + 1) & 1;
            entity->value7DA++;
        }
        entity->state92++;
        if (entity->state94 != 0x4C && entity->state94 != 0x14) {
            if ((u32)(fn_8019D6A4() * 999.0f) <= limitFor((s16)(entity->countFB4 / 100))) {
                if (inRangeY(player, entity, 100.5f)) {
                    entity->state92 = 2;
                }
            }
        }
        if (entity->timer7DC <= 0.0f) {
            if (entity->state94 == 8) {
                fn_800A23F8(entity, fn_80012E44, 12000, 500, 3.0f);
            } else if (entity->state94 == 0xF || entity->state94 == 0x81) {
                if (entity->value7CC >= 2.0f) {
                    entity->state92 = 2;
                } else if (EXTRA(entity)->value7D8 > 2) {
                    EXTRA(entity)->value7D8 = 0;
                    fn_800FE8C0(entity, 1, 0x17);
                }
            } else if (entity->state94 == 0x4C) {
                fn_800A23F8(entity, fn_80012E44, 12000, 20000, 3.0f);
                if (entity->flag7D5 != 0) {
                    if (EXTRA(entity)->value7D8 > 3) {
                        EXTRA(entity)->value7D8 = 0;
                        entity->flag7D5 = 0;
                        fn_800FE8C0(entity, 1, 0x17);
                    }
                } else {
                    fn_800FE8C0(entity, 1, 0x23);
                }
            } else if (entity->state94 == 0x14) {
                fn_800A23F8(entity, fn_80012E44, 12000, 2000, 3.0f);
                if (EXTRA(entity)->value7D8 > 3) {
                    /* the original compares signed here, so the switch is on an int */
                    switch ((int)(fn_8019D630() & 3)) {
                    case 0:
                        fn_80129E1C(entity, 0x3F, 0);
                        break;
                    default:
                    case 1:
                        fn_80129E1C(entity, 0x40, 0);
                        break;
                    case 2:
                    case 3:
                        fn_80129E1C(entity, 0x41, 0);
                        break;
                    }
                    EXTRA(entity)->value7D8 = 0;
                    entity->flag7D5 = 0;
                    if (entity->state95 == 0) {
                        fn_800FE8C0(entity, 1, 0x17);
                    } else {
                        fn_800FE8C0(entity, 1, 0x23);
                    }
                }
            } else if (entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3) {
                if (entity->state95 == 1) {
                    fn_800A23F8(entity, fn_80012E44, 12000, 500, 3.0f);
                } else if (entity->state95 == 2) {
                    fn_800A23F8(entity, fn_80012E44, 12000, (fn_8019D630() & 3) * 100 + 300, 3.0f);
                } else {
                    fn_800A23F8(entity, fn_80012E44, 12000, 30000, 3.0f);
                }
            } else {
                fn_800A23F8(entity, fn_80012E44, 12000, 20000, 3.0f);
            }
        }
    case 1:
    case 2:
        fn_800E9668(&entity->transform, &entity->offset268);
        if (fn_800E36CC(entity) == 0) {
            break;
        }
        if ((s16)entity->value1050 > 0) {
            entity->state830 = 0;
        }
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 3, 0);
        } else if (entity->timer7DC <= 0.0f) {
            if (entity->state92 == 2) {
                if (entity->state94 == 0xF) {
                    entity->value7CC = 0.0f;
                    fn_800FE8D8(entity, 1, 1, 1, 0);
                    if (fn_800E95A8(&entity->transform, &player->transform) != 0) {
                        dz = entity->transform.position.z - player->transform.position.z;
                        if (dz < 0.0f) {
                            dz = -dz;
                        }
                        if (dz < 150.0) {
                            if (player->transform.position.z > entity->transform.position.z) {
                                entity->angle2EC = 0.0f;
                            } else {
                                entity->angle2EC = 3.1415927f;
                            }
                            fn_800FE8D8(entity, 1, 2, 2, fn_8019D630() & 3);
                        }
                    }
                } else {
                    fn_800133F8(entity, 0);
                }
            } else if (entity->state94 == 0x4C && entity->flag7D5 != 0) {
                fn_800FE8C0(entity, 1, 0x1E);
            } else if ((entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3 ||
                        entity->state94 == 9) &&
                       ((s32)entity->targetFA8 & 0xFFFF0000) == 0x01020000) {
                fn_800133F8(entity, 0);
            } else {
                fn_800FE8D8(entity, 1, 1, 1, 0);
            }
        } else {
            fn_800FE8C0(entity, 1, 7);
        }
        break;
    case 3:
        fn_800E348C(entity, 0x19, 0, 0x10, 0);
        if (entity->state94 == 0x14) {
            fn_80129E1C(entity, 0x37, 0);
        } else if ((fn_8019D630() & 3) > 1) {
            fn_80129E1C(entity, 3, 0);
        }
        entity->count7D4 = 1;
        object = fn_800C503C(0x107, 1, entity->value84, 4);
        if (object != NULL) {
            object->flagsD0 |= 0x2008;
            if (entity->transform.rotation.y >= 1.5707964f) {
                object->flagsD0 |= 4;
            }
            object->value238 = 10.0f;
            object->position90.z = 1.2f;
        }
        entity->state92++;
    case 4:
        fn_800E9668(&entity->transform, &entity->offset268);
        if (fn_800E36CC(entity) == 0) {
            break;
        }
        entity->state830 = 0;
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 3, 0);
        } else if (entity->timer7DC <= 0.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        } else {
            fn_800FE8C0(entity, 1, 7);
        }
        break;
    }
}
