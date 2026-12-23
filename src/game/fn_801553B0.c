#include "game.h"

/* The stage-script controller's own fields. */
typedef struct Scene {
    u8 pad0[0x92];
    u8 step92;
    u8 pad93[0x9C - 0x93];
    s16 flag9C;
} Scene;

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop7C8;

/* Words of Game that game.h does not name. fn_801556C4 indexes flags104 past its end: its word 7 is
   flags120. */
typedef struct {
    u8 pad0[0xC];
    Prop7C8 *props;
    u8 pad10[0x40 - 0x10];
    u32 propCount;
    u8 pad44[0x104 - 0x44];
    u32 flags104[(0x120 - 0x104) / 4];
    u32 flags120;
    u8 pad124[0x144 - 0x124];
    u32 flags144[8];
    u8 pad164[0xA88 - 0x164];
    u32 flagsA88;
    u8 padA8C[0x1AF4 - 0xA8C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    f32 angle1B0C;
    f32 angle1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0x1B2C - 0x1B28];
    f32 value1B2C;
    f32 value1B30;
    u8 pad1B34[0x1DD4 - 0x1B34];
    s32 value1DD4;
    u8 pad1DD8[0x52424 - 0x1DD8];
    f32 value52424;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
void fn_80003480(void);
void fn_8018E5C4(s32, s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8009FEC0(s32, s32, s32);
GameEntity *fn_800F4A14(s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_801556C4(Scene *);
void fn_80155970(s32);

/* Sets the camera words at Game+0x1AF4 while the top bit of flagsAB0 is set. Then, depending on
   flags120, either moves the matrices of the props of kinds 0x114 to 0x11B, or sets value52424
   and the 0x200 bit of flagsA98 from it. Ends with fn_801556C4. */
void fn_801553B0(Scene *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    f32 angle = -20.0f;
    f32 height;
    Prop7C8 *prop;

    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        if (lbl_803381B0->flagsAB0 & 0x80000000) {
            e->flag9C = 1;
            height = player->vector19C.y - player->referenceY - 180.0f;
            if (height > 0.0f) {
                if (height > 180.0f) {
                    height = 180.0f;
                }
                angle *= (180.0f - height) / 180.0f;
            }
            GAME_WORDS->cameraPos1B00.y = 200.0f;
            GAME_WORDS->cameraTarget1AF4.y = 200.0f;
            GAME_WORDS->angle1B0C = angle * 3.1415927f / 180.0f + 0.148353f;
            GAME_WORDS->angle1B10 = 4.712389f;
            GAME_WORDS->cameraTarget1AF4.x = 0.0f;
            GAME_WORDS->value1B24 = 560.0f;
            GAME_WORDS->value1B2C = 209.99998f;
            GAME_WORDS->value1B30 = 110.0f;
        } else if (e->flag9C == 1) {
            fn_80003480();
            e->flag9C = 0;
        }
    }
    if (GAME_WORDS->flags120 & 0x4000) {
        lbl_803381B0->flagsA98 &= ~0x200;
        GAME_WORDS->flagsA88 &= ~0x02000000;
        for (prop = GAME_WORDS->props; prop < GAME_WORDS->props + GAME_WORDS->propCount; prop++) {
            switch (prop->kind7B8) {
            case 0x114:
            case 0x115:
            case 0x116:
            case 0x117:
            case 0x118:
            case 0x119:
            case 0x11A:
            case 0x11B:
                prop->flags178 |= 0x10;
                prop->valueA4 += step * 0.04f * 0.5;
                if (prop->valueA4 > 1.0f) {
                    prop->valueA4 = 0.0f;
                }
                PSMTXTrans(prop->matrix27C, 0.0f, -prop->valueA4, 1.0f);
                break;
            }
        }
        if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
            fn_80155970(GAME_WORDS->value1DD4);
        }
    } else {
        fn_8018E5C4(2, 9, 0);
        fn_8018E5C4(2, 0, 0);
        if (lbl_803381B0->flagsAB0 & 0x00400000) {
            GAME_WORDS->value52424 = 1100.0f;
            if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
                GAME_WORDS->flagsA88 |= 0x02000000;
            }
        } else if (lbl_803381B0->flagsAB0 & 0x80000000) {
            GAME_WORDS->value52424 = 1700.0f;
            if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
                GAME_WORDS->flagsA88 |= 0x02000000;
            }
        } else {
            GAME_WORDS->flagsA88 &= ~0x02000000;
        }
        if (lbl_803381B0->position19E8.y < GAME_WORDS->value52424) {
            lbl_803381B0->flagsA98 |= 0x200;
        } else {
            lbl_803381B0->flagsA98 &= ~0x200;
        }
    }
    fn_801556C4(e);
}

/* For each of three flag pairs: while the seenBits flag of flags104 is clear and the triggerBits flag of
   flags144 is set, steps through step92. Step 0 sets flag bits and calls fn_80004FF8 with the pair's six
   values, step 1 waits until the entity (0x42, i + 0xD) has state91 0, step 2 sets the flags104 flag. */
void fn_801556C4(Scene *e) {
    s16 triggerBits[3] = {1, 2, 3};
    s16 seenBits[3] = {0xF4, 0xF5, 0xF6};
    s16 i;
    GameEntity *target;

    for (i = 0; i < 3; i++) {
        if (!(GAME_WORDS->flags104[seenBits[i] >> 5] & (0x80000000 >> (seenBits[i] & 31)))
            && (GAME_WORDS->flags144[triggerBits[i] >> 5] & (0x80000000 >> (triggerBits[i] & 31)))) {
            switch (e->step92) {
            case 0:
                fn_8018A344(3, 3);
                lbl_803381B0->flagsA80 |= 0xE0000;
                lbl_803381B0->flagsA70 |= 8;
                fn_8009FEC0(0x42, 4, 6);
                fn_8009FEC0(0xDF, 4, 6);
                fn_8009FEC0(0xE0, 4, 6);
                fn_8009FEC0(0xE1, 4, 6);
                fn_8009FEC0(0xA3, 4, 6);
                fn_800050EC(0, 0, 0);
                if (i == 0) {
                    fn_80004FF8(2530.0f, -420.0f, 5735.0f, -0.2f, 5.48f, 530.0f);
                }
                if (i == 1) {
                    fn_80004FF8(4108.0f, 197.0f, 7210.0f, -0.1f, 3.91f, 340.0f);
                }
                if (i == 2) {
                    fn_80004FF8(2823.0f, 817.0f, 8841.0f, -0.06f, 2.27f, 310.0f);
                }
                e->step92++;
                break;
            case 1:
                target = fn_800F4A14(0x42, i + 0xD);
                if (target != NULL && target->state91 == 0) {
                    e->step92++;
                }
                break;
            case 2:
                fn_8018A744(e, 0);
                GAME_WORDS->flags104[seenBits[i] >> 5] |= 0x80000000 >> (seenBits[i] & 31);
                e->step92 = 0;
                break;
            }
        }
    }
}
