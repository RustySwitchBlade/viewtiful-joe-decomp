#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern u8 lbl_80215DD4[];
extern void (*lbl_802158F4[])(GameEntity* entity);
extern s8 lbl_80215914[];

void fn_800DD9A0(GameEntity* entity, const void* table);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
f32 fn_80032CF8(GameEntity* entity);
int fn_800E36CC(void* object);
void fn_80032CB8(GameEntity* entity);
f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800A1B68(GameEntity* entity);
void fn_8002DDA0(GameEntity* entity, int a, int b);
f32 fn_800E9F74(f32 value, int mode);
void fn_80032268(GameEntity* entity);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_80032060(GameEntity* entity, int mode);
int printf(const char* format, ...);
f32 fn_8019D6A4(void);
int fn_80032F30(GameEntity* entity);
int fn_800A1C74(GameEntity* entity, int id, u32 mask);
void fn_80030F5C(GameEntity* entity);

void fn_80031000(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800DD9A0(entity, lbl_80215DD4);
        fn_80129E1C(entity, (u8)(fn_8019D630() % 7) + 5, 0);
        if (!(entity->flags7A8 & 0x100)) {
            if (++entity->countFB4 > 5) {
                entity->countFB4 = 0;
                fn_800FE8C0(entity, 1, 0xE);
                break;
            }
        }
        fn_800E348C(entity, 0xE, 0, 0, 0);
        if (fn_80032CF8(entity) < 0.0f) {
            entity->transform.rotation.y = 3.1415927f;
        } else {
            entity->transform.rotation.y = 0.0f;
        }
        if (entity->value9E0 <= 0.0f) {
            entity->value9E0 = 20.0f;
        }
        entity->state92++;
    case 1:
        if ((entity->value9E0 -= step) <= 0.0f) {
            entity->state830 = 0xFF;
        }
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 0xE);
            fn_80032CB8(entity);
            entity->state830 = 0;
        }
        break;
    }
}

/* Backs away from the player: turn, retreat, then hand over to the next state */
void fn_800311A8(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800DD9A0(entity, lbl_80215DD4);
        fn_80129E1C(entity, (u8)(fn_8019D630() % 7) + 5, 0);
        if (!(entity->flags7A8 & 0x100)) {
            if (++entity->countFB4 > 2) {
                entity->countFB4 = 0;
                fn_800FE8C0(entity, 1, 0xE);
                break;
            }
        }
        fn_800E348C(entity, 0xE, 0, 0, 0);
        entity->angle2EC = fn_80032E28(entity);
        if (fn_80032CF8(entity) < 0.0f) {
            entity->transform.rotation.y = 3.1415927f;
        } else {
            entity->transform.rotation.y = 0.0f;
        }
        if (entity->value9E0 <= 0.0f) {
            entity->value9E0 = 20.0f;
        }
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->value9E0 -= frame) <= 0.0f) {
            fn_800FE808(entity, frame * -13.0f, entity->angle2EC);
            entity->state830 = 0xFF;
            entity->state92++;
        }
        if (fn_800E36CC(entity) != 0) {
            entity->timer7DC = 0.0f;
            fn_800A1B68(entity);
            entity->flags7A8 &= ~0x100;
            if (entity->state830 == 0xFF) {
                fn_8002DDA0(entity, 1, 2);
            } else {
                fn_8002DDA0(entity, 1, 0);
            }
            entity->state830 = 0;
        }
        break;
    case 2:
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, frame * -19.5f, entity->angle2EC);
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 0xE);
            fn_80032CB8(entity);
            entity->state830 = 0;
        }
        break;
    }
}

void fn_80031534(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800DD9A0(entity, lbl_80215DD4);
        fn_80129E1C(entity, (u8)(fn_8019D630() % 7) + 5, 0);
        fn_800E348C(entity, 0xE, 0, 0, 0);
        if (fn_80032CF8(entity) < 0.0f) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
        entity->state830 = 0xFF;
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, step * -19.5f, entity->angle2EC);
        if (fn_800E36CC(entity) != 0) {
            fn_8002DDA0(entity, 1, 0xA);
            entity->state830 = 0;
        }
        break;
    }
}

void fn_80031700(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->flags8C &= 0xFFFF6FFB;
        fn_80032CB8(entity);
        entity->flags7A8 |= 0x10;
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2)) <= 0.0f) {
            entity->valueA4 = 10.0f;
            entity->state92++;
        }
        break;
    case 11:
        entity->flags8C &= 0xFFFF6FFF;
        entity->flags7A8 |= 0x80000000;
        break;
    }
}

