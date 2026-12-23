#include "game.h"

/* One file for both functions: fn_8018B2E8's pool holds a double, so its object is 8-aligned,
   and its .rodata (0x8020CD0C) can only start where fn_8018B200's 1.0f (0x8020CD08) does. */

typedef struct Banner {
    u8 pad0[0x222];
    u16 type;
    u8 pad224[4];
    f32 value;
    u32 flags;
} Banner;

typedef struct StageWork {
    u8 pad0[0x104];
    u32 flags104;
    u8 pad108[0x574 - 0x108];
    u32 flags574;
    u8 pad578[0xA70 - 0x578];
    u32 flagsA70;
    u8 padA74[0xA88 - 0xA74];
    u32 flagsA88;
    u32 flagsA8C;
    u8 padA90[0xA98 - 0xA90];
    u32 flagsA98;
    u8 padA9C[0x5244D - 0xA9C];
    u8 value5244D;
    u8 value5244E;
    u8 pad5244F[0x52478 - 0x5244F];
    f32 value52478;
    u8 pad5247C[0x52488 - 0x5247C];
    Banner *banner;
} StageWork;

#define WORK ((StageWork *)lbl_803381B0)

extern GameEntity lbl_802C6280;
extern u8 lbl_803381B8;
void fn_8019CAC0(Banner *banner);
Banner *fn_800C5228(s32 id, s32, GameVec3 *position, s32);

void fn_8018B200(void)
{
    GameEntity *player = &lbl_802C6280;
    u32 mode;

    WORK->flagsA88 = 0;
    mode = WORK->flagsA70 & 0x08010000;
    if (mode == 0x08000000) {
        WORK->flagsA98 &= ~0x01C00000;
        WORK->value52478 = 1.0f;
        if (!(WORK->flagsA8C & 0x20000)) {
            WORK->value5244E = 0;
            WORK->value5244D = 1;
        }
    } else if (mode == 0x00010000) {
        player->flags7A8 |= 1;
    }
    if (WORK->flagsA70 & 0x08000000) {
        WORK->flagsA70 |= 0x10000;
        if (WORK->flagsA70 & 0x10) {
            player->flags178 |= 0x10000;
        } else {
            player->flags178 &= ~0x10000;
        }
    } else {
        WORK->flagsA70 &= ~0x10000;
    }
    if (WORK->flags104 & 0x8000) {
        WORK->flagsA88 |= 0xC0000000;
    }
}

void fn_8018B2E8(s32 id, s32 value)
{
    GameVec3 position = {256.0f, 376.0f, 0.0f};
    Banner *banner;

    if (lbl_803381B8 == 0 && *((u8 *)lbl_803381B0 + 0x160) == 0) {
        return;
    }
    if (WORK->flags574 & 0x100000) {
        return;
    }
    banner = WORK->banner;
    if (banner != NULL && (u32)(banner->type - 0x400) <= 0x8F) {
        fn_8019CAC0(banner);
    }
    banner = fn_800C5228(id, 0, &position, 3);
    if (banner != NULL) {
        banner->value = value;
        WORK->banner = banner;
        banner->flags |= 0x40000;
    }
}
