#include "game.h"
#include "game_entity.h"

/* Partial view of the area lbl_803381B0 points at; game.h does not name these fields yet. */
typedef struct CameraWork {
    u8 pad0[0x144];
    u32 flags144;
    u8 pad148[0x1AF4 - 0x148];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B2C - 0x1B0C];
    f32 value1B2C;
    f32 value1B30;
} CameraWork;

typedef struct Scene {
    u8 pad0[0x93];
    u8 state93;
    u8 pad94[0xA4 - 0x94];
    f32 timerA4;
} Scene;

/* The 0x2C-byte record fn_8009F350 spawns from. */
typedef struct SpawnDef {
    s32 value0;
    s32 type4;
    s32 value8;
    s32 valueC;
    f32 rotationY;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

void fn_80003480(void);
void fn_80005108(s32, s32);
GameEntity *fn_8009F350(SpawnDef *);
void fn_800D75D4(s32);
void fn_8018B180(s32, s32);

#define CAMERA ((CameraWork *)lbl_803381B0)

/* While the player's z is at most 3300 and flagsA70 lacks 0x08000000, counts timerA4 down; when it falls below 0,
   restarts it at 300 and, if flagsAB0 has 0x40000000, spawns an entity unless more than four with state94 0x1B exist.
   Then sets or clears flags from the player's z, and reacts to the flags at 0xAB0, 0xC58 and 0x144. */
void fn_80132FA8(Scene *self)
{
    SpawnDef def = {-1, 0x36B707, 0x1B, 0, 3.1415927f, 0, {0.0f, 650.0f, 4050.0f}, 0x202, 0xFF};
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity = lbl_803381B0->entityListC78;
    f32 step = lbl_803381B0->value52484;
    s16 count = 0;

    if (player->position184.z <= 3300.0f && !(lbl_803381B0->flagsA70 & 0x08000000)) {
        self->timerA4 -= step;
        if (self->timerA4 < 0.0f) {
            if (lbl_803381B0->flagsAB0 & 0x40000000) {
                while (entity != NULL) {
                    if (entity->state94 == 0x1B) {
                        count++;
                    }
                    entity = entity->next784;
                }
                if (count <= 4) {
                    fn_8009F350(&def);
                }
            }
            self->timerA4 = 300.0f;
        }
    }
    if (player->position184.z >= 7800.0f && player->position184.z <= 20700.0f) {
        lbl_803381B0->flagsA78 |= 0x00400000;
    } else {
        lbl_803381B0->flagsA78 &= ~0x00400000;
    }
    if (lbl_803381B0->flagsAB0 & 0x20000000) {
        lbl_803381B0->flagsA90 |= 0x02000000;
    }
    if ((lbl_803381B0->flagsC58 & 0x80000000) && (lbl_803381B0->flagsAB0 & 0x00200000)) {
        fn_800D75D4(13);
    }
    if ((lbl_803381B0->flagsC58 & 0x20000000) && (lbl_803381B0->flagsAB0 & 0x04000000)) {
        fn_800D75D4(13);
    }
    if ((lbl_803381B0->flagsC58 & 0x10000000) && (lbl_803381B0->flagsAB0 & 0x10000000)) {
        fn_800D75D4(13);
    }
    if (CAMERA->flags144 & 0x10000000) {
        fn_8018B180(1, 1);
    }
    if (CAMERA->flags144 & 0x80000000) {
        fn_8018B180(0x100, 1);
    }
    if ((lbl_803381B0->flagsAB0 & 0x00040000) && !(lbl_803381B0->flagsA70 & 0x08000000)) {
        CAMERA->cameraTarget1AF4.y = 150.0f;
        CAMERA->value1B30 = 10.0f;
        CAMERA->cameraPos1B00.y = 150.0f;
        CAMERA->value1B2C = 10.0f;
        self->state93 = 1;
        lbl_803381B0->flagsA78 |= 0x00800000;
    } else if (self->state93 != 0) {
        lbl_803381B0->flagsA78 &= ~0x00800000;
        fn_80003480();
        fn_80005108(0, 1);
        self->state93 = 0;
    }
}
