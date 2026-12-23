#include "game.h"

/* One of the four 0x44-byte records at Game+0x1CBC. */
typedef struct Record44 {
    u32 flags;
    GameVec3 start4;
    GameVec3 end10;
    GameVec3 start1C;
    GameVec3 end28;
    f32 value34;
    f32 period38;
    f32 timer3C;
    f32 time40;
} Record44;

/* The Game fields this function uses. */
typedef struct Work {
    u8 pad0[0x19E8];
    GameVec3 position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;
    u8 pad1AC4[0x1CBC - 0x1AC4];
    Record44 records1CBC[4];
} Work;
#define WORK ((Work *)lbl_803381B0)

/* Starts the first of the four records whose flag bit 0 is clear, from the two positions and the arguments. Returns
   its index, or -1 if all four are in use. */
s32 fn_80005378(s32 period, s32 timer, f32 value34) {
    s16 i;

    for (i = 0; i <= 3; i++) {
        Record44 *record = &WORK->records1CBC[i];
        if (!(record->flags & 1)) {
            record->flags |= 1;
            record->start4 = WORK->position19E8;
            record->start1C = WORK->position1AB8;
            record->value34 = value34;
            record->period38 = period;
            record->timer3C = timer;
            record->time40 = period * 2;
            break;
        }
    }
    return i <= 3 ? i : -1;
}
