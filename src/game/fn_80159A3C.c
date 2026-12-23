#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0xD8 - 0xA8];
    struct Actor *actorD8;
} Ctl;

/* The block at actor+0xCC; game_entity.h names 0xF4 as the animation frame. */
typedef struct {
    u8 pad0[0x28];
    f32 frame28;
} Anim;

typedef struct Actor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0xCC - 0x90];
    Anim animCC;
    u8 padF8[0x174 - 0xF8];
    u32 flags174;
    u8 pad178[0x17C - 0x178];
    u32 flags17C;
    u8 pad180[0x184 - 0x180];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    GameVec3 rotation1A8;
    u8 pad1B4[0x218 - 0x1B4];
    f32 value218;
    u8 pad21C[0x2D4 - 0x21C];
    f32 referenceY;
    u8 pad2D8[0x7A8 - 0x2D8];
    u32 flags7A8;
    u8 pad7AC[0x7EC - 0x7AC];
    f32 value7EC;
} Actor;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0x18];
    GameRecord2C *records18;
    u8 pad1C[0xA78 - 0x1C];
    u32 flagsA78;
    u8 padA7C[0xA80 - 0xA7C];
    u32 flagsA80;
    u8 padA84[0xA98 - 0xA84];
    u32 flagsA98;
    u8 padA9C[0x1AF4 - 0xA9C];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1BFC - 0x1B00];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0xDF20 - 0x1C04];
    Marker markerDF20;
    u8 padDF30[0x52484 - 0xDF30];
    f32 value52484;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

extern u8 lbl_8024381C[];

void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_801920D0(s32, void *, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_8018B3E4(s32, s32, s32, s32);
void fn_800FE8C0(Ctl *, s32, s32);

/* Steps the actor at 0xD8 and the player through a sequence indexed by state92; the last step
 * advances state91. Steps 3 and 5 continue into the step after them. */
void fn_80159A3C(Ctl *e)
{
    GameRecord2C *cam = GW->records18;
    Marker *marker = &GW->markerDF20;
    f32 step = GW->value52484;
    GameVec3 pos = { 256.0f, 224.0f, 0.0f };
    GameEntity *player = &lbl_802C6280;
    Actor *actor = e->actorD8;
    Anim *anim = &actor->animCC;

    switch (e->state92) {
    case 0:
        fn_8012A478();
        if (fn_8012A4B0() != 0) {
            fn_8012A368(0x1B);
            fn_801920D0(0xC, lbl_8024381C, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(actor->vector19C.x, actor->vector19C.y + 280.0f, actor->vector19C.z, 0.3f, actor->rotation1A8.y - 3.1415927f, 10.0f);
            e->state92++;
            e->valueA4 = 0.0f;
        }
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(actor->vector19C.x, actor->vector19C.y + 280.0f, actor->vector19C.z, 0.3f, actor->rotation1A8.y - 3.1415927f, 10.0f);
        actor->value218 = 0.05f;
        player->referenceY = 0.0f;
        player->position184.y = 0.0f;
        player->position184.z = 1095.0f;
        player->angle194 = 3.1415927f;
        actor->flags8C &= ~4;
        actor->position184.z -= 3.0f;
        if (actor->position184.z < 2050.0f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(actor, 4, 0, 0, 0);
        actor->flags7A8 &= ~0x20;
        actor->value7EC = 25.0f;
        e->timer9C = 0;
        e->state92++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(actor->vector19C.x, actor->vector19C.y + 280.0f, actor->vector19C.z, 0.3f, actor->rotation1A8.y - 3.1415927f, 10.0f);
        GW->cameraTarget1AF4 = player->transform.position;
        GW->cameraTarget1AF4.y += 100.0f;
        if (actor->value7EC < 0.0f) {
            actor->flags8C |= 4;
            actor->value218 = 1.0f;
            fn_800E348C(actor, 5, 0, 0, 5);
            cam->value18 = -2.55f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1806.0f, 410.0f, 599.0f, 0.39f, 7.89f, 390.0f);
            GW->flagsA98 |= 0x100;
            marker->flags |= 1;
            marker->position = pos;
            e->state92++;
        }
        /* fall through */
    case 4:
        if (++e->timer9C == 30) {
            GW->flagsA80 &= ~0x00800000;
        }
        if (!(GW->flagsA80 & 0x00800000)) {
            actor->value7EC += step * 1.4f;
            actor->position184.z -= 7.0f;
            if (actor->position184.y == actor->referenceY) {
                fn_800E348C(actor, 6, 0, 0, 10);
                e->state92++;
            }
        }
        break;
    case 5:
        fn_80005378(2, 30, 20.0f);
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 0.2f;
        GW->value1C00 = 0.2f;
        e->timer9C = 0;
        e->state92++;
        /* fall through */
    case 6:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1742.0f, 440.0f, 687.0f, 0.25f, 2.83f, 460.0f);
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 2.5f;
        GW->value1C00 = 2.5f;
        if (cam->value18 < -0.93f) {
            cam->value18 += 0.01f;
        }
        if (++e->timer9C == 20) {
            fn_8018B3E4(0x482, 200, 0, 0);
        }
        if (anim->frame28 > 80.0f) {
            GW->flagsA98 &= ~0x100;
            actor->flags17C = (actor->flags17C & ~0x00180000) | 0x00060000;
            fn_800E348C(actor, 0x20, 0, 0x101, 10);
            e->state92++;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1742.0f, 440.0f, 687.0f, 0.25f, 2.83f, 460.0f);
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 2.5f;
        GW->value1C00 = 2.5f;
        if (cam->value18 < -0.93f) {
            cam->value18 += 0.01f;
        }
        e->timer9C++;
        if (actor->flags174 & 0x10000) {
            e->state92++;
        }
        break;
    case 12:
        if (anim->frame28 >= 20.0f) {
            player->angle194 = player->angle2EC = 0.0f;
            fn_800050EC(0, 0, 1);
            fn_800FE8C0(e, e->state90, ++e->state91);
        }
        break;
    }
}
