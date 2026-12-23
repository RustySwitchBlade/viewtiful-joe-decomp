/* Per-frame camera update: blends the base camera parameters toward the
   cinematic set, applies the shake/height offsets and smooths eye and at. */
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

/* Words of Game that game.h does not name, as the camera update sees them. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[4];
    u32 flagsA78;
    u8 padA7C[4];
    u32 flagsA80;
    u8 padA84[8];
    u32 flagsA8C;
    u8 padA90[0x14];
    u32 flagsAA4;
    u8 padAA8[0x19E8 - 0xAA8];
    GameVec3 eye;          /* 0x19E8 */
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 at;           /* 0x1AB8 */
    GameVec3 prevEye;      /* 0x1AC4 */
    GameVec3 prevAt;       /* 0x1AD0 */
    GameVec3 goalEye;      /* 0x1ADC */
    GameVec3 goalAt;       /* 0x1AE8 */
    CamParams base;        /* 0x1AF4 */
    CamParams cur;         /* 0x1B34 */
    u8 pad1B74[0x1B8C - 0x1B74];
    GameVec3 eyeVel;       /* 0x1B8C */
    GameVec3 atVel;        /* 0x1B98 */
    GameVec3 atOff;        /* 0x1BA4 */
    GameVec3 eyeOff;       /* 0x1BB0 */
    GameVec3 rotOff;       /* 0x1BBC */
    f32 off1BC8;
    f32 yaw1BCC;
    u8 pad1BD0[8];
    f32 height1BD8;
    u8 pad1BDC[0x1BF0 - 0x1BDC];
    s32 counter1BF0;
    u8 side1BF4;
    u8 side1BF5;
    u8 flag1BF6;
    u8 mode1BF7;
    u8 mode1BF8;
    u8 pad1BF9[3];
    f32 time1BFC;
    u8 pad1C00[0x1C58 - 0x1C00];
    f32 limit1C58;
    f32 limit1C5C;
    f32 limit1C60;
    f32 limit1C64;
    f32 scale1C68;
    f32 scale1C6C;
    u8 pad1C70[4];
    u32 word1C74;
    u32 word1C78;
    u32 word1C7C;
    u8 pad1C80[0x1CB8 - 0x1C80];
    f32 blend1CB8;
    u8 pad1CBC[0x1DCC - 0x1CBC];
    GameEntity *target;    /* 0x1DCC */
    u8 pad1DD0[0x52448 - 0x1DD0];
    u8 mode52448;
    u8 prev52449;
    u8 last5244A;
    u8 timer5244B;
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

/* The object an entity's value84 points at. */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} Anchor;

/* Entity fields the camera reads that game_entity.h does not name. */
typedef struct {
    u8 pad0[0x214];
    f32 yaw214;
    u8 pad218[0x31C - 0x218];
    u32 id31C;
} CamTarget;
#define TARGET(e) ((CamTarget *)(e))

extern GameEntity lbl_802C6280;
double fabs(double);

void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_80003BD4(GameVec3 *);
void fn_800067D0(s8, u32, GameVec3 *, s32, s32, GameVec3 *, s32, s32);
void fn_800037D8(void);
void fn_80005108(s32, s32);
void fn_800059C8(GameVec3 *pos, GameVec3 *goal, GameVec3 *vel, s32 mode);

#define PI 3.14159274f
#define EPSILON 1.1920929e-07f

