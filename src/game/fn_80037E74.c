#include "game.h"
#include "game_entity.h"

f32 fn_8019D6A4(void);
u32 fn_8019D630(void);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80036EBC(GameEntity* entity);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_80015054(GameEntity* entity, int a);
void* fn_80129D10(int a, int b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);

/*
 * State handler on state92. State 0 starts animation 0xA; once count9BC reaches its threshold it sets bits in
 * flagsA14 chosen by combo9BE and calls fn_800FE8C0(1, 0xE); otherwise it adds to countFB4 and acts on its limit,
 * or plays a sound and goes on to state 1.
 */
void fn_80037E74(GameEntity* entity) {
    int threshold = 2;
    int mult = 1;
    u8 step = entity->state92;
    u32 game;
    u32 voice;

    switch (step) {
    case 0:
        fn_800A42C4(entity, 0xA, 0, 0x10, 0);
        entity->state830 = step;
        if (entity->flags7A8 & 0x200) {
            fn_80036EBC(entity);
        }
        if (entity->state94 == 6) {
            if (entity->state95 != 0 && (entity->flagsA14 & 0x4000)) {
                mult = 2;
            }
            game = lbl_803381B0->flagsAA4;
            if (game & 0x40000000) {
                threshold = 2;
            }
            if (game & 0x08000000) {
                threshold = 10;
            }
            if (game & 0x01000000) {
                threshold = 5;
            }
            if (entity->count9BC >= threshold * mult) {
                switch (entity->state95) {
                case 0:
                    switch (entity->combo9BE) {
                    case 0:
                        entity->flagsA14 |= 0x02000000;
                        break;
                    case 1:
                        entity->flagsA14 |= 0x01200000;
                        break;
                    case 2:
                        entity->combo9BE = -1;
                        entity->flagsA14 |= 0x00800000;
                        break;
                    }
                    break;
                case 1:
                    switch (entity->combo9BE) {
                    case 0:
                        entity->flagsA14 |= 0x02200000;
                        break;
                    case 1:
                        entity->flagsA14 |= 0x01200000;
                        break;
                    case 2:
                        entity->flagsA14 |= 0x02200000;
                        break;
                    case 3:
                        entity->combo9BE = -1;
                        entity->flagsA14 |= 0x00400000;
                        break;
                    }
                    /* fall through */
                default:
                    switch (entity->combo9BE) {
                    case 0:
                        entity->flagsA14 |= 0x02200000;
                        break;
                    case 1:
                        entity->flagsA14 |= 0x00400000;
                        break;
                    case 2:
                        entity->flagsA14 |= 0x01200000;
                        break;
                    case 3:
                        entity->combo9BE = -1;
                        entity->flagsA14 |= 0x00400000;
                        break;
                    }
                    break;
                }
                entity->combo9BE++;
                fn_800FE8C0(entity, 1, 0xE);
                break;
            }
        } else {
            threshold = 3;
            game = lbl_803381B0->flagsAA4;
            if (game & 0x40000000) {
                threshold = 2;
            }
            if (game & 0x08000000) {
                threshold = 8;
            }
            if (game & 0x01000000) {
                threshold = 5;
            }
            if (entity->flagsA14 & 0x4000) {
                mult = 2;
            }
            if (entity->count9BC >= threshold * mult) {
                switch (entity->combo9BE) {
                case 0:
                    entity->flagsA14 |= 0x02200000;
                    break;
                case 1:
                    entity->flagsA14 |= 0x01200000;
                    break;
                case 2:
                    entity->flagsA14 |= 0x02200000;
                    break;
                case 3:
                    entity->flagsA14 |= 0x00400000;
                    entity->combo9BE = -1;
                    break;
                }
                entity->combo9BE++;
                fn_800FE8C0(entity, 1, 0xE);
                break;
            }
        }
        if (entity->state94 == 0xC) {
            fn_80015054(entity, 0);
        }
        if (!(entity->flagsA14 & 0x4000)) {
            game = lbl_803381B0->flagsAA4;
            if (game & 0x40000000) {
                entity->countFB4 += 150;
            } else if (game & 0x08000000) {
                entity->countFB4 += 30;
            } else {
                entity->countFB4 += 60;
            }
            if (entity->countFB4 >= mult * 300) {
                entity->countFB4 = 0;
                if (entity->state94 == 6) {
                    entity->timer9D8 = 0.0f;
                    if (entity->state95 == 0) {
                        switch (entity->index9B8) {
                        case 0:
                            fn_800FE8C0(entity, 1, 7);
                            break;
                        case 1:
                            fn_800FE8C0(entity, 1, 6);
                            break;
                        case 2:
                            fn_800FE8C0(entity, 1, 0xA);
                            break;
                        }
                        if (++entity->index9B8 > 3) {
                            entity->index9B8 = 0;
                        }
                    } else {
                        switch (entity->index9B8) {
                        case 0:
                            fn_800FE8C0(entity, 1, 0xA);
                            break;
                        case 1:
                            entity->flagsA14 |= 0x02200000;
                            break;
                        case 2:
                            fn_800FE8D8(entity, 1, 0xA, 0, 1);
                            break;
                        }
                        if (++entity->index9B8 > 3) {
                            entity->index9B8 = 0;
                        }
                    }
                    break;
                }
            }
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x12, 1);
        } else {
            voice = fn_8019D630() & 3;
            if (voice == 0) {
                fn_80129E1C(entity, 0xC, 1);
            } else if (voice == 1) {
                fn_80129E1C(entity, 0xD, 1);
            } else if (voice == 2) {
                fn_80129E1C(entity, 0xE, 1);
            } else if (voice == 3) {
                fn_80129E1C(entity, 0xF, 1);
            }
        }
        entity->state92++;
        /* fall through */
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->valueFAC <= 0) {
                fn_800FE8C0(entity, 3, 0);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}