void fn_8003180C(GameEntity* entity) {
    lbl_802158F4[entity->state91](entity);
}

void fn_80031844(void) {
}

void fn_80031848(void* object) {
    fn_800E36CC(object);
}

void fn_80031868(GameEntity* entity, f32 elapsed) {
    f32 timer = entity->timer9D4 -= elapsed;

    if (timer <= 0.0f) {
        entity->timer9D4 = 0.0f;
        if (entity->flags9B6 & 1) {
            fn_80032268(entity);
        }
    } else if (timer < 333.333344f) {
        entity->flags9B6 |= 1;
    }
}

/* Spawns the two type-0x28D objects held at objectFE0/objectFE4 */
GameWorldObject* fn_800318D8(GameEntity* entity) {
    GameWorldObject* object;

    object = fn_800C503C(0x28D, 3, entity->value84, 3);
    if (object != NULL) {
        fn_800EA618(&object->unk258, entity, 3);
        object->flagsD0 |= 0x100000 | 0x80;
        object->position.y = 120.0f;
        object->position.z = -25.0f;
        object->vector74.x = -0.29670596f;
        object->vector74.y = 0.0f;
        object->valueFC = 256.0f;
        object->position90.z = 0.9f;
        entity->objectFE0 = object;
    }
    object = fn_800C503C(0x28D, 3, entity->value84, 3);
    if (object != NULL) {
        fn_800EA618(&object->unk258, entity, 3);
        object->flagsD0 |= 0x100000 | 0x80;
        object->position.y = 120.0f;
        object->position.z = -25.0f;
        object->vector74.x = 0.0f;
        object->vector74.y = 1.5707964f;
        object->valueFC = 256.0f;
        entity->objectFE4 = object;
    }
    entity->timer9D8 = 1.0f;
    fn_80032060(entity, 0);
    return object;
}

/* Picks the entity's next action from a level (0-3) and a step within it. Returns 0 when there is none.
   `case 10:` and `case 2:` beside their defaults are matching aids: they give the original's compare order. */
