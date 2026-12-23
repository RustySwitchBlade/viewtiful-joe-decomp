#include "game.h"

typedef struct Banner {
    u8 pad0[0x222];
    u16 type;
    u8 pad224[4];
    f32 value;
    u32 flags;
} Banner;

typedef struct StageWork {
    u8 pad0[0x574];
    u32 flags574;
    u8 pad578[0x52488 - 0x578];
    Banner *banner;
} StageWork;

#define WORK ((StageWork *)lbl_803381B0)

void fn_8019CAC0(Banner *banner);
Banner *fn_800C5228(s32 id, s32, GameVec3 *position, s32);

void fn_8018B3E4(s32 id, s32 value, s32 dx, s32 dy)
{
    GameVec3 position = {256.0f, 368.0f, 0.0f};
    Banner *banner;

    if (WORK->flags574 & 0x100000) {
        return;
    }
    position.x += dx;
    position.y += dy;
    fn_8019CAC0(WORK->banner);
    banner = fn_800C5228(id, 0, &position, 3);
    if (banner != NULL) {
        banner->value = value;
        WORK->banner = banner;
        banner->flags |= 0x40000;
    }
}
