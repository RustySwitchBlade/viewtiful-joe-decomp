#include "game.h"
#include "game_entity.h"

/* Partial view of the area lbl_803381B0 points at; game.h does not name these fields yet. */
typedef struct CameraWork {
    u8 pad0[0x114];
    u32 flags114;
    u8 pad118[0x1AF4 - 0x118];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
} CameraWork;

typedef struct Scene {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    u16 timer;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
} Scene;

extern GameEntity lbl_802C6280;
void fn_80003480(void);
void fn_80003568(void);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
GameEntity *fn_8009F844(s32);
void fn_800A00E0(s32, u8, u8, u8, u8);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
int fn_800E348C(GameEntity *, int, int, int, int);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
GameEntity *fn_800F49B4(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80133944(Scene *);
void fn_80133ACC(Scene *);
s32 fn_8018A114(GameVec3 *, s16);
void fn_8018A344(s32, s32);
void fn_8018A744(Scene *, s32);
void fn_8019C7CC(GameEntity *);
s32 fn_8019D630(void);
f32 fn_8019D704(void);

#define CAMERA ((CameraWork *)lbl_803381B0)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Runs one step of an eight-step scene, selected by state91; if state91 is then 5-7, also runs fn_80133944. */
void fn_801332D0(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity = lbl_803381B0->entityListC78;
    GameEntity *actor;
    GameEntity *object;

    switch (scene->state91) {
    case 0:
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA98 |= 0x1000;
        fn_80005378(2, 30, 20.0f);
        CAMERA->flags114 |= 0x8000;
        player->kind90 = 6;
        fn_800F93A4(player, 0, 0, 1, 5);
        actor = fn_8009F844(0x97);
        if (actor != NULL) {
            actor->flags7A8 |= 0x80000000;
            fn_80003568();
        }
        if (fn_8009F844(0x1D) == NULL) {
            fn_8009F3C4(-1, 0x1036B707, 0x1D, 0, 0, 0.0f, 0.0f, -39.5f, 7620.0f, 0x202, 0xFF, 0);
        }
        fn_8009F65C(1);
        scene->state91++;
        break;
    case 1:
        actor = fn_8009F844(0x1D);
        if (actor != NULL) {
            fn_800F47C8(-1, 0x40003, 0x74, 0, 0, -1.5707963705062866f, 0.0f, actor->position184.y,
                        actor->position184.z, 0x202, 0);
            actor->position184.z = 8200.0f;
            scene->state91++;
        }
        break;
    case 2:
        if (fn_8009F844(0x1D) != NULL) {
            scene->state91++;
        }
        break;
    case 3:
        actor = fn_8009F844(0x1D);
        if (actor != NULL) {
            actor->offset268.z = scene->valueA4 -= 0.015f;
            if (actor->offset268.z < 6.0f) {
                actor->offset268.z = 6.0f;
            }
            fn_80003480();
            CAMERA->cameraTarget1AF4.x += player->vector19C.x;
            CAMERA->cameraTarget1AF4.y += actor->vector19C.y - 200.0f;
            CAMERA->cameraTarget1AF4.z += player->vector19C.z;
            CAMERA->cameraPos1B00.x += player->vector19C.x;
            CAMERA->cameraPos1B00.y += actor->vector19C.y - 200.0f;
            CAMERA->cameraPos1B00.z += player->vector19C.z;
            fn_800050EC(0, 0, 1);
            for (; entity != NULL; entity = entity->next784) {
                if (entity->state94 == 0 && entity->kind90 != 6) {
                    fn_800FE8C0(entity, 6, 0);
                    fn_800E348C(entity, 0, 0, 1, 10);
                }
            }
            if (player->position184.z - actor->position184.z < 400.0f) {
                scene->timer = 0;
                actor = fn_8009F844(0x1D);
                actor->flags8C |= 0x200000;
                fn_800A00E0(0, 1, 0, 0, 0);
                fn_8018A744(scene, 0);
                scene->state91++;
            }
        }
        break;
    case 4:
        actor = fn_8009F844(0x1D);
        object = fn_800F49B4(0x74);
        if (actor != NULL && object != NULL) {
            actor->flags8C &= ~0x1000;
            object->position184 = actor->position184;
            object->angle194 = -1.5707963705062866f;
        }
        if (lbl_803381B0->flagsAB0 & 0x04000000) {
            fn_8009F65C(1);
            lbl_803381B0->flagsA80 |= 0x10000000;
            scene->state91++;
            fn_800A00E0(0, 1, 0x18, 0, 0);
        }
        break;
    case 5:
        actor = fn_8009F844(0x1D);
        if (actor->position184.z > 14200.0f) {
            lbl_803381B0->flagsA80 &= ~0x10000000;
            actor->kind90 = 3;
            scene->timer = 80;
            scene->state91++;
        } else {
            if (fn_8018A114(&actor->vector19C, 5)) {
                lbl_803381B0->flagsA80 &= ~0x10000000;
            } else {
                lbl_803381B0->flagsA80 |= 0x10000000;
            }
            fn_80003480();
            CAMERA->cameraTarget1AF4.x += actor->vector19C.x;
            CAMERA->cameraTarget1AF4.y += actor->vector19C.y - 200.0f;
            CAMERA->cameraTarget1AF4.z += actor->vector19C.z;
            CAMERA->cameraPos1B00.x += actor->vector19C.x;
            CAMERA->cameraPos1B00.y += actor->vector19C.y - 200.0f;
            CAMERA->cameraPos1B00.z += actor->vector19C.z;
            CAMERA->value1B24 = 600.0f;
            fn_800050EC(0, 0, 1);
        }
        for (; entity != NULL; entity = entity->next784) {
            if (entity->state94 == 0 && ABS(actor->position184.z - player->position184.z) < 300.0f) {
                entity->flags8C &= ~2;
            }
        }
        break;
    case 6:
        fn_80133ACC(scene);
        fn_8019C7CC(fn_800F49B4(0x3D));
        scene->state91++;
        break;
    case 7:
        if (--scene->timer & 0x8000) {
            lbl_803381B0->flagsA8C &= ~0x02000000;
            fn_80005108(0, 1);
            lbl_803381B0->flagsA80 &= ~0x10000000;
            CAMERA->flags114 &= ~0x8000;
            fn_8018A744(scene, 0);
            fn_8019C7CC(fn_800F49B4(0x74));
            fn_800F47C8(-1, 0x40003, 0x5A, 0, 0, 3.1415927410125732f, 0.0f, 0.0f, 14440.0f, 0, 0);
            scene->flags8C = 0;
            scene->state91++;
        }
        break;
    }
    if (scene->state91 >= 5 && scene->state91 <= 7) {
        fn_80133944(scene);
    }
}

/* Runs one step of the sequence selected by state92, which moves lbl_802C6280 along z. */
void fn_80133944(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;

    player->kind90 = 6;
    switch (scene->state92) {
    case 0:
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA98 |= 0x1000;
        lbl_803381B0->flagsA8C |= 0x02000000;
        player->value7EC = 17.0f;
        player->flags7E8 = 0x80000000;
        fn_800F93A4(player, 4, 0, 0x80000010, 0);
        scene->state92++;
        break;
    case 1:
        player->position184.z += 6.0f;
        if (player->value7EC < 0.0f) {
            fn_800F93A4(player, 5, 0, 0x80000010, 0);
            scene->state92++;
        }
        break;
    case 2:
        player->position184.z += 6.0f;
        if (player->flags7E8 == 0) {
            fn_800F93A4(player, 0, 0, 1, 5);
            player->position184.z = 14650.0f;
            scene->state92++;
        }
        break;
    }
    if (scene->state92 <= 2) {
        player->value7EC += 1.4f;
        player->transform.position.z += 6.6f;
    }
}

/*
 * Makes three groups of five world objects (types 0x227-0x22B) at the position fn_800067D0 gives for
 * entity 0x3D, which is made first if it does not exist: at that position, then at x + 350 and x - 350.
 */
void fn_80133ACC(Scene *scene)
{
    GameEntity *entity;
    GameWorldObject *object;
    GameVec3 position;
    s16 i;
    s32 scale; /* always 1; the original narrows it to s16 inside each loop */

    entity = fn_800F49B4(0x3D);
    if (entity == NULL) {
        entity = fn_800F47C8(-1, 0x47, 0x3D, 0, 0, 0.0f, 4149.4f, -1133.94f, 7076.358f, 0x242, 0);
        if (entity == NULL) {
            return;
        }
    }
    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    scale = 1;
    for (i = 0; i <= 4; i++) {
        object = fn_800C513C(i + 0x227, 2, &position);
        if (object != NULL) {
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->value88 = (f32)(i + 3) * 360.0f * (1.0f / 4096.0f) * fn_8019D704();
            object->vector58.y = 20.0f - (f32)(i * (s16)scale * (fn_8019D630() & 5));
            object->vector58.x = fn_8019D704() * (f32)i * (f32)(s16)scale;
            object->vector58.z = fn_8019D704() * (f32)i * 10.0f;
            object->position90.z = 3.0f;
        }
    }
    position.x += 350.0f;
    scale = 1;
    for (i = 0; i <= 4; i++) {
        object = fn_800C513C(i + 0x227, 2, &position);
        if (object != NULL) {
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->value88 = (f32)(i + 3) * 360.0f * (1.0f / 4096.0f) * fn_8019D704();
            object->vector58.y = 20.0f - (f32)(i * (s16)scale * (fn_8019D630() & 5));
            object->vector58.x = fn_8019D704() * (f32)i * (f32)(s16)scale;
            object->vector58.z = fn_8019D704() * (f32)(5 - i) * 10.0f;
            object->position90.z = 3.0f;
        }
    }
    position.x -= 350.0f;
    position.x -= 350.0f;
    scale = 1;
    for (i = 0; i <= 4; i++) {
        object = fn_800C513C(i + 0x227, 2, &position);
        if (object != NULL) {
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->value88 = (f32)(i + 3) * 360.0f * (1.0f / 4096.0f) * fn_8019D704();
            object->vector58.y = 20.0f - (f32)(i * (s16)scale * (fn_8019D630() & 5));
            object->vector58.x = fn_8019D704() * (f32)(5 - i) * (f32)(s16)scale;
            object->vector58.z = fn_8019D704() * (f32)i * 10.0f;
            object->position90.z = 3.0f;
        }
    }
}