int fn_80031A20(GameEntity* entity) {
    f32 roll = fn_8019D6A4();
    f32 distance = ABS(fn_80032CF8(entity));
    int level;

    if (entity->transform.position.y < 550.0f) {
        fn_8002DDA0(entity, 1, 2);
        return 1;
    }
    lbl_803381B0->flagsA90 &= ~0x40000000;
    if ((entity->flags9B6 & 1) && (entity->flags9B6 & 2)) {
        level = 0;
    } else if (entity->flags9B6 & 0x10) {
        level = 3;
    } else if (entity->flags9B6 & 8) {
        level = 2;
    } else {
        level = 1;
    }
    if (entity->index9C0 != level) {
        entity->index9C0 = level;
        entity->count9C2 = 0;
    }
    printf("level:%d\n", level);
    switch (level) {
    case 0:
        switch (entity->count9C2) {
        case 0:
            if (entity->flags9B6 & 0x20) {
                fn_8002DDA0(entity, 1, 4);
                entity->count9C2++;
                return 1;
            }
            entity->count9C2++;
            /* fall through */
        case 1:
        case 3:
            if (fn_800A1C74(entity, 0x96, 1) == 0) {
                fn_8002DDA0(entity, 1, 4);
            } else if (distance > lbl_803381B0->period * 0.5f * 0.83) {
                fn_8002DDA0(entity, 1, 0xB);
            } else if (distance < lbl_803381B0->period * 0.5f * 0.16) {
                fn_8002DDA0(entity, 1, 8);
            } else {
                fn_8002DDA0(entity, 1, 0xD);
            }
            entity->count9C2++;
            return 1;
        case 2:
            if (fn_800A1C74(entity, 0x96, 1) == 0) {
                fn_8002DDA0(entity, 1, 4);
            } else if (distance > lbl_803381B0->period * 0.5f * 0.83) {
                fn_8002DDA0(entity, 1, 0xB);
            } else if (distance < lbl_803381B0->period * 0.5f * 0.16) {
                fn_8002DDA0(entity, 1, 8);
            } else {
                fn_8002DDA0(entity, 1, 0xF);
            }
            entity->count9C2++;
            return 1;
        case 4:
            if (fn_800A1C74(entity, 0x96, 1) == 0) {
                fn_8002DDA0(entity, 1, 4);
                entity->count9C2 = 0;
                return 1;
            }
            if (ABS(distance) > lbl_803381B0->period * 0.5f * 0.5) {
                fn_8002DDA0(entity, 1, 4);
            } else if (distance < lbl_803381B0->period * 0.5f * 0.16) {
                fn_8002DDA0(entity, 1, 8);
            } else if ((s8)lbl_803381B0->resetArea[0x11] <= 1) {
                fn_8002DDA0(entity, 1, 0xF);
            } else {
                fn_8002DDA0(entity, 1, 0x10);
            }
            entity->count9C2 = 0;
            return 1;
        }
        break;
    case 1:
        switch (entity->count9C2) {
        case 0:
            entity->index9C4 = entity->valueFAC;
            /* fall through */
        case 1: case 2: case 3: case 4: case 5:
        case 6: case 7: case 8: case 9:
            if (distance > lbl_803381B0->period * 0.5f * 0.83) {
                fn_8002DDA0(entity, 1, 0xB);
                entity->count9C2++;
                return 1;
            }
            if (lbl_802C6280.transform.position.y < 550.0f) {
                fn_8002DDA0(entity, 1, 2);
                entity->count9C2++;
                return 1;
            }
            if (entity->valueFAC < entity->index9C4 - 1) {
                entity->flags9B6 |= 8;
                fn_8002DDA0(entity, 1, 7);
                entity->count9C2++;
                return 1;
            }
            if (ABS(distance) < 200.0f) {
                if (fn_80032F30(entity) == 0) {
                    fn_8002DDA0(entity, 1, 9);
                } else if (roll >= 0.0f && roll < 0.5f) {
                    fn_8002DDA0(entity, 1, 5);
                } else {
                    fn_8002DDA0(entity, 1, 6);
                }
                entity->count9C2++;
            } else {
                fn_8002DDA0(entity, 1, 1);
            }
            return 1;
        case 10:
        default:
            entity->flags9B6 &= ~8;
            fn_8002DDA0(entity, 1, 2);
            entity->count9C2 = 0;
            return 1;
        }
        break;
    case 2:
        switch (entity->count9C2) {
        case 0:
        case 1:
            fn_8002DDA0(entity, 1, 7);
            entity->count9C2++;
            return 1;
        case 2:
        default:
            fn_8002DDA0(entity, 1, 2);
            entity->flags9B6 &= ~8;
            entity->count9C2 = 0;
            return 1;
        }
        break;
    case 3:
        fn_8002DDA0(entity, 1, 2);
        entity->flags9B6 &= ~0x18;
        entity->count9C2 = 0;
        return 1;
    }
    return 0;
}

void fn_80032020(GameEntity* entity) {
    fn_80031A20(entity);
}

void fn_80032040(GameEntity* entity) {
    fn_80031A20(entity);
}

/* Does nothing while bit 0x1 of flags9B6 is set (fn_80032268 clears it); otherwise sets it and spawns the
   type-0x11C parts listed in lbl_80215914 into links8B4. fn_800318D8 passes a mode
   that is not used. */
void fn_80032060(GameEntity* entity, int mode) {
    int i = 0;
    GameWorldObject* object;
    s8 part;

    if (entity->flags9B6 & 1) {
        return;
    }
    entity->flags9B6 |= 1;
    entity->value1050 = 60;
    entity->state1041 = 1;
    entity->state830 = 0xFF;
    fn_80030F5C(entity);
    while (!(lbl_80215914[i] & 0x80)) {
        part = lbl_80215914[i];
        object = fn_800C503C(0x11C, 4, entity->value84, part);
        if (object != NULL) {
            fn_800EA618(&object->unk258, entity, part);
            if (part == 1) {
                object->position90.z = 4.5f;
            } else if (part == 12) {
                object->position.y = 30.0f;
                object->position90.z = 4.5f;
            } else if (part == 4) {
                object->position.y = -50.0f;
                object->position90.z = 5.0f;
            } else if (part == 10 || part == 7) {
                object->position90.z = 2.5f;
            } else if (part == 11) {
                object->position.x = 30.0f;
                object->position90.z = 4.0f;
            } else if (part == 8) {
                object->position.x = -30.0f;
                object->position90.z = 4.0f;
            } else if (part == 17 || part == 14) {
                object->position90.z = 2.5f;
            } else if (part == 18 || part == 15) {
                object->position90.z = 2.0f;
            }
            object->valueB0 = 0.0f;
            entity->links8B4[i] = (GameEntity*)object;
        } else {
            entity->links8B4[i] = (GameEntity*)object;
        }
        i++;
    }
}