void fn_80004214(void) {
    GameVec3 eye;
    GameVec3 at;
    GameVec3 shake;
    GameVec3 extra;
    GameVec3 eye0;
    GameVec3 at0;
    GameVec3 eye1;
    GameVec3 at1;
    GameVec3 eye2;
    GameVec3 at2;
    GameVec3 eyeArm;
    GameVec3 atArm;
    GameMatrix rotX;
    GameMatrix rotY;
    GameEntity *target = CAM->target;
    GameEntity *player = &lbl_802C6280;
    f32 blend;
    f32 inv;
    f32 speed;

    if (fabs(target->angle2EC) < PI / 2) {
        CAM->side1BF4 = 0;
    } else {
        CAM->side1BF4 = 1;
    }
    CAM->last5244A = CAM->mode52448;
    CAM->mode52448 = 0;
    if (CAM->flagsAA4 & 0x40000000) {
        CAM->mode52448 += 1;
    }
    if (CAM->flagsAA4 & 0x01000000) {
        CAM->mode52448 += 3;
    }
    if (CAM->last5244A != CAM->mode52448) {
        CAM->prev52449 = CAM->last5244A;
        CAM->timer5244B = 10;
    }
    if (CAM->timer5244B != 0) {
        CAM->timer5244B--;
    }
    if ((!(CAM->flagsA8C & 0x20000) && (CAM->flagsA70 & 0x8000000)) || (CAM->flagsA78 & 0x400000)) {
        CAM->mode52448 = 0;
        CAM->prev52449 = 0;
        CAM->timer5244B = 0;
    }
    {
        f32 cur = (f32)CAM->mode52448 * 0.25f;
        f32 prev = (f32)CAM->prev52449 * 0.25f;
        f32 t = (10.0f - (f32)CAM->timer5244B) / 10.0f;

        blend = prev + (cur - prev) * t;
    }
    inv = 1.0f - blend;
    CAM->blend1CB8 = blend;
    if (CAM->flagsA78 & 0x20000) {
        CAM->scale1C68 = 0.45f;
        CAM->scale1C6C = 0.6f;
    } else {
        CAM->scale1C68 = 1.0f;
        CAM->scale1C6C = 1.0f;
    }

    if (!(CAM->flagsA70 & 0x8000000) || (CAM->flagsA8C & 0x20000)) {
        CAM->cur.at.x = (CAM->base.at.x + CAM->atOff.x) * inv * CAM->scale1C68 + blend * 0.0f * CAM->scale1C6C;
        CAM->cur.at.y = (CAM->base.at.y + CAM->atOff.y) * inv * CAM->scale1C68 + blend * 80.0f * CAM->scale1C6C;
        CAM->cur.at.z = (CAM->base.at.z + CAM->atOff.z) * inv * CAM->scale1C68 + blend * 0.0f * CAM->scale1C6C;
        CAM->cur.eye.x = (CAM->base.eye.x + CAM->eyeOff.x) * inv * CAM->scale1C68 + blend * 0.0f * CAM->scale1C6C;
        CAM->cur.eye.y = (CAM->base.eye.y + CAM->eyeOff.y) * inv * CAM->scale1C68 + blend * 200.0f * CAM->scale1C6C;
        CAM->cur.eye.z = (CAM->base.eye.z + CAM->eyeOff.z) * inv * CAM->scale1C68 + blend * 0.0f * CAM->scale1C6C;
        CAM->cur.rot.x = (CAM->base.rot.x + CAM->rotOff.x) * inv + blend * 0.148353f;
        CAM->cur.rot.y = (CAM->base.rot.y + CAM->rotOff.y) * inv + blend * 4.712389f;
        CAM->cur.rot.z = (CAM->base.rot.z + CAM->rotOff.z) * inv + blend * 0.0f;
        CAM->cur.value24 = CAM->base.value24 * inv + blend * 0.0f;
        CAM->cur.value28 = CAM->base.value28 * inv + blend * 0.0f;
        CAM->cur.value2C = CAM->base.value2C * inv + blend * 0.0f;
        CAM->cur.value30 = (CAM->base.value30 + CAM->off1BC8) * inv * CAM->scale1C68 + blend * 560.0f * CAM->scale1C6C;
        CAM->cur.value34 = CAM->base.value34 * inv + blend * 17.0f;
        CAM->cur.value38 = CAM->base.value38 * inv * CAM->scale1C68 + blend * (2.1f * 100.0f) * CAM->scale1C6C;
        CAM->cur.value3C = CAM->base.value3C * inv * CAM->scale1C68 + blend * 50.0f * CAM->scale1C6C;
        if (CAM->flagsA78 & 0x20000) {
            CAM->cur.value38 *= 1.2f;
            CAM->cur.value3C *= 1.2f;
        }
    } else {
        CAM->cur.at.x = CAM->base.at.x;
        CAM->cur.at.y = CAM->base.at.y;
        CAM->cur.at.z = CAM->base.at.z;
        CAM->cur.eye.x = CAM->base.eye.x;
        CAM->cur.eye.y = CAM->base.eye.y;
        CAM->cur.eye.z = CAM->base.eye.z;
        CAM->cur.rot.x = CAM->base.rot.x;
        CAM->cur.rot.y = CAM->base.rot.y;
        CAM->cur.rot.z = CAM->base.rot.z;
        CAM->cur.value24 = CAM->base.value24;
        CAM->cur.value28 = CAM->base.value28;
        CAM->cur.value2C = CAM->base.value2C;
        CAM->cur.value30 = CAM->base.value30;
        CAM->cur.value34 = CAM->base.value34;
        CAM->cur.value38 = CAM->base.value38;
        CAM->cur.value3C = CAM->base.value3C;
    }

    fn_80003BD4(&extra);
    CAM->prevEye = CAM->eye;
    CAM->prevAt = CAM->at;
    fn_800067D0(target->group794, 0x80000, &extra, 0, 0, &shake, 0, 0);
    if (CAM->flagsA78 & 0x4000000) {
        shake.x += target->vector19C.x - ((Anchor *)target->value84)->position.x;
        shake.y += target->vector19C.y - ((Anchor *)target->value84)->position.y;
        shake.z += target->vector19C.z - ((Anchor *)target->value84)->position.z;
    }
    if (CAM->flagsA78 & 0x40000000) {
        CAM->height1BD8 = player->vector19C.y;
        CAM->word1C78 = player->id30C;
        CAM->word1C7C = TARGET(player)->id31C;
    }
    if (CAM->flagsA78 & 0x10000) {
        CAM->height1BD8 = player->referenceY;
        if (CAM->height1BD8 <= -30000.0f) {
            CAM->height1BD8 = 0.0f;
        }
        CAM->word1C78 = player->id30C;
        CAM->word1C7C = TARGET(player)->id31C;
    }
    fn_800037D8();

    if (CAM->flagsA78 & 0x2000000) {
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = CAM->cur.value30;
        PSMTXRotRad(rotX, 'x', CAM->cur.rot.x);
        PSMTXRotRad(rotY, 'y', CAM->cur.rot.y);
    } else {
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = CAM->cur.value30;
        PSMTXRotRad(rotX, 'x', CAM->cur.rot.x);
        PSMTXRotRad(rotY, 'y', CAM->cur.rot.y + TARGET(target)->yaw214 + CAM->yaw1BCC);
    }
    PSMTXMultVec(rotX, &eye, &eye);
    PSMTXMultVec(rotY, &eye, &eye);
    PSVECAdd(&eye, &CAM->cur.eye, &eye);
    memset(&at, 0, sizeof(GameVec3));
    PSVECAdd(&at, &CAM->cur.at, &at);
    eye0 = eye;
    at0 = at;
    eye.x += shake.x;
    eye.y += CAM->height1BD8;
    eye.z += shake.z;
    at.x += shake.x;
    at.y += CAM->height1BD8;
    at.z += shake.z;

    if (CAM->flagsA78 & 0x100000) {
        eye.y += target->vector19C.y - CAM->height1BD8;
        if (CAM->blend1CB8 >= EPSILON) {
            f32 limit;

            limit = CAM->limit1C58 * inv + CAM->limit1C60 * blend;
            if (eye.y >= limit) {
                eye.y = limit;
            }
            limit = CAM->limit1C5C * inv + CAM->limit1C64 * blend;
            if (eye.y <= limit) {
                eye.y = limit;
            }
            eye.z = eye.z * inv + player->vector19C.z * blend;
            at.z = at.z * inv + player->vector19C.z * blend;
        } else {
            if (eye.y >= CAM->limit1C58) {
                eye.y = CAM->limit1C58;
            }
            if (eye.y <= CAM->limit1C5C) {
                eye.y = CAM->limit1C5C;
            }
        }
        at.y = eye.y + at0.y - eye0.y;
    } else {
        if ((CAM->word1C74 & 0xFF0000) == 0x7F0000) {
            f32 drop = 100.0f; /* written this way round for the constant's register; the product is the same */

            drop *= 1.0f - CAM->blend1CB8;
            eye.y -= drop;
            at.y -= drop;
        }
        if ((CAM->word1C74 & 0xFF0000) == 0x7F0000) {
            speed = 60.0f;
        } else {
            speed = 180.0f;
        }
        speed *= CAM->scale1C6C;
        speed = (target->vector19C.y - CAM->height1BD8) - speed * (1.0f - CAM->blend1CB8);
        if (speed > EPSILON) {
            at.y += speed;
        }
    }
    eye1 = eye;
    at1 = at;

    eyeArm.x = 0.0f;
    eyeArm.y = 0.0f;
    eyeArm.z = CAM->cur.value38;
    atArm.x = 0.0f;
    atArm.y = 0.0f;
    atArm.z = CAM->cur.value3C;
    PSMTXRotRad(rotY, 'y', TARGET(target)->yaw214 + CAM->yaw1BCC);
    PSMTXMultVec(rotY, &eyeArm, &eyeArm);
    PSMTXMultVec(rotY, &atArm, &atArm);
    if (CAM->side1BF4 == 1) {
        eyeArm.x = -eyeArm.x;
        eyeArm.z = -eyeArm.z;
        atArm.x = -atArm.x;
        atArm.z = -atArm.z;
    }
    eye.x += eyeArm.x;
    eye.z += eyeArm.z;
    at.x += atArm.x;
    at.z += atArm.z;
    eye2 = eye;
    at2 = at;

    if (CAM->side1BF4 != CAM->side1BF5) {
        f32 limit = CAM->time1BFC * 30.0f;

        CAM->counter1BF0++;
        if ((f32)CAM->counter1BF0 >= limit) {
            CAM->counter1BF0 = 0;
            CAM->side1BF5 = CAM->side1BF4;
        }
    } else {
        CAM->counter1BF0 = 0;
    }

    if (CAM->flag1BF6 == 1) {
        if (target->vector19C.y > 600.0f) {
            eye2.y = target->vector19C.y - 200.0f;
            at2.y = target->vector19C.y + 50.0f;
            if (CAM->side1BF4 == 0) {
                CAM->cur.rot.y += PI / 180.0f;
            } else {
                CAM->cur.rot.y -= PI / 180.0f;
            }
        } else {
            fn_80005108(1, 0);
        }
    }

    switch (CAM->mode1BF7) {
    case 0:
        CAM->goalEye = eye0;
        CAM->goalAt = at0;
        break;
    case 1:
        CAM->goalEye = eye1;
        CAM->goalAt = at1;
        break;
    case 2:
        CAM->goalEye = eye2;
        CAM->goalAt = at2;
        break;
    default:
        if (CAM->counter1BF0 <= 0) {
            CAM->goalEye.x = eye2.x;
            CAM->goalEye.z = eye2.z;
            CAM->goalAt.x = at2.x;
            CAM->goalAt.z = at2.z;
        }
        CAM->goalEye.y = eye2.y;
        CAM->goalAt.y = at2.y;
        break;
    }

    switch (CAM->mode1BF8) {
    case 1:
        if (!(CAM->flagsA80 & 0x10000000)) {
            fn_800059C8(&CAM->eye, &CAM->goalEye, &CAM->eyeVel, 0);
            fn_800059C8(&CAM->at, &CAM->goalAt, &CAM->atVel, 0);
        }
        if (!(CAM->flagsA80 & 0x8000000)) {
            fn_800059C8(&CAM->eye, &CAM->goalEye, &CAM->eyeVel, 1);
            fn_800059C8(&CAM->at, &CAM->goalAt, &CAM->atVel, 1);
        }
        break;
    case 0:
    default:
        CAM->eye = CAM->goalEye;
        CAM->at = CAM->goalAt;
        CAM->eyeVel.x = 0.0f;
        CAM->eyeVel.y = 0.0f;
        CAM->eyeVel.z = 0.0f;
        CAM->atVel.x = 0.0f;
        CAM->atVel.y = 0.0f;
        CAM->atVel.z = 0.0f;
        break;
    }
}
