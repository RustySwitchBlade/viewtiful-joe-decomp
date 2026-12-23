#include "game.h"
#include "game_entity.h"

/* The 0x38-byte table fn_800DD9A0 takes. */
typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u32 value2C;
    u32 value30;
    u32 value34;
} HitTable;

/* The object value304 points to; only the field set here is named. */
typedef struct {
    u8 pad0[0xC];
    void *linkC;
} LinkOwner;

/* Fields game.h and game_entity.h do not name. */
#define GAME_FLAGS_128 (*(u32 *)((u8 *)lbl_803381B0 + 0x128))
#define OWNER_304(e) (*(LinkOwner **)((u8 *)(e) + 0x304))

void fn_800DD9A0(GameEntity *, const void *);

/* Passes three tables to fn_800DD9A0 and sets up the entity's flags and counters. Bit 0x80 of state95 becomes bit
 * 0x40000000 of flagsA14. Then state95 is 1 if bit 0x8000 of Game+0x128 is set or the bytes at Game+0xC8C are 3, 4,
 * else 0; 1 also sets the sign bit of flagsA14, and with that bit offset268.z is 0 instead of 12.5. */
void fn_800B72E4(GameEntity *e)
{
    HitTable tables[3] = {
        { -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 30.0f, 120.0f, 0.0f }, 15, 0x0104FF00, 0x0A000000, 0 },
        { -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 100.0f, 100.0f, 0.0f }, 15, 0x0104FF00, 0x0A000000, 0 },
        { -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 180.0f, 50.0f, 0.0f }, 15, 0x0104FF00, 0x0A000000, 0 },
    };

    fn_800DD9A0(e, &tables[0]);
    fn_800DD9A0(e, &tables[1]);
    fn_800DD9A0(e, &tables[2]);
    e->flags8C |= 0x18000;
    e->valueFAC = 200;
    OWNER_304(e)->linkC = e->pad220;
    e->value1050 = 100;
    e->value1054 = 0;
    e->flags8C |= 0x10100000;
    e->state830 = 0xFF;
    e->flags7A8 |= 0x100;
    e->state1041 = 1;
    if (e->state95 & 0x80) {
        e->flagsA14 |= 0x40000000;
    }
    e->state95 &= 0x7F;
    if (GAME_FLAGS_128 & 0x8000) {
        e->state95 = 1;
    } else {
        e->state95 = 0;
    }
    if (lbl_803381B0->modeC8C == 3 && lbl_803381B0->padC8D[0] == 4) {
        e->state95 = 1;
    }
    switch (e->state95) {
    case 0:
        break;
    case 1:
        e->flagsA14 |= 0x80000000;
        break;
    }
    if ((s32)e->flagsA14 >= 0) {
        e->offset268.z = 12.5f;
    } else {
        e->offset268.z = 0.0f;
    }
    e->kind90 = 1;
}
