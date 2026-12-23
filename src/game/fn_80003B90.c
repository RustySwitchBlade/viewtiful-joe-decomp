#include "game.h"

typedef f32 CamMtx44[4][4];

/* Game as this file sees it; game.h does not name most of these fields. */
typedef struct {
    u8 pad0[0x128];
    u32 flags128;
    u8 pad12C[0xA78 - 0x12C];
    u32 flagsA78;
    u8 padA7C[0xC8C - 0xA7C];
    u8 modeC8C;
    u8 modeC8D;
    u8 padC8E[0x19E8 - 0xC8E];
    GameVec3 eye;             /* 0x19E8 */
    u8 pad19F4[0x1A18 - 0x19F4];
    CamMtx44 projection;      /* 0x1A18 */
    u8 pad1A58[0x1AB8 - 0x1A58];
    GameVec3 at;              /* 0x1AB8 */
    u8 pad1AC4[0x1B58 - 0x1AC4];
    GameVec3 rot;             /* 0x1B58 */
    u8 pad1B64[0x1B68 - 0x1B64];
    f32 fovY;                 /* 0x1B68 */
    f32 value1B6C;
    f32 value1B70;
    GameVec3 forward;         /* 0x1B74 */
    GameVec3 up;              /* 0x1B80 */
    u8 pad1B8C[0x1BD0 - 0x1B8C];
    f32 top1BD0;
    f32 bottom1BD4;
    u8 pad1BD8[0x1BF4 - 0x1BD8];
    u8 side1BF4;
    u8 pad1BF5[0x1C04 - 0x1BF5];
    f32 values1C04[10];
    f32 values1C2C[10];
    u32 value1C54;
    u8 pad1C58[0x1CB8 - 0x1C58];
    f32 blend1CB8;
    u8 pad1CBC[0x1DCC - 0x1CBC];
    GameEntity *target;       /* 0x1DCC */
    u8 pad1DD0[0x1DE4 - 0x1DD0];
    GameRecord2C *records1DE4;
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

double fabs(double);

void C_MTXPerspective(CamMtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);
void GXSetProjection(CamMtx44 m, s32 type);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_800041B8(void);
void fn_80004214(void);
void fn_80005530(void);

/* Clears the two ten-entry float lists and value1C54. */
void fn_80003B90(void) {
    s16 i;

    for (i = 0; i < 10; i++) {
        CAM->values1C04[i] = 0.0f;
        CAM->values1C2C[i] = 0.0f;
    }
    CAM->value1C54 = 0;
}

/* Copies the target's position to out with z limited by those of the 64 records Game+0x1DE4 points to whose
   y range holds it, then sets value1B6C and value1B70 from the distances in z to the nearest record above and below. */
void fn_80003BD4(GameVec3 *out) {
    GameEntity *target = CAM->target;
    GameVec3 pos = target->position184;
    f32 below3C = 0.0f;
    f32 below38 = 0.0f;
    f32 above38 = 0.0f;
    f32 above3C = 0.0f;
    GameRecord2C *above = 0;
    GameRecord2C *below = 0;
    GameRecord2C *rec;
    f32 aboveDist;
    f32 belowDist;
    f32 maxY;
    f32 minY;
    s16 i;

    rec = CAM->records1DE4;
    for (i = 0; i < 64; i++, rec++) {
        if ((rec->value0 & 3) == 3 && (rec->value0 & 0xC0000000)) {
            if (CAM->modeC8C == 3 && CAM->modeC8D == 1 && (CAM->flags128 & 0x40000000)) {
                maxY = -rec->valueC;
                minY = -rec->value8;
            } else {
                maxY = rec->value8;
                minY = rec->valueC;
            }
            if (pos.y > maxY || pos.y < minY) {
                continue;
            }
            if ((rec->value0 & 0x40000000) && pos.z > rec->value4) {
                pos.z = rec->value4 - 1.0f;
            }
            if ((rec->value0 & 0x80000000) && pos.z < rec->value4) {
                pos.z = rec->value4 + 1.0f;
            }
        }
    }

    aboveDist = 30000.0f;
    belowDist = 30000.0f;
    rec = CAM->records1DE4;
    for (i = 0; i < 64; i++, rec++) {
        if ((rec->value0 & 3) == 3) {
            f32 level;
            f32 dist;

            if (CAM->modeC8C == 3 && CAM->modeC8D == 1 && (CAM->flags128 & 0x40000000)) {
                maxY = -rec->valueC;
                minY = -rec->value8;
            } else {
                maxY = rec->value8;
                minY = rec->valueC;
            }
            if (pos.y > maxY || pos.y < minY) {
                continue;
            }
            level = rec->value4;
            if (CAM->blend1CB8 >= 1.1920929e-07f) {
                if ((rec->value0 & 0x40000000) && target->position184.z >= rec->value4) {
                    pos.z = pos.z + (target->position184.z - pos.z) * CAM->blend1CB8;
                    level = pos.z + 1.0f;
                }
                if ((rec->value0 & 0x80000000) && target->position184.z <= rec->value4) {
                    pos.z = pos.z + (target->position184.z - pos.z) * CAM->blend1CB8;
                    level = pos.z - 1.0f;
                }
            }
            dist = fabs(pos.z - level);
            if (pos.z < level) {
                if (dist < 1000.0f && rec->value18 > dist && aboveDist > dist) {
                    aboveDist = dist;
                    above = rec;
                    above38 = CAM->value1B6C * ((aboveDist - 500.0f) / 500.0f);
                    above3C = CAM->value1B70 * ((aboveDist - 500.0f) / 500.0f);
                }
            } else {
                if (dist < 1000.0f && rec->value10 > dist && belowDist > dist) {
                    belowDist = dist;
                    below = rec;
                    below38 = CAM->value1B6C * ((belowDist - 500.0f) / 500.0f);
                    below3C = CAM->value1B70 * ((belowDist - 500.0f) / 500.0f);
                }
            }
        }
    }

    if (aboveDist != 30000.0f && belowDist != 30000.0f && aboveDist + belowDist < 1000.0f) {
        CAM->flagsA78 |= 0x200000;
        if (CAM->side1BF4 == 0 && !(above->value0 & 0x20000000)) {
            CAM->value1B6C = above38 - below38;
            CAM->value1B70 = above3C - below3C;
        }
        if (CAM->side1BF4 == 1 && !(below->value0 & 0x10000000)) {
            CAM->value1B6C = below38 - above38;
            CAM->value1B70 = below3C - above3C;
        }
    } else {
        CAM->flagsA78 &= ~0x200000;
        if (aboveDist != 30000.0f && CAM->side1BF4 == 0 && !(above->value0 & 0x20000000)) {
            CAM->value1B6C = above38;
            CAM->value1B70 = above3C;
        }
        if (belowDist != 30000.0f && CAM->side1BF4 == 1 && !(below->value0 & 0x10000000)) {
            CAM->value1B6C = below38;
            CAM->value1B70 = below3C;
        }
    }
    *out = pos;
}

/* Runs the camera update. An eye below bottom1BD4 is put half as far below it; one above top1BD0 is put above it by
   half its distance from bottom1BD4 (so in the original). Then sets the projection and turns the up vector by the
   camera's three angles. */
void fn_80003FEC(void) {
    GameMatrix rotX;
    GameMatrix rotY;
    GameMatrix rotZ;
    GameVec3 up = {0.0f, 1.0f, 0.0f};
    f32 yaw;

    fn_80004214();
    if (CAM->eye.y > CAM->top1BD0) {
        CAM->eye.y = CAM->top1BD0 + fabs(CAM->bottom1BD4 - CAM->eye.y) * 0.5;
    }
    if (CAM->eye.y < CAM->bottom1BD4) {
        CAM->eye.y = CAM->bottom1BD4 - fabs(CAM->bottom1BD4 - CAM->eye.y) * 0.5;
    }
    PSVECSubtract(&CAM->at, &CAM->eye, &CAM->forward);
    fn_800EA3D0(&CAM->forward, &CAM->forward);
    C_MTXPerspective(CAM->projection, CAM->fovY, 1.3333334f, 1.0f, 100000.0f);
    GXSetProjection(CAM->projection, 0);
    yaw = fn_800E91BC(&CAM->eye, &CAM->at);
    PSMTXRotRad(rotX, 'x', CAM->rot.x);
    PSMTXRotRad(rotY, 'y', CAM->rot.y + yaw);
    PSMTXRotRad(rotZ, 'z', CAM->rot.z);
    PSMTXMultVec(rotZ, &up, &up);
    PSMTXMultVec(rotX, &up, &up);
    PSMTXMultVec(rotY, &up, &up);
    CAM->up = up;
    fn_80005530();
    fn_800041B8();
}
