#include "game.h"

/* The entity these functions run on: a state byte, countdowns and up to six spawned entities. */
typedef struct {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0x9E - 0x92];
    s16 count9E;
    u8 padA0[0xA4 - 0xA0];
    f32 timer;
    f32 timerA8;
    f32 valueAC;
    u8 padB0[0xD8 - 0xB0];
    GameEntity *spawnedD8[6];
    u8 padF0[0x198 - 0xF0];
    s32 value198;
    u8 pad19C[0x1A8 - 0x19C];
    s16 flag1A8;
} Sequence;

/* The block at 0x5E8 of an entity. */
typedef struct {
    u8 pad0[0x100];
    s16 value100;
} HitInfo;

/* Entity flags that game_entity.h does not name. */
typedef struct {
    u8 pad0[0x2C4];
    u32 flags2C4;
} EntityFlags;
#define FLAGS2C4(e) (((EntityFlags *)(e))->flags2C4)

/* The words of Game this file touches, by offset; game.h names most of them. */
typedef struct {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0xA74 - 0x161];
    u32 flagsA74;
    u32 flagsA78;
    u8 padA7C[0xA80 - 0xA7C];
    u32 flagsA80;
    u8 padA84[0xA8C - 0xA84];
    u32 flagsA8C;
    u8 padA90[0xAA4 - 0xA90];
    u32 flagsAA4;
    u8 padAA8[0x1BA8 - 0xAA8];
    f32 value1BA8;
    f32 value1BAC;
    u8 pad1BB0[0x1BB4 - 0x1BB0];
    f32 value1BB4;
    f32 value1BB8;
    f32 value1BBC;
    f32 value1BC0;
    u8 pad1BC4[0x1BC8 - 0x1BC4];
    f32 value1BC8;
    u8 pad1BCC[0x1BFC - 0x1BCC];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x52478 - 0x1C04];
    f32 value52478;
    u8 pad5247C[0x52484 - 0x5247C];
    f32 value52484;
} GameWords;
#define GAME ((GameWords *)lbl_803381B0)

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;
extern PadState lbl_8026E940;

void fn_8019A968(void);
void fn_8019A980(s32);
void fn_8019A63C(Sequence *, s32);
/* The float among the integers does not change the call, only the order its arguments are loaded in. */
GameEntity *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z,
                        int e, u8 f, u8 group);
