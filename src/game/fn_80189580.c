#include "game.h"

typedef struct StageCtl {
    u8 pad0[0x92];
    u8 state92;
    u8 state93;
    u8 pad94[0x198 - 0x94];
    s32 handle198; /* returned by fn_800E28FC */
} StageCtl;

/* A flag word game_entity.h does not name. */
typedef struct EntityFlags {
    u8 pad0[0x2C4];
    u32 flags2C4;
} EntityFlags;
#define ENTITY_FLAGS(p) ((EntityFlags *)(p))

/* Fields of Game this function uses. game.h names the first word of bitsC5C flagsC5C, and stageC8C modeC8C. */
typedef struct GameWords {
    EntityFlags *entity0;
    u8 pad4[0xC5C - 0x4];
    u32 bitsC5C[12];
    s8 stageC8C;
    s8 areaC8D;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_8009F65C(s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F844(s32);
GameEntity *fn_8009F8A4(s32, s32);
void fn_8009FC80(void);
void fn_8009FEC0(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8018B6EC(GameEntity *, s32);
void fn_8019CF9C(void *);

/* Two sequences run side by side, stepped by state93 (0 to 1) and state92 (0 to 4). Step 1 of the second spawns an
   entity at positions[index]; step 2 sets bit `bit` of bitsC5C unless it is -1. */
void fn_80189580(StageCtl *e, s32 bit, s32 index) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 positions[3] = {
        { 0.0f, 56.0f, 6480.0f },
        { 0.0f, -198.0f, 6900.0f },
        { 0.0f, 10.0f, 8300.0f },
    };
    f32 angles[3] = { 3.1415927f, 0.0f, 0.0f };
    GameEntity *spawned;
    s32 side = 0;

    switch (e->state93) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        e->state93++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 1, 5);
            e->state93++;
        }
        break;
    }

    switch (e->state92) {
    case 0:
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA8C |= 0x2000000;
        fn_8009FEC0(6, 3, 6);
        e->handle198 = fn_800E28FC(0x4000000, 0, 0xFF, 0x1E, 0);
        ENTITY_FLAGS(player)->flags2C4 |= 0x40000;
        GAME_WORDS->entity0->flags2C4 |= 0x40000;
        e->state92++;
        break;
    case 1:
        if (fn_800E2A20(e->handle198) != 0) {
            fn_8009F65C(1);
            fn_800E2A5C(e->handle198);
            lbl_803381B0->flagsA80 |= 0x8000;
            spawned = fn_8009F3C4(-1, 0x8006B707, 6, index, 0xFF, angles[index], positions[index].x,
                                  positions[index].y, positions[index].z, 0x100211, 0xFF, 0);
            if (spawned != 0) {
                fn_8018B6EC(spawned, 0);
            }
            e->state92++;
        }
        break;
    case 2:
        spawned = fn_8009F844(6);
        if (spawned != 0 && !(spawned->flags790 & 0x10)) {
            if (bit != -1) {
                GAME_WORDS->bitsC5C[bit >> 5] |= 0x80000000 >> (bit & 31);
            }
            lbl_803381B0->flagsA80 &= ~0x8000;
            lbl_803381B0->flagsA80 &= ~0x80000;
            e->handle198 = fn_800E28FC(0x4000000, 0xFF, 0, 0x1E, 0);
            fn_8009FC80();
            e->state92++;
        }
        break;
    case 3:
        fn_8018A744(e, 0);
        ENTITY_FLAGS(player)->flags2C4 |= 0x40000;
        GAME_WORDS->entity0->flags2C4 |= 0x40000;
        e->state92++;
        break;
    case 4:
        if (fn_800E2A20(e->handle198) != 0) {
            if (GAME_WORDS->stageC8C == 0 && GAME_WORDS->areaC8D == 0) {
                side = 0;
            }
            if (GAME_WORDS->stageC8C == 0 && GAME_WORDS->areaC8D == 1) {
                side = 1;
            }
            if (GAME_WORDS->stageC8C == 1 && GAME_WORDS->areaC8D == 0) {
                side = 2;
            }
            spawned = fn_8009F8A4(6, side);
            if (spawned != 0) {
                ENTITY_FLAGS(spawned)->flags2C4 &= ~0x40000;
                spawned->flags8C &= ~0x80000000;
            }
            ENTITY_FLAGS(player)->flags2C4 &= ~0x40000;
            GAME_WORDS->entity0->flags2C4 &= ~0x40000;
            fn_800E2A5C(e->handle198);
            fn_8019CF9C(e);
        }
        break;
    }
}
