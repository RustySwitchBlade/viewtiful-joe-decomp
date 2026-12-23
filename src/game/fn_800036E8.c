/* Plays one frame of the recorded camera path at Game+0x1CA0 and stops it after the last frame. */
#include "game.h"

typedef struct {
    GameVec3 eye;
    GameVec3 at;
    f32 roll;              /* degrees */
    f32 value1C;
} CamFrame;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    CamFrame frames[1];
} CamPath;

typedef struct {
    u32 flags;
    s32 frame;
    CamPath *path;
    u8 valueC;
} CamPlayer;

/* Words of Game that game.h does not name, as the camera code sees them. */
typedef struct {
    u8 pad0[0x1B20];
    f32 value1B20;
    f32 value1B24;
    f32 value1B28;
    u8 pad1B2C[0x1CA0 - 0x1B2C];
    CamPlayer player;      /* 0x1CA0 */
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_80005078(f32, f32, f32, f32, f32, f32);

void fn_800036E8(void) {
    CamPlayer *player = &CAM->player;

    if ((player->flags & 3) == 3) {
        CamPath *path = player->path;
        CamFrame *frame = &path->frames[player->frame];

        fn_800050EC(0, 0, player->valueC);
        fn_80005078(frame->at.x, frame->at.y, frame->at.z, frame->eye.x, frame->eye.y, frame->eye.z);
        CAM->value1B20 = -(frame->roll * 3.1415927f / 180.0f);
        CAM->value1B28 = frame->value1C;
        player->frame++;
        if (player->frame >= path->count) {
            player->flags = 0;
        }
    }
}