GameEntity *fn_8009F844(s32);
void fn_800FE8C0(void *, s32, s32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800FC5E0(s32);
f32 fn_8019D6A4(void);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_8019BEFC(void);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(void *);

/* The last constant of fn_8019A63C, which loads it by name: this
   pool starts 4 mod 8 right after it, so it is defined here to keep the pool aligned as in the original. */
const f32 lbl_8020D628 __attribute__((section(".rodata"))) = 88.0f;

/* Runs one step of a six-state sequence on its first spawned entity and masks or replaces the
   controller input meanwhile. */
void fn_8019AB3C(Sequence *seq) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity = seq->spawnedD8[0];
    PadState *pad = &lbl_8026E940;

    fn_8019A980(0);
    if (!(GAME->flagsAA4 & 0x01C00000)) {
        GAME->value1BB4 = -100.0f;
        GAME->value1BA8 = -100.0f;
    } else {
        GAME->value1BB4 = -250.0f;
        GAME->value1BA8 = -250.0f;
    }

    switch (seq->state) {
    case 0:
        fn_8019A968();
        if (fn_800E2A20(seq->value198)) {
            GAME->flagsA80 |= 0x8000;
            fn_800E2A5C(seq->value198);
            GAME->flagsA8C |= 0x120000;
            seq->state++;
        }
        break;
    case 1:
        fn_8019A968();
        if (!(entity->flags790 & 0x10)) {
            GAME->flagsA80 &= ~0x1000;
            fn_800FE8C0(entity, 1, 0x1C);
            seq->state++;
        }
        break;
    case 2:
        entity->flags8C |= 0x18000;
        if (!(GAME->flagsAA4 & 0x01000000)) {
            entity->index9C = 0;
            entity->value9E = 0;
            entity->value1050 = 12000;
            entity->value1054 = 0;
            entity->state1041 = 1;
            entity->state830 = 0xFF;
            pad->held &= 0xC00A00;
            pad->pressed &= 0xC00A00;
        } else {
            if (seq->flag1A8 == 0) {
                seq->flag1A8 = 1;
                switch (GAME->value160) {
                case 0:
                    fn_80129D10(1, 0x25);
                    break;
                case 6:
                    fn_80129D10(1, 0x27);
                    break;
                case 7:
                    fn_80129D10(1, 0x28);
                    break;
                case 8:
                    fn_80129D10(1, 0x29);
                    break;
                }
            }
            if (player->kind90 == 1 && player->state91 == 0) {
                pad->held &= 0xC00A00;
                pad->pressed &= 0xC00A00;
            } else {
                pad->held &= 0x800;
                pad->pressed &= 0x800;
            }
        }
        if (GAME->flagsAA4 & 0x400000) {
            fn_8019CAC0(entity->objectFE8);
            fn_800FE8C0(entity, 1, 0x1C);
        }
        if (GAME->flagsAA4 & 0x800000) {
            fn_800FE8C0(entity, 2, 8);
        }
        fn_8019A63C(seq, 0);
        if (entity->kind90 == 3) {
            fn_8019A968();
            GAME->flagsA80 |= 0x800000;
            seq->state++;
        }
        break;
    case 3:
        fn_8019A968();
        if (++seq->count9E == 14 || seq->count9E == 10 || seq->count9E == 6 || seq->count9E == 2) {
            if (seq->count9E == 10) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (seq->count9E > 20) {
            GAME->flagsA80 &= ~0x800000;
            seq->count9E = 0;
            seq->state++;
        }
        break;
    case 4:
        fn_8019A968();
        if (++seq->count9E > 60) {
            seq->state++;
        }
        break;
    case 5:
        fn_8019A63C(seq, 0x80);
        pad->held &= 0x400000;
        pad->pressed &= 0x200;
        if (pad->held || pad->pressed) {
            pad->held = 0x400000;
            pad->pressed = 0x200;
            GAME->flagsA80 &= ~0x02000000;
            fn_800FE8C0(seq, 2, 0);
        }
        break;
    }
}

/* Runs one step of a five-state sequence that spawns two rows of three entities of type 0x6B707,
   moves the rows in opposite directions and masks or replaces the controller input meanwhile. */
void fn_8019AF30(Sequence *seq) {
    f32 offsetsZ[6] = { 420.0f, 450.0f, 400.0f, -390.0f, -420.0f, -370.0f };
    f32 heights[6] = { -50.0f, 40.0f, 135.0f, -30.0f, 40.0f, 135.0f };
    GameEntity *player = &lbl_802C6280;
    HitInfo *hit = (HitInfo *)((u8 *)player + 0x5E8);
    f32 angle = 3.1415927f;
    PadState *pad = &lbl_8026E940;
    GameEntity *entity;
    s16 i;

    fn_800FC5E0(0);
    fn_8019A980(1);
    if (!(GAME->flagsAA4 & 0x01C00000)) {
        GAME->value1BB4 = -200.0f;
        GAME->value1BA8 = -200.0f;
        GAME->value1BAC = -100.0f;
        GAME->value1BC8 = 0.0f;
    } else {
        GAME->value1BB4 = -300.0f;
        GAME->value1BB8 = -250.0f;
        GAME->value1BA8 = -300.0f;
        GAME->value1BAC = -250.0f;
        GAME->value1BC8 = 800.0f;
    }

    switch (seq->state) {
    case 0:
        fn_8019A968();
        for (i = 0; i < 6; i++) {
            if (i > 2) {
                angle = 0.0f;
            }
            seq->spawnedD8[i] = entity = fn_8009F3C4(-1, 0x6B707, 0x10, 0, angle, 0xFF, 0.0f, heights[i],
                                                     player->position184.z + offsetsZ[i], 0x502, 0xFF, 0);
            if (entity != NULL) {
                fn_800FE8C0(entity, 6, 0);
                fn_800E348C(entity, 1, (u32)(fn_8019D6A4() * 10.0f), 1, 0);
                entity->flags178 |= 0x10000;
                FLAGS2C4(entity) |= 0x40000;
                entity->flags8C |= 0x10000;
                entity->flags8C &= ~0x1000;
                if (entity->object774 != NULL) {
                    entity->object774->flagsD0 |= 0x1000;
                }
            }
        }
        seq->timerA8 = fn_8019D6A4() * 40.0f;
        seq->valueAC = fn_8019D6A4() * 60.0f;
        seq->state++;
        break;
    case 1:
        seq->timerA8 -= 1.0f;
        if (seq->timerA8 < 0.0f) {
            entity = fn_8009F844(0x10);
            if (entity != NULL) {
                fn_80129E1C(entity, 0, 0);
            }
            seq->timerA8 = fn_8019D6A4() * 40.0f;
        }
        fn_8019A968();
        for (i = 0; i < 3; i++) {
            entity = seq->spawnedD8[i];
            entity->position184.z -= 4.0f;
            if (entity->position184.z - player->position184.z < 120.0f) {
                seq->state++;
            }
            entity = seq->spawnedD8[i + 3];
            entity->position184.z += 4.0f;
        }
        GAME->flagsA80 &= ~0x1000;
        break;
    case 2:
        fn_8019A63C(seq, 1);
        seq->timerA8 -= 1.0f;
        if (seq->timerA8 < 0.0f) {
            entity = fn_8009F844(0x10);
            if (entity != NULL) {
                fn_80129E1C(entity, 0, 0);
            }
            seq->timerA8 = fn_8019D6A4() * 40.0f;
        }
        if (GAME->flagsAA4 & 0x01000000) {
            pad->held &= 0xC00600;
            pad->pressed &= 0xC00600;
            if (pad->pressed & 0x400) {
                pad->held = 0x400;
                pad->pressed = 0x400;
                seq->state++;
                GAME->value52478 = 0.2f;
            }
        } else {
            pad->held &= 0xC00200;
            pad->pressed &= 0xC00200;
        }
        break;
    case 3:
        fn_8019A968();
        fn_8019BEFC();
        entity = seq->spawnedD8[5];
        if (entity != NULL && entity->state94 == 0x10 && entity->kind90 != 6) {
            entity = seq->spawnedD8[2];
            if (entity != NULL && entity->state94 == 0x10 && (entity->flags8C & 1)) {
                entity->flags7A8 &= ~0x10;
            }
            entity = seq->spawnedD8[3];
            if (entity != NULL && entity->state94 == 0x10 && (entity->flags8C & 1)) {
                entity->flags7A8 &= ~0x10;
            }
        }
        if (hit->value100 > 0) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            seq->timer = 5.0f;
        }
        seq->timer -= 1.0f;
        if (seq->timer > 0.0f) {
            GAME->flagsA80 |= 0x02000000;
        } else {
            GAME->flagsA80 &= ~0x02000000;
        }
        if (fn_8009F844(0x10) == NULL || player->state91 != 0x18) {
            seq->state++;
        }
        break;
    case 4:
        fn_8019BEFC();
        fn_8019A63C(seq, 0x80);
        pad->held &= 0x400000;
        pad->pressed &= 0x200;
        if (pad->held || pad->pressed) {
            GAME->flagsA74 &= ~0x02000000;
            pad->held = 0x400000;
            pad->pressed = 0x200;
            GAME->value1BC8 = 0.0f;
            GAME->flagsA80 &= ~0x02000000;
            fn_800FE8C0(seq, 4, 0);
        }
        break;
    }
}