/* Knocked into the air: arc, land, a random wait, then get up */
void fn_800383A8(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    int step = entity->state92;
    u32 voice;

    switch ((u8)step) {
    case 0:
        if ((*(u32*)((u8*)entity + 0xB30) & 0xFFFF0000) == 0x02010000) {
            fn_800FE8C0(entity, 1, 0xE);
            return;
        }
        if (entity->flags7A8 & 0x200) {
            fn_80036EBC(entity);
        }
        if (entity->state94 == 6 && entity->state95 != 0) {
            f32 roll = fn_8019D6A4();
            if (roll <= 0.2f) {
                fn_800FE8C0(entity, 1, 0xB);
            } else if (roll <= 0.8f) {
                fn_800FE8C0(entity, 1, 0xE);
            }
            if (entity->kind90 != 2) {
                return;
            }
        }
        fn_800A42C4(entity, 0xB, 0xA, 0x10, 0);
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x12, 1);
        } else {
            voice = fn_8019D630() & 3;
            if (voice == 0) {
                fn_80129E1C(entity, 0xC, 1);
            } else if (voice == 1) {
                fn_80129E1C(entity, 0xD, 1);
            } else if (voice == 2) {
                fn_80129E1C(entity, 0xE, 1);
            } else if (voice == 3) {
                fn_80129E1C(entity, 0xF, 1);
            }
        }
        entity->state830 = 0;
        if (entity->state94 == 0xC) {
            fn_80015054(entity, 0);
        }
        entity->value7EC = 15.6f;
        entity->speed7F0 = -0.2f;
        entity->state7E7 = 2;
        entity->flags7E8 = 0x80000100;
        entity->state92++;
        break;
    case 1:
        if (entity->value7EC <= frame * 2.0f) {
            entity->state92 = step + 1;
        }
        fn_800E36CC(entity);
        break;
    case 2:
        if (entity->value7EC <= 0.0f) {
            entity->state92 = step + 1;
        }
        break;
    case 3:
        fn_800A42C4(entity, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            fn_80129D10(0, 0x4B);
            fn_800A42C4(entity, 0x38, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 4:
        if (fn_800E36CC(entity) != 0) {
            entity->timerAC = (int)(fn_8019D630() & 7);
            fn_800A42C4(entity, 0x3A, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 5:
        fn_800E36CC(entity);
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - frame, 2)) <= 0.0f) {
            fn_800A42C4(entity, 0x39, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 6:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->valueFAC <= 0) {
                fn_800FE8C0(entity, 3, 0);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
    entity->value7EC += frame * 1.4f;
    fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
}

/* Thrown-down sequence: fly, land, bounce, get up */
void fn_80038790(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    f32 roll = fn_8019D6A4();
    int step = entity->state92;

    switch ((u8)step) {
    case 0:
        if (roll <= 0.5f) {
            if (entity->state95 != 0) {
                entity->flagsA14 |= 0x02000000;
            }
            entity->flagsA14 |= 0x200000;
            fn_800FE8C0(entity, 1, 0xE);
        }
        if (roll <= 1.0f) {
            fn_800FE8C0(entity, 1, 0xA);
        }
        entity->timer9D8 = 0.0f;
        return;
    case 1:
        entity->value7EC = frame * 0.9f;
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
            entity->value7EC = frame * 1.8f;
        }
        break;
    case 2:
        if (entity->value7EC <= 0.0f) {
            entity->state92 = step + 1;
        }
        break;
    case 3:
        fn_800A42C4(entity, 0x38, 0x17, 0, 0x14);
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            fn_800A42C4(entity, 0x38, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 4:
        if (fn_800E36CC(entity) != 0) {
            entity->timerAC = (int)(fn_8019D630() & 7);
            fn_800A42C4(entity, 0x3A, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 5:
        fn_800E36CC(entity);
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - frame, 2)) <= 0.0f) {
            fn_800A42C4(entity, 0x39, 0, 0, 8);
            entity->state92++;
        }
        break;
    case 6:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->valueFAC <= 0) {
                fn_800FE8C0(entity, 3, 0);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
    entity->value7EC += frame * 1.4f;
    fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
}

/* Knocked back away from target820 unless already mid-combo, then lands and gets up */
void fn_80038A74(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    u32 voice;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x45, 0, 4, 1);
        if (entity->flags7A8 & 0x200) {
            fn_80036EBC(entity);
        }
        if (entity->count9BC > 1) {
            fn_800FE8C0(entity, 1, 0xE);
            entity->value7EC = 0.0f;
            entity->value7B4 = 0.0f;
            return;
        }
        if (entity->transform.position.z >= entity->target820.z) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
        entity->flags7E8 = 0x80000100;
        entity->value7EC = 13.0f;
        entity->flags7A8 |= 0x10;
        entity->speed7F0 = 0.0f;
        entity->state7E7 = 1;
        entity->value7B4 = -12.0f;
        entity->flagsA14 |= 0x4000;
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x15, 1);
        } else {
            voice = fn_8019D630() & 3;
            if (voice == 0) {
                fn_80129E1C(entity, 0xC, 1);
            } else if (voice == 1) {
                fn_80129E1C(entity, 0xD, 1);
            } else if (voice == 2) {
                fn_80129E1C(entity, 0xE, 1);
            } else if (voice == 3) {
                fn_80129E1C(entity, 0xF, 1);
            }
        }
        entity->state92++;
    case 1:
        entity->value7EC += frame * 0.9f;
        if (fn_800E36CC(entity) == 0) {
            break;
        }
        goto next;
    case 2:
        fn_800A42C4(entity, 0x46, 0, 4, 1);
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if (!(entity->transform.position.y <= entity->referenceY) || entity->state7E7 != 0) {
            break;
        }
        goto next;
    case 4:
        fn_80129E1C(entity, 0x36, 1);
        entity->flags7A8 &= ~0x10;
        fn_800A42C4(entity, 0x38, 0, 4, 1);
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->timerAC = (int)(fn_8019D630() & 7);
            entity->state92++;
        }
        break;
    case 6:
        fn_800E36CC(entity);
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - frame, 2)) <= 0.0f) {
            fn_800A42C4(entity, 0x39, 0, 0, 8);
            if (entity->state94 == 6) {
                fn_80129E1C(entity, 0x17, 1);
            }
        next:
            entity->state92++;
        }
        break;
    case 7:
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
    entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 1.2566371f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    if ((entity->value7B4 += frame * 0.2f) > 0.0f) {
        entity->value7B4 = 0.0f;
    }
    fn_800FE808(entity, entity->value7B4 * frame, entity->angle2EC);
}

/*
 * Nothing references these: the pools of two functions after fn_80038A74 that the original
 * linker stripped. Kept as raw words to preserve the .rodata layout.
 */
const u32 lbl_801F8EF8[28] __attribute__((section(".rodata"))) = {
    0x00000000, 0x40490FDB, 0x41A66666, 0xC1866666, 0x41A00000, 0x44000000, 0x3FE66666,
    0x41700000, 0x41000000, 0x40400000, 0x43300000, 0x80000000, 0x3FB33333, 0x3F333333,
    0x00000000, 0x40490FDB, 0xC1866666, 0x41A00000, 0x44000000, 0x3FE66666, 0x41700000,
    0x41000000, 0x40400000, 0x00000000, 0x43300000, 0x80000000, 0x3FB33333, 0x3F333333,
};
