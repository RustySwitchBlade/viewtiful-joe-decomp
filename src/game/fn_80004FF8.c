#include "game.h"

/* Camera parameter block: 16 floats, at Game+0x1AF4 (base) and +0x1B34 (current). */
typedef struct {
    GameVec3 at;     /* +0x00: look-at point */
    GameVec3 eye;    /* +0x0C: fn_80004214 puts the eye value30 away from this point, turned by rot */
    GameVec3 rot;    /* +0x18 */
    f32 value24;
    f32 value28;
    f32 value2C;
    f32 value30;
    f32 value34;
    f32 value38;
    f32 value3C;
} CamParams;

/* The Game fields these functions use. */
typedef struct {
    u8 pad0[0x18];
    GameRecord2C *records18;
    u8 pad1C[0xA78 - 0x1C];
    u32 flagsA78;
    u8 padA7C[0x1AF4 - 0xA7C];
    CamParams base;        /* 0x1AF4 */
    CamParams cur;         /* 0x1B34 */
    u8 pad1B74[0x1BF6 - 0x1B74];
    u8 flag1BF6;
    u8 mode1BF7;
    u8 mode1BF8;
    u8 pad1BF9[3];
    f32 time1BFC;
    f32 time1C00;
    u8 pad1C04[0x1C54 - 0x1C04];
    s32 timer1C54;
    u8 pad1C58[0x1DCC - 0x1C58];
    GameEntity *target;    /* 0x1DCC */
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

/* The player fields fn_80005108 uses. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x794 - 0x90];
    s8 group794;
    u8 pad795[0x1115 - 0x795];
    u8 count1115;
} CamPlayer;

/* Camera settings for one value of the player's count1115. */
typedef struct {
    f32 value0;
    f32 value4;
    f32 value8;
    f32 valueC;
    f32 eyeY;
    f32 atY;
} CamSetting;

extern GameEntity lbl_802C6280;
double fabs(double);

void fn_800034A4(void);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800E0744(s32);

/* Sets the base camera parameters with the same eye and at position. */
void fn_80004FF8(f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 value30) {
    CAM->base.at.x = x;
    CAM->base.at.y = y;
    CAM->base.at.z = z;
    CAM->base.eye = CAM->base.at;
    CAM->flagsA78 |= 0x08000000;
    CAM->base.rot.x = rotX;
    CAM->base.rot.y = rotY;
    CAM->base.rot.z = 0.0f;
    CAM->base.value24 = 0.0f;
    CAM->base.value28 = 0.0f;
    CAM->base.value30 = value30;
    CAM->base.value34 = 50.0f;
    CAM->base.value2C = 0.0f;
    CAM->time1BFC = 0.5f;
    CAM->time1C00 = 0.5f;
    CAM->flagsA78 |= 0x02000000;
}

/* Sets the base camera parameters from a look-at point and an eye position, with no rotation. */
void fn_80005078(f32 atX, f32 atY, f32 atZ, f32 eyeX, f32 eyeY, f32 eyeZ) {
    CAM->base.at.x = atX;
    CAM->base.at.y = atY;
    CAM->base.at.z = atZ;
    CAM->base.eye.x = eyeX;
    CAM->base.eye.y = eyeY;
    CAM->base.eye.z = eyeZ;
    CAM->flagsA78 |= 0x08000000;
    CAM->base.rot.x = 0.0f;
    CAM->base.rot.y = 0.0f;
    CAM->base.rot.z = 0.0f;
    CAM->base.value24 = 0.0f;
    CAM->base.value28 = 0.0f;
    CAM->base.value30 = 1.0f;
    CAM->base.value34 = 50.0f;
    CAM->base.value2C = 0.0f;
    CAM->time1BFC = 0.5f;
    CAM->time1C00 = 0.5f;
    CAM->flagsA78 |= 0x02000000;
}

/* Sets the camera mode bytes. */
void fn_800050EC(u8 arg0, u8 arg1, u8 arg2) {
    CAM->flag1BF6 = arg0;
    CAM->mode1BF7 = arg1;
    CAM->mode1BF8 = arg2;
}

/* Sets the camera mode bytes (fn_800050EC) and camera parameters. Mode 2 takes them from the settings row for the
   player's count1115 and the height fn_800067D0 returns. Every mode but 1 and 2, and mode 1 unless arg1 is 1, resets
   them with fn_800034A4. */
void fn_80005108(s32 mode, s32 arg1) {
    GameVec3 pos;
    CamPlayer *player = (CamPlayer *)&lbl_802C6280;
    GameEntity *target = CAM->target;
    GameRecord2C *record = CAM->records18;
    CamSetting settings[4] = {
        { 150.0f, 10.0f, 220.0f, 40.0f, -190.0f, -150.0f },
        { 150.0f, 10.0f, 220.0f, 40.0f, -190.0f, -150.0f },
        { 400.0f, 20.0f, -280.0f, 50.0f, 0.0f, -150.0f },
        { 400.0f, 10.0f, 300.0f, 100.0f, 160.0f, -170.0f },
    };

    switch (mode) {
    case 1:
        if (arg1 == 1) {
            fn_800050EC(1, 2, 1);
            CAM->cur.value30 = 112.0f;
            CAM->cur.rot.y = 4.712389f;
            CAM->cur.value38 = 104.99999f;
            CAM->cur.value3C = 55.0f;
            if (fabs(target->transform.rotation.y) < GAME_PI / 2) {
                record->valueC = 117.99999f;
            } else {
                record->valueC = -117.99999f;
            }
        } else {
            fn_80005108(0, 1);
            CAM->timer1C54 = 30;
            CAM->time1BFC = 0.1f;
            CAM->time1C00 = 0.1f;
            fn_800E0744(0);
        }
        break;
    case 2:
        fn_800050EC(0, 2, 0);
        fn_800067D0(player->group794, player->flags8C & 0x80000, &player->transform.position,
                    &player->transform.rotation, 0, &pos, 0, 0);
        pos.y -= 25.0f;
        if (pos.y < 50.0f) {
            pos.y = 50.0f;
        }
        CAM->base.value30 = settings[player->count1115].value0;
        CAM->base.value34 = 50.0f - settings[player->count1115].value4;
        CAM->base.value38 = settings[player->count1115].value8;
        CAM->base.value3C = settings[player->count1115].valueC;
        CAM->base.eye.y = pos.y + 200.0f + settings[player->count1115].eyeY;
        CAM->base.at.y = pos.y + 200.0f + settings[player->count1115].atY;
        break;
    default:
        fn_800050EC(0, 3, 1);
        fn_800034A4();
        break;
    }
}