/* Runs one step of an eleven-state sequence that spawns, moves and waits on entities of type
   0x6B707 and masks or replaces the controller input meanwhile. */
void fn_8019B58C(Sequence *seq) {
    f32 step = GAME->value52484;
    f32 offsets[4] = { -100.0f, -170.0f, 100.0f, 170.0f };
    GameEntity *player = &lbl_802C6280;
    HitInfo *hit = (HitInfo *)((u8 *)player + 0x5E8);
    PadState *pad = &lbl_8026E940;
    GameEntity *entity;
    f32 angle = 0.0f; /* set again before each use; this 0.0f comes first in the constant pool */
    s16 i;

    fn_8019A980(2);
    if (seq->state <= 5) {
        if (!(GAME->flagsAA4 & 0x01C00000)) {
            GAME->value1BB4 = -100.0f;
            GAME->value1BB8 = -110.0f;
            GAME->value1BA8 = -100.0f;
            GAME->value1BAC = -110.0f;
        } else {
            GAME->value1BB4 = -250.0f;
            GAME->value1BB8 = -250.0f;
            GAME->value1BA8 = -250.0f;
            GAME->value1BAC = -250.0f;
        }
    } else {
        if (!(GAME->flagsAA4 & 0x01C00000)) {
            GAME->value1BB4 = -100.0f;
            GAME->value1BA8 = -170.0f;
            GAME->value1BAC = -100.0f;
            GAME->value1BBC = -0.4f;
            GAME->value1BC0 = -0.3f;
            GAME->value1BC8 = 200.0f;
        } else {
            GAME->value1BB4 = -100.0f;
            GAME->value1BA8 = -220.0f;
            GAME->value1BAC = -300.0f;
            GAME->value1BBC = -1.0f;
            GAME->value1BC0 = -0.3f;
            GAME->value1BC8 = 500.0f;
        }
    }

    switch (seq->state) {
    case 0:
        fn_8019A968();
        entity = fn_8009F3C4(-1, 0x6B707, 9, 2, 3.1415927f, 0xFF, 0.0f, 230.0f,
                             player->position184.z + 300.0f, 0x502, player->value831, 0);
        if (entity != NULL) {
            fn_800FE8C0(entity, 6, 0);
            fn_800E348C(entity, 0x59, 0, 1, 0);
            FLAGS2C4(entity) |= 0x40000;
            if (entity->object774 != NULL) {
                entity->object774->flagsD0 |= 0x1000;
            }
            seq->state++;
        }
        break;
    case 1: {
        f32 distance;

        fn_8019A968();
        entity = fn_8009F844(9);
        if (entity != NULL) {
            entity->value7EC += step * 1.8f;
            entity->position184.z -= 4.5;
        }
        distance = player->position184.z - entity->position184.z;
        if ((distance < 0.0f ? -distance : distance) < 30.0f) {
            fn_800E348C(entity, 0x58, 0, 1, 6);
            seq->state++;
        }
        break;
    }
    case 2:
        fn_8019A63C(seq, 2);
        entity = fn_8009F844(9);
        if (entity != NULL) {
            if (GAME->flagsAA4 & 0x01000000) {
                pad->held &= 0xC00300;
                pad->pressed &= 0xC00300;
                if (pad->pressed & 0x100) {
                    pad->held = 0x100;
                    pad->pressed = 0x100;
                    entity->flags178 |= 0x10000;
                    seq->state++;
                    GAME->flagsA78 |= 0x08000000;
                    GAME->value1BFC = 0.5f;
                    GAME->value1C00 = 0.5f;
                    GAME->value52478 = 0.2f;
                    entity->position184.y = 350.0f;
                }
            } else {
                pad->held &= 0xC00200;
                pad->pressed &= 0xC00200;
                entity->flags178 &= ~0x10000;
            }
            entity->value7EC += step * 1.8f;
        }
        break;
    case 3:
        fn_8019A968();
        fn_8009F844(9);
        if (hit->value100 > 0) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            seq->timer = 70.0f;
            seq->state++;
        }
        GAME->value1BB4 = 120.0f;
        GAME->value1BA8 = 120.0f;
        GAME->value1BBC = 2.0f;
        GAME->value1BC8 = 500.0f;
        break;
    case 4:
        fn_8019A968();
        entity = fn_8009F844(9);
        if (entity != NULL) {
            entity->value7EC += step * 1.8f;
        }
        GAME->value1BB4 = 120.0f;
        GAME->value1BA8 = 120.0f;
        GAME->value1BBC = 2.0f;
        GAME->value1BC8 = 500.0f;
        seq->timer -= 1.0f;
        if (seq->timer < 0.0f) {
            GAME->flagsA80 &= ~0x00800000;
            entity = fn_8009F844(9);
            if (entity != NULL) {
                fn_800FE8C0(entity, 2, 3);
            }
            seq->timer = 30.0f;
            seq->state++;
        }
        break;
    case 5:
        seq->timer -= 1.0f;
        if (seq->timer < 0.0f) {
            GAME->value52478 = 1.0f;
            GAME->flagsA80 &= ~0x02000000;
        }
        fn_8019A968();
        if (player->state91 != 0xD || player->state92 > 6) {
            GAME->flagsA80 |= 0x02000000;
            entity = fn_8009F844(9);
            if (entity != NULL) {
                entity->flags7A8 |= 0x80000000;
            }
            seq->state++;
        }
        break;
    case 6:
        fn_8019A63C(seq, 0x80);
        pad->held &= 0x400000;
        pad->pressed &= 0x200;
        if (pad->held || pad->pressed) {
            pad->held = 0x400000;
            pad->pressed = 0x200;
            GAME->value1BB4 = 0.0f;
            GAME->value1BB8 = 0.0f;
            GAME->value1BA8 = 0.0f;
            GAME->value1BAC = 0.0f;
            GAME->value1BBC = 0.0f;
            GAME->value1BC8 = 0.0f;
            GAME->flagsA78 |= 0x08000000;
            GAME->value1BFC = 1.0f;
            GAME->value1C00 = 1.0f;
            pad->held = 0x400000;
            pad->pressed = 0x400000;
            seq->state++;
        }
        break;
    case 7:
        fn_8019A968();
        entity = fn_8009F3C4(-1, 0x6B707, 9, 0, 3.1415927f, 0xFF, 0.0f, 0.0f,
                             player->position184.z, 0x502, 0xFF, 0);
        if (entity != NULL) {
            entity->flags17C &= ~0x10000000;
            entity->flags17C |= 0x8000;
            entity->valueFAC = 30;
            entity->flags178 |= 0x10000;
            FLAGS2C4(entity) |= 0x40000;
            if (entity->object774 != NULL) {
                entity->object774->flagsD0 |= 0x1000;
            }
            fn_800FE8C0(entity, 6, 0);
            fn_800E348C(entity, 0x2D, 0, 1, 0);
        }
        for (i = 0; i < 4; i++) {
            if (i <= 1) {
                angle = 0.0f;
            } else {
                angle = 3.1415927f;
            }
            entity = fn_8009F3C4(-1, 0x6B707, 0, 0, angle, 0xFF, 0.0f, 0.0f,
                                 player->position184.z + offsets[i], 0x502, 1, 0);
            seq->spawnedD8[i] = entity;
            if (entity != NULL) {
                entity->flags178 |= 0x10000;
                FLAGS2C4(entity) |= 0x40000;
                if (entity->object774 != NULL) {
                    entity->object774->flagsD0 |= 0x1000;
                }
                fn_800FE8C0(entity, 6, 0);
                fn_800E348C(entity, 0, 0, 1, 0);
            }
        }
        GAME->flagsA78 |= 0x08000000;
        GAME->value1BFC = 0.5f;
        GAME->value1C00 = 0.5f;
        seq->state++;
        break;
    case 8:
        fn_8019A63C(seq, 3);
        pad->held &= 0x800200;
        pad->pressed &= 0x800200;
        if ((pad->held & 0x800000) || (pad->pressed & 0x200)) {
            pad->held = 0x800000;
            pad->pressed = 0;
            fn_800FE8C0(player, 1, 14);
            GAME->flagsA80 &= ~0x02000000;
            GAME->flagsA78 |= 0x08000000;
            GAME->value1BFC = 0.2f;
            GAME->value1C00 = 0.2f;
            GAME->value52478 = 0.33f;
            seq->state++;
        }
        break;
    case 9:
        fn_8019A968();
        if (fn_8009F844(9) == NULL) {
            pad->held = 0x400000;
            pad->pressed = 0x400000;
            seq->timer = 80.0f;
            seq->state++;
        }
        break;
    case 10:
        fn_8019A968();
        seq->timer -= 1.0f;
        if (seq->timer < 0.0f) {
            fn_800FE8C0(seq, 6, 0);
        }
        break;
    }
}
